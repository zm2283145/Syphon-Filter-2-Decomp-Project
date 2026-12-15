"""US OBJ_VEH secondary link with MAIN dependencies fixed in their own GP domain."""
from collections import Counter
from dataclasses import replace
import shutil
import struct
import subprocess

import combined as c
import veh_guard as guard


def pack_resident(path, output):
    """Reuse the checked final MAIN sections and their section-relative symbols.
    No instruction, data byte or unresolved relocation is rewritten.
    """
    data = bytearray(path.read_bytes())
    header = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
    off, stride, count = header[5], header[10], header[11]
    if header[:2] != (2, 8) or stride != 40 or not count:
        raise ValueError("Expected final MIPS MAIN image")
    sections = [struct.unpack_from("<10I", data, off + stride * i) for i in range(count)]
    struct.pack_into("<H", data, 16, 1)
    struct.pack_into("<II", data, 24, 0, 0)
    struct.pack_into("<HH", data, 42, 0, 0)
    for i, (_, kind, _, _, pos, size, _, _, _, entry) in enumerate(sections):
        if kind in (4, 9) and size:
            raise ValueError("MAIN contains live relocations")
        if kind == 2:
            if entry != 16 or size % 16:
                raise ValueError("Wrong resident symbol table")
            for cursor in range(pos, pos + size, 16):
                _, value, _, _, _, index = struct.unpack_from("<IIIBBH", data, cursor)
                if 0 < index < count:
                    origin, extent = sections[index][3], sections[index][5]
                    if not origin <= value <= origin + extent:
                        raise ValueError("Invalid MAIN symbol offset")
                    struct.pack_into("<I", data, cursor + 4, value - origin)
        struct.pack_into("<I", data, off + stride * i + 12, 0)
    output.write_bytes(data)


def require_gp(path, *values):
    # Each link contributes its own local absolute _gp. The fixed MAIN
    # symbol must survive unchanged alongside the BNR calculation base.
    symbols = [s for s in c.read_elf(path)["symbols"] if s["name"] == "_gp"]
    if (sorted(s["value"] for s in symbols) != sorted(values)
            or any(s["binding"] or s["section"] != 0xFFF1 for s in symbols)):
        raise ValueError("Incorrect GP for VEH link stage")


def build(directory, report, local, domains, support, retail):
    import embedded
    guard.verify(local, support, retail)
    roots = {guard.DRIVE, guard.QUEUE}
    vehicle = roots | {guard.CALLBACK}
    credited = set(report["closed_objects"])
    if (report["gp"] != c.GP or domains.get(guard.QUEUE) != retail.base
            or guard.DRIVE in domains or guard.CALLBACK in domains
            or credited & vehicle != {guard.CALLBACK}):
        raise ValueError("Unexpected primary VEH credit or GP domain")
    local_copies = [u for u in local if u.name in vehicle]
    pool = local_copies + [u for n, (u, src) in support.items() if n not in vehicle and src.bss == c.BSS]
    owners, duplicates, conflicts, aliases, missing = c.resolve(pool)
    selected = c.select_group(pool, owners, conflicts, aliases, missing)
    if duplicates or not vehicle <= {u.name for u in selected}:
        raise ValueError("Missing or ambiguous VEH provider")
    closure = embedded.support_closure(local_copies, selected, owners, aliases)
    if c.layout_overlaps(closure):
        raise ValueError("Overlapping VEH inputs")
    resident = []
    for i, unit in enumerate(closure):
        if unit.name in vehicle:
            continue
        if any(owners[aliases.get(s, s)][0] in vehicle for s in unit.references):
            raise ValueError("Resident dependency on VEH")
        path = directory / f"resident{i}.o"
        shutil.copyfile(unit.path, path)
        resident.append(replace(unit, path=path))
    status, expected = c.link(directory, resident, aliases, "resident", gp=c.GP)
    if status:
        raise ValueError("MAIN provider link failed")

    def source(name):
        origin = retail if name in vehicle else support[name][1]
        return origin.images, origin.base, origin.bss, name in roots

    main = directory / "resident.elf"
    require_gp(main, c.GP)
    if c.verify_sections(main, expected, source):
        raise ValueError("Unexpected MAIN credit in VEH")
    pack_resident(main, directory / "fixed.o")
    lines = [f"_gp = {retail.base:#x};", "SECTIONS {"]
    used = {s for u in local_copies for s in u.references}
    lines.extend(f"{s} = {owner};" for s, owner in sorted(aliases.items()) if s in used)
    for section, (_, (addr, _, _)) in expected.items():
        lines.append(f"{section} {addr:#x} : SUBALIGN(1) {{ fixed.o({section}) }}")
    for unit in local_copies:
        for key, part in unit.parts.items():
            section = f"{key}.{unit.path.stem}"
            if section in expected:
                raise ValueError("Duplicate VEH section")
            lines.append(f"{section} {part[0]:#x} : SUBALIGN(1) {{ {unit.path.name}({key}) }}")
            expected[section] = unit.name, part
    lines.extend(["/DISCARD/ : { *(.got .reginfo .MIPS.abiflags .pdr .mdebug* .comment .gnu.attributes) }", "}"])
    (directory / "vehicle.ld").write_text("\n".join(lines) + "\n")
    with (directory / "vehicle.log").open("w") as log:
        subprocess.run([*c.LD, "-EL", "-T", "vehicle.ld", "-Map", "vehicle.map", "-o", "vehicle.elf",
                        "fixed.o", *[u.path.name for u in local_copies]], cwd=directory, stderr=log, check=True)
    path = directory / "vehicle.elf"
    require_gp(path, c.GP, retail.base)
    counts = c.verify_sections(path, expected, source)
    symbols = {s["name"]: s for s in c.read_elf(path)["symbols"] if s["binding"]}
    for unit in local_copies:
        for name, address in {**unit.definitions, **unit.references}.items():
            owner = aliases.get(name, name)
            symbol = symbols[owner]
            if (symbol["value"] != address or not 0 < symbol["section"] < 0xFF00
                    or symbols[name]["value"] != address):
                raise ValueError(f"Incorrect VEH provider for {name}")
    if counts != {".text": 2972}:
        raise ValueError("Incorrect VEH gain")
    report["primary_objects"] = list(report["closed_objects"])
    report["vehicle_link"] = dict(gp=retail.base, main_gp=c.GP, roots=sorted(roots),
                                  image="vehicle.elf", sections=counts,
                                  support=sorted(u.name for u in closure if u.name not in roots),
                                  objects_by_name={u.name: dict(parts=u.parts, definitions=u.definitions,
                                                                references=u.references) for u in closure})
    report["closed_objects"].extend(sorted(roots))
    report["closed_sections"] = dict(Counter(report["closed_sections"]) + Counter(counts))
    report["blocked_gp_objects"] = sorted(set(report["blocked_gp_objects"]) - roots)
    for unit in local_copies:
        if unit.name in roots:
            report["closed_relocations"].update(embedded.relocation_kinds(unit.path))
