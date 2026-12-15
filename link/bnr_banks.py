"""Join GP-independent BNR routines to actual resident and initialization providers."""
from collections import Counter
from dataclasses import replace
import struct

import combined as c


BASE = 0x80180000
INIT_CALLS = {
    "OBJ_CAT_0000": (0x358, "FALLINGObjInit"),
    "OBJ_LDET_0000": (0x1A4, "VIRTUALObjInit"),
    "OBJ_INTR_0000": (0xD3C, "INTERACTObjInit"),
    "OBJ_DOOR_0000": (0x720, "DOORObjInit"),
    "OBJ_DORP_0000": (0x86C, "DOORObjInit"),
    "OBJ_EFX4_0000": (0x144, "EFFECTS4ObjInit"),
    "OBJ_ELEV_0000": (0x59C, "ELEVATORObjInit"),
    "OBJ_FIRE_0000": (0x21C, "FIREObjInit"),
    "OBJ_GEN_Dispatch": (0x1B4, "GENObjInit"),
    "OBJ_GLSS_0000": (0x48C, "InitFunction_074F0"),
    "OBJ_LIT_0000": (0x718, "LIGHTObjInit"),
    "OBJ_NVIS_0000": (0x118, "NIGHTVISIONObjInit"),
    "OBJ_NVNS_0000": (0x1C4, "NIGHTVISIONSTRINGSObjInit"),
    "OBJ_PART_0000": (0x150, "VIRTUALObjInit"),
    "OBJ_PATH_0000": (0x334, "PATHObjInit"),
    "OBJ_PROP_0000": (0x154, "LevelCreateGOBJ"),
    "OBJ_ROT_0000": (0x614, "ROTATINGObjInit"),
    "OBJ_SND_0000": (0x204, "SOUNDObjInit"),
    "OBJ_SWIT_0000": (0x9A0, "SWITCHObjInit"),
    "OBJ_TGT_0000": (0x5C0, "TGTObjInit"),
}
MODULES = tuple(f"BNR/OBJ_{name}.BNR" for name in (
    "CAT", "DOOR", "DORP", "EFX4", "ELEF", "ELEV", "FIRE", "GEN", "GLSS", "HELI", "INTR",
    "LIT", "NVIS", "NVNS", "PARA", "PART", "PATH", "PROP", "ROT", "SCAM", "SND", "SWIT", "TGT", "VEH", "LDET"))


IMAGES = (*MODULES, "BNR/OBJ_FNPC.BNR", "BNR/OBJ_SNKF.BNR", "BNR/OBJ_IMAG.BNR", "BNR/OBJ_RAIN.BNR", "BNR/OBJ_SNOW.BNR")


def jal(address):
    if address & 3 or not 0x80000000 <= address < 0x90000000:
        raise ValueError("Invalid module call address")
    return 0x0C000000 | ((address >> 2) & 0x3ffffff)


def verify_call(unit, symbol, provider, retail, *, extra=None):
    pos, name = INIT_CALLS[unit.name] if extra is None else extra
    target = unit.references[symbol]
    start, width, _ = unit.parts[".text"]
    expected = struct.pack("<I", jal(target))
    if (provider.name != name or provider.parts[".text"][0] != target
            or provider.definitions[name] != target or target & 3 or start != BASE
            or pos + 4 > width or not retail.images or any(
                image[pos:pos+4] != expected for image in retail.images)):
        raise ValueError(f"Invalid BNR initialization target: {unit.name}")
    elf = c.read_elf(unit.path)
    text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    sites = [(off, info & 255) for off, info in struct.iter_unpack("<II", rel)
             if elf["symbols"][info >> 8]["name"] == symbol]
    if text[pos:pos+4] != struct.pack("<I", 0x0C000000) or sites != [(pos, 4)]:
        raise ValueError(f"Invalid BNR initialization relocation: {unit.name}")


