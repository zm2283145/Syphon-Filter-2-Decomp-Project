"""Separate relocations against the BNR base from those against the game GP."""
from collections import Counter, defaultdict
import struct
import subprocess

import bnr_banks
import bnr_storage
import camera_module
import combined as c
import embedded
import fnpc
import overlay_link
import para_module
import transport_modules
import weather
import timer_modules
from vehicle_link import pack_resident, require_gp


MODULES = {
    **{k: (transport_modules.qualify, v) for k, v in transport_modules.ROOTS.items()},
    **{k: (weather.qualify, v) for k, v in weather.ROOTS.items()},
    para_module.FILE: (para_module.qualify, para_module.ROOTS),
    "BNR/OBJ_SCAM.BNR": (camera_module.qualify, {"OBJ_SCAM_0000"}),
    "BNR/OBJ_IMAG.BNR": (camera_module.qualify, {"OBJ_IMAG_0000"}),
    "BNR/OBJ_FNPC.BNR": (fnpc.qualify, {fnpc.ROOT}),
    "BNR/OBJ_ELEF.BNR": (timer_modules.qualify, {"OBJ_ELEF_0000"}),
    "BNR/OBJ_SNKF.BNR": (timer_modules.qualify, {"OBJ_SNKF_" + n for n in ("0000", "01C4", "01F0", "02B0", "03EC")}),
}


def verify_symbols(path, residents, module):
    """All additional references must still have section-backed owners."""
    elf = c.read_elf(path)
    symbols = {s["name"]: s for s in elf["symbols"] if s["binding"]}
    providers = {s: u for u in residents + module for s in u.definitions}
    if len(providers) != sum(len(u.definitions) for u in residents + module):
        raise ValueError("Duplicate module providers")
    for unit in module:
        for name, address in (unit.definitions | unit.references).items():
            owner = providers.get(name)
            symbol = symbols.get(name)
            if (not owner or owner.definitions[name] != address or not symbol or symbol["value"] != address
                    or not 0 < symbol["section"] < len(elf["sections"])
                    or elf["sections"][symbol["section"]]["name"]
                    not in {k + "." + owner.path.stem for k in owner.parts}):
                raise ValueError(f"Unverified module reference {name}")
            if owner.name == bnr_storage.OWNER and name == bnr_storage.OBJECT:
                # The reviewed nested STT_OBJECT is checked against the
                # complete allocated function and the branch that skips it.
                continue
            if ".text" in owner.parts and (symbol["type"] != 2 or
                    (symbol["value"], symbol["size"]) != owner.parts[".text"][:2]):
                raise ValueError(f"Wrong module function {name}")


def link(directory, bank, resident_parts, tags, local, base, *, windows=None):
    """Replay the verified image with identical sections and distinct file offsets."""
    expected = dict(resident_parts)
    inputs = {section: ("fixed.o", section) for section in expected}
    owners = dict(tags)
    for u in local:
        if u.name in owners or u.path.parent != directory:
            raise ValueError("Invalid module input")
        owners[u.name] = bank
        overlay_link.align_input(u.path, u.parts)
        for key, part in u.parts.items():
            section = key + "." + u.path.stem
            if section in expected:
                raise ValueError("Repeated module section")
            expected[section] = u.name, part
            inputs[section] = u.path.name, key
    lines = [f"_gp = {base:#x};", "ENTRY(__SN_ENTRY_POINT)", "SECTIONS {"]
    def order(item):
        name, (address, _, _) = item[1]
        return (owners[name], address) if windows else address

    previous = None
    for section, (name, (address, size, _)) in sorted(expected.items(), key=order):
        source, key = inputs[section]
        body = f"{{ {source}({key}) }}"
        tag = owners[name]
        origin = "." if windows and previous == (tag, address) else hex(address)
        previous = tag, address + size
        if tag in ("MAIN", "INIT"):
            lines.append(f"{section} {origin} : AT({address:#x}) SUBALIGN(1) {body}")
        else:
            load = overlay_link.load_address(tag, address, size, windows=windows)
            lines.append(f"OVERLAY {origin} : AT({load:#x}) {{ {section} {body} }}")
    if windows:
        overlay_link.empty_sections(lines)
    lines.extend(["/DISCARD/ : { *(.got .reginfo .MIPS.abiflags .pdr .mdebug* .comment .gnu.attributes) }", "}"])
    (directory / "module.ld").write_text("\n".join(lines) + "\n")
    with (directory / "module.log").open("w") as log:
        subprocess.run([*c.LD, "-EL", "-T", "module.ld", "-Map", "module.map", "-o", "module.elf",
                        "fixed.o", *[u.path.name for u in local]], cwd=directory, stderr=log, check=True)
    return expected


