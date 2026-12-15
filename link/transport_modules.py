"""Prove the VEH and HELI callback and data reads relative to the loaded bank."""
from dataclasses import replace
import os
import struct
import subprocess

import combined as c
from veh_guard import _words


VEH = "BNR/OBJ_VEH.BNR"
HELI = "BNR/OBJ_HELI.BNR"
ROOTS = {
    VEH: {"OBJ_VEH_" + s for s in ("0000", "0BBC", "1070", "10DC")},
    HELI: {"OBJ_HELI_0000", "OBJ_HELI_127C"},
}
SUPPORT = {
    VEH: {"OBJ_VEH_" + s for s in ("08C4", "0918", "09C8", "0A34", "0A48",
                                     "1250", "1308", "1358", "2394", "24C4")},
    HELI: {"OBJ_HELI_" + s for s in ("07D4", "0870", "08CC", "0984", "0B20",
                                      "0C70", "0D8C", "0E54", "0E84", "0EA4")},
}
PLACEMENTS = {
    VEH: {1: ("AIRBASEX", "ARENA14", "BRIDGE", "HWAY"),
          3: ("GARAGE", "MOSCOW", "MOSCOW2", "SLUMS", "SLUMS2")},
    HELI: {1: ("AIRBASEX", "WRECK"), 3: ("GARAGE",)},
}
# Each offset identifies an addiu fed by the immediately preceding move from s7.
SITES = {
    VEH: {0x598: (6, "09C8"), 0x5A0: (7, "0A48"), 0x640: (7, "0A34"),
          0xD70: (7, "0A68"), 0xDF8: (6, "09C8"), 0xE00: (7, "0A48"),
          0xE14: (6, "D_2948"), 0x10B8: (4, "1028"), 0x1334: (4, "1250")},
    HELI: {0x1578: (5, "D_2010")},
}
IMPORTS = {"sf_func_80070F80": "ParticleFireHide", "sf_func_8002D3A8": "LevelGetPathInfo",
           "gPathData_80114010": "gObjPathScaleVector", "gPlayer2Info": "sf_gPlayer2Info",
           "sf2_level_index": "gSysInfo"}


def storage(directory, bank, units, image, base):
    if bank == VEH:
        name, offset, size = "veh_impulses", 0x2924, 100
        fields = {"D_00002924": (0, 100), "OBJ_VEH_D_2948": (36, 64)}
        original = units["Obj_VehData_02924"]
        prior, = [s["data"] for s in c.read_elf(original.path)["sections"] if s["name"] == ".data"]
        if prior != image[offset:] or tuple(original.parts[".data"]) != (base + offset, size, c.digest(prior)):
            raise ValueError("VEH owner changed")
    else:
        name, offset, size = "heli_plane", 0x2010, 32
        fields = {"OBJ_HELI_D_2010": (0, 32)}
    path = directory / (name + ".o")
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                    "-c", os.path.relpath(c.ROOT / "link" / (name + ".c")), "-o", path], check=True)
    elf = c.read_elf(path)
    index, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".data"]
    data = elf["sections"][index]["data"]
    symbols = {s["name"]: (s["value"], s["size"]) for s in elf["symbols"]
               if s["binding"] and s["section"] == index}
    if elf["type"] != 1 or symbols != fields or len(data) != size or data != image[offset:]:
        raise ValueError(f"Incorrect {bank} storage")
    start = base + offset
    return c.Unit(name, path, {".data": (start, size, c.digest(data))},
                  {k: start + pos for k, (pos, _) in fields.items()}, {}, 0)