def qualify(directory, banks, selected, tags, levels, *, pal_shift=None):
    """Resolve each local graph in isolation before adding its copied objects."""
    import embedded
    if banks.keys() != set(MODULES):
        raise ValueError("Incomplete BNR image inventory")
    providers = [u for u in selected if tags[u.name] in ("MAIN", "INIT")]
    arena, = [u for u in selected if u.name == "MultiPlayerWpnSnd" and tags[u.name] == "ARENA1"]
    import level_modules
    level_modules.verify_interact(banks["BNR/OBJ_INTR.BNR"], levels, arena, pal_shift=pal_shift)
    imports = set()
    for bank in MODULES:
        report, retail, units = banks[bank]
        if (retail.base != BASE or report["file"] != bank or not retail.images
                or len(report["bnr_placements"]) != report["placements"] or not report["placements"]
                or any(c.digest(img) != report["retail_sha256"] for img in retail.images)):
            raise ValueError(f"Invalid BNR bank {bank}")
        available = [u for u in units if 7 not in embedded.relocation_kinds(u.path)]
        pool = providers + ([arena] if bank == "BNR/OBJ_INTR.BNR" else [])
        public = {symbol: u for u in pool for symbol in u.definitions}
        owners, duplicates, conflicts, aliases, missing = c.resolve(available + pool)
        if duplicates:
            raise ValueError(f"Ambiguous BNR owners: {duplicates}")
        active = {u.name: u for u in available}
        while True:
            keep = {}
            for n, u in active.items():
                for sym in u.references:
                    dest = aliases.get(sym, sym)
                    if sym in missing or sym in conflicts:
                        break
                    if dest in public:
                        provider = public[dest]
                        if tags[provider.name] == "INIT" and INIT_CALLS.get(n, (None, None))[1] != dest:
                            break
                    elif owners[dest][0] not in active:
                        break
                else:
                    keep[n] = u
            if keep.keys() == active.keys():
                break
            active = keep
        roots = set(active) - set(report["closed_objects"])
        if not roots:
            raise ValueError(f"No additional roots for {bank}")
        pending = list(roots)
        while pending:
            u = active[pending.pop()]
            for s in u.references:
                owner, = owners[aliases.get(s, s)]
                if owner in active and owner not in roots:
                    roots.add(owner)
                    pending.append(owner)
        for n in sorted(roots):
            u = active[n]
            path = directory / f"bnr{len(selected)}.o"
            path.write_bytes(u.path.read_bytes())
            changes = {}
            for s in u.references:
                dest = aliases.get(s, s)
                if dest in public and tags[public[dest].name] == "INIT":
                    verify_call(u, s, public[dest], retail)
                    imports.add((n, "INIT", dest))
                if dest == arena.name:
                    if (n, s) != ("OBJ_INTR_0000", "func_8014C8A4"):
                        raise ValueError("Unexpected BNR arena alias")
                if dest != s:
                    changes[s] = dest
            if changes:
                c.rename_symbols(path, changes)
            refs = {changes.get(s, s): a for s, a in u.references.items()}
            if n in tags or public.keys() & u.definitions.keys():
                raise ValueError(f"Conflicting BNR object {n}")
            selected.append(replace(u, path=path, references=refs))
            tags[n] = bank
    if imports != {(n, "INIT", dest) for n, (_, dest) in INIT_CALLS.items()}:
        raise ValueError(f"Missing BNR initialization calls: {INIT_CALLS.keys() - {i[0] for i in imports}}")
    all_names = Counter(s for u in selected for s in u.definitions)
    if any(count != 1 for count in all_names.values()):
        raise ValueError("Ambiguous BNR definitions in shared ELF")
    return imports | {("OBJ_INTR_0000", "ARENA1", "MultiPlayerWpnSnd")}


def project(bank, context, selected, tags):
    import embedded
    report, _, units = context
    local = {u.name for u in selected if tags[u.name] == bank}
    previous = set(report["closed_objects"])
    added = local - previous
    sections = Counter(report["closed_sections"])
    for unit in units:
        if unit.name in added:
            report["closed_relocations"].update(embedded.relocation_kinds(unit.path))
            for key, (_, size, digest) in unit.parts.items():
                if digest is None:
                    raise ValueError("Unexpected BNR runtime credit")
                sections[key] += size
    def proof(group):
        return dict(closed_objects=sorted(group), support_objects=[])

    prior = proof(previous)
    if "primary_objects" in report:
        primary = set(report["primary_objects"])
        secondary = (set(report["vehicle_link"]["roots"]) if "vehicle_link" in report
                     else {report["separate_link"]["root"]})
        if primary & secondary or previous != primary | secondary:
            raise ValueError(f"Inconsistent prior proofs for {bank}")
        prior["bank_proofs_by_image"] = [proof(primary), proof(secondary)]
    report.update(bank_image="SHARED/closed.elf", bank_additions=sorted(added),
                  bank_proofs_by_image=[prior, proof(local)],
                  closed_objects=sorted(previous | added), closed_sections=dict(sections))
    return dict(objects=sorted(local), added=sorted(added))