def build(path, parts, selected, tags, source, contexts, witnesses):
    if not MODULES.keys() <= contexts.keys():
        raise ValueError("Missing module inputs")
    require_gp(path, c.GP)
    shared = defaultdict(dict)
    for unit in selected:
        shared[tags[unit.name]][unit.name] = unit
    results = {}
    for bank, (qualify, roots) in MODULES.items():
        report, retail, inputs = contexts[bank]
        base = retail.base
        previous = set(report["closed_objects"])
        known = {u.name: u for u in inputs}
        if (base != bnr_banks.BASE or report["file"] != bank or not roots <= known.keys()
                or previous & roots or not retail.images or not report["placements"]
                or len(report["bnr_placements"]) != report["placements"]
                or any(c.digest(img) != report["retail_sha256"] for img in retail.images)):
            raise ValueError(f"Invalid module image or duplicate credit for {bank}")
        directory = c.BUILD / "embedded" / bank
        fnpc.check_dispatch(shared, bank[4:-4])
        local = qualify(directory, inputs, retail.images, base, shared, witnesses=witnesses, report=report)
        by_name = {u.name: u for u in local}
        if (len(by_name) != len(local) or not roots <= by_name.keys() or c.layout_overlaps(local + list(shared[bank].values()))
                or any(by_name[n].parts != known[n].parts for n in roots)):
            raise ValueError("Unexpected source allocation")
        pack_resident(path, directory / "fixed.o")
        expected = link(directory, bank, parts, tags, local, base)

        def input_for(name):
            if name in by_name:
                return retail.images, base, None, name in roots
            return source(name)

        output = directory / "module.elf"
        require_gp(output, c.GP, base)
        counts = c.verify_sections(output, expected, input_for)
        verify_symbols(output, selected, local)
        if bank == bnr_storage.RAIN:
            owner = by_name[bnr_storage.OWNER]
            start, length, _ = owner.parts[".text"]
            bnr_storage.verify_object(c.read_elf(output), retail.images[0][start - base:start - base + length],
                                      section_name=f".text.{owner.path.stem}")
        if (struct.unpack_from("<I", output.read_bytes(), 24) != struct.unpack_from("<I", path.read_bytes(), 24)
                or counts != {".text": sum(known[n].parts[".text"][1] for n in roots)}):
            raise ValueError("Changed entry or incorrect module credit")
        for name in roots:
            report["closed_relocations"].update(embedded.relocation_kinds(known[name].path))
        prior = dict(closed_objects=sorted(previous), support_objects=[])
        if "bank_proofs_by_image" in report:
            prior["bank_proofs_by_image"] = report["bank_proofs_by_image"]
        elif "primary_objects" in report:
            primary = set(report["primary_objects"])
            other = {report["separate_link"]["root"]}
            if primary & other or primary | other != previous:
                raise ValueError("Incorrect separate module proofs")
            prior["bank_proofs_by_image"] = [dict(closed_objects=sorted(g), support_objects=[])
                                              for g in (primary, other)]
        proof = dict(closed_objects=sorted(roots), support_objects=[])
        results[bank] = dict(image="module.elf", gp=base, main_gp=c.GP, roots=sorted(roots), sections=counts,
                             support=sorted(set(by_name) - roots), shared_sections=len(parts))
        report.update(module_link=results[bank], bank_proofs_by_image=[prior, proof],
                      closed_objects=sorted(previous | roots),
                      closed_sections=dict(Counter(report["closed_sections"]) + Counter(counts)))
    return results