def check_sites(bank, units, image, base):
    seen = set()
    prefix = bank[4:-4] + "_"
    for name in ROOTS[bank] | SUPPORT[bank]:
        unit = units[name]
        start = unit.parts[".text"][0] - base
        if name != prefix + f"{start:04X}" or unit.definitions.get(name) != base + start:
            raise ValueError(f"Invalid {bank} routine placement")
        elf = c.read_elf(unit.path)
        text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
        if elf["type"] != 1 or len(text) != unit.parts[".text"][1]:
            raise ValueError(f"Invalid {bank} input")
        relocations = [(off, tag & 255, elf["symbols"][tag >> 8]["name"])
                       for s in elf["sections"] if s["name"] == ".rel.text"
                       for off, tag in struct.iter_unpack("<II", s["data"])]
        for offset, kind, symbol in relocations:
            if kind != 7:
                continue
            pos = start + offset
            if pos not in SITES[bank] or pos in seen:
                raise ValueError(f"Unexpected {bank} relocation at {pos:#x}")
            reg, target = SITES[bank][pos]
            relative = int(target[-4:], 16)
            if symbol != prefix + target or unit.references.get(symbol) != base + relative:
                raise ValueError(f"Incorrect {bank} target at {pos:#x}")
            move = 0x02E00021 | reg << 11
            addiu = 0x24000000 | reg << 21 | reg << 16
            _words(text, offset - 4, move, addiu)
            _words(image, pos - 4, move, addiu | relative)
            seen.add(pos)
    if seen != SITES[bank].keys():
        raise ValueError(f"Missing {bank} relocations")
    if bank == VEH:
        # Four 16-byte iterations, ending at the end of the impulse array.
        _words(image, 0xE18, 0x24C80040, 0x8CC20000, 0x8CC30004, 0x8CC40008, 0x8CC5000C,
               0xACE20000, 0xACE30004, 0xACE40008, 0xACE5000C, 0x24C60010, 0x14C8FFF6, 0x24E70010)
    else:
        _words(image, 0x157C, 0x8CA20000, 0x8CA30004, 0x8CA40008, 0xAFA200B0, 0xAFA300B4,
               0xAFA400B8, 0x8CA2000C, 0x8CA30010, 0x8CA40014, 0xAFA200BC, 0xAFA300C0,
               0xAFA400C4, 0x8CA20018, 0x8CA3001C, 0xAFA200C8, 0xAFA300CC)


def qualify(directory, local, images, base, shared, *, witnesses, report):
    bank = report["file"]
    image, = images
    pal = witnesses.get("pal_shift")
    placements = sorted((2 if pal and disc == 3 else disc, "FOG/" + name + ".FOG")
                        for disc, names in PLACEMENTS[bank].items() for name in names)
    prior = SUPPORT[bank]
    if pal and bank == VEH:
        prior = prior - {"OBJ_VEH_1308", "OBJ_VEH_1358"}
    if (base != 0x80180000 or report["placements"] != len(placements)
            or sorted((r["disc"], r["fog"]) for r in report["bnr_placements"]) != placements
            or sorted((r["disc"], r["fog"]) for r in witnesses["levels"]
                      if r["fog"] in {p[1] for p in placements}) != placements
            or not prior <= set(report["closed_objects"])):
        raise ValueError(f"Incorrect {bank} inventory")
    units = {u.name: u for u in local}
    check_sites(bank, units, image, base)
    result = [storage(directory, bank, units, image, base)]
    for name in sorted(ROOTS[bank] | SUPPORT[bank]):
        u = units[name]
        path = directory / (name.lower() + ".o")
        path.write_bytes(u.path.read_bytes())
        changes = {n: IMPORTS[n] for n in u.references if n in IMPORTS}
        if changes:
            c.rename_symbols(path, changes)
        refs = {changes.get(k, k): v for k, v in u.references.items()}
        if len(refs) != len(u.references):
            raise ValueError(f"Duplicate {bank} import")
        result.append(replace(u, path=path, references=refs))
    for u in result:
        for symbol, address in u.references.items():
            if symbol.startswith(bank[4:-4] + "_"):
                candidates = result + list(shared[bank].values())
            else:
                candidates = shared["INIT" if symbol in ("VEHICLEObjInit", "HELICOPTERObjInit") else "MAIN"].values()
            matches = [v for v in candidates if symbol in v.definitions]
            if len(matches) != 1:
                raise ValueError(f"Missing or ambiguous {bank} provider for {symbol}")
            owner, = matches
            if owner.definitions[symbol] != address:
                raise ValueError(f"Wrong {bank} provider for {symbol}")
    return result
