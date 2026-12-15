"""Check the level assembler's dictionaries against the loaded INIT and MAIN link."""
import struct

import combined as c
from dispatch_banks import _calls, _relocations, _sites, _unit
from level_script_asm import COMMANDS, CONDITIONS


def loader(init):
    _, start, _ = _unit(init, "ScriptInit")
    if any(img[0x3D8:0x3EA] != b"\\%s\\%s.SS;1\x00LEVEL\x00" for img in init[1]):
        raise ValueError("Wrong level script path or entry name")
    words = (0x3C028013, 0x8442B02C, 0x27A40010, 0x00021080, 0x3C018011, 0x00220821,
             0x8C26C874, 0x3C058016, 0x24A58C50, 0x0C03C117, 0x00C03821, 0x27A40010)
    _sites(init, "ScriptInit", {start + 0xA0 + 4 * i: w for i, w in enumerate(words)},
           [(label, address, start + hi, start + lo) for label, address, hi, lo in (
               ("gSysInfo", 0x8012B02C, 0xA0, 0xA4), ("D_8010C874", 0x8010C874, 0xB0, 0xB8),
               ("D_80158C50", 0x80158C50, 0xBC, 0xC0), ("D_80158C5C", 0x80158C5C, 0x1A0, 0x1A4))])
    for label, address, site in (("BuildOpcodeDictionaries", 0x800B2A64, 0x8C),
                                 ("sprintf", 0x800F045C, 0xC4), ("SysLoadData", 0x8002B0D0, 0xD8),
                                 ("ScriptReset", 0x800B3D34, 0x190), ("FindScriptByName", 0x800B3920, 0x1A8)):
        _calls(init, "ScriptInit", label, address, [start + site])


def table(rows, source, data, symbols, sections, owners):
    """Each nonempty slot requires an actual function and R_MIPS_32 input."""
    relocations = _relocations(source, ".data")
    refs = {8 * i: (2, label) for i, (label, _, _) in enumerate(rows) if label != "0"}
    if len(data) != 8 * len(rows) or relocations != refs:
        raise ValueError("Wrong script dictionary relocations")
    targets = set()
    for i, (label, first, second) in enumerate(rows):
        address, a, b = struct.unpack_from("<Ihh", data, i * 8)
        if label == "0":
            if address or first or second or a or b:
                raise ValueError("Nonzero unused condition slot")
            continue
        # Condition 38 has an old address label. Require the real 40-byte owner.
        name = "ssGabeIsActionMode10" if label == "func_800B0B14" else label
        target = symbols.get(name)
        if (not target or name not in owners or source.references.get(label) != address
                or (first, second) != (a, b) or target["type"] != 2 or not target["size"]
                or not 0 < target["section"] < len(sections)
                or (address, target["size"]) != tuple(owners[name].parts[".text"][:2])
                or target["value"] != address):
            raise ValueError(f"Invalid script handler {label}")
        section = sections[target["section"]]
        if (section["name"] != ".text." + owners[name].path.stem or section["address"] != address
                or not section["flags"] & 4 or section["size"] != target["size"]):
            raise ValueError(f"Incorrect script handler owner {label}")
        targets.add(name)
    return targets


def verify(path, runs, selected, tags):
    def group(tag):
        return [u for u in selected if tags[u.name] == tag], *runs[tag][1][1:]

    loader(group("INIT"))
    main = group("MAIN")
    owners = {u.name: u for u in main[0]}
    elf = c.read_elf(path)
    symbols = {s["name"]: s for s in elf["symbols"] if s["binding"]}
    if len(COMMANDS) != 128 or len(CONDITIONS) != 48:
        raise ValueError("Invalid script dictionary sizes")
    targets = set()
    for rows, key, name, address, reader, offset, label in (
            (COMMANDS, "MainDataScriptCommands", "ssCmdArray", 0x8011527C, "ssBlockExecute", 0xD4, "D_8011527C"),
            (CONDITIONS, "MainDataScriptConditions", "ssCondArray", 0x801150FC, "ssEvaluateIf", 0x9C, "ssCondArray")):
        _, start, _ = _unit(main, reader)
        pos = start + offset
        _sites(main, reader, {pos - 4: 0x000210C0, pos: 0x3C038011,
                              pos + 4: 0x24630000 | (address & 0xFFFF), pos + 8: 0x0043A821},
               [(label, address, pos, pos + 4)])
        source = owners[key]
        index = symbols[name]["section"]
        if (not 0 < index < len(elf["sections"]) or symbols[name]["value"] != address
                or source.definitions[name] != address):
            raise ValueError(f"Incorrect script table {name}")
        part = elf["sections"][index]
        if part["address"] != address or part["name"] != ".data." + source.path.stem:
            raise ValueError(f"Incorrect linked script table {name}")
        targets.update(table(rows, source, part["data"], symbols, elf["sections"], owners))
    if len(targets) != 163:
        raise ValueError("Unexpected script provider inventory")
    return sorted(targets)
