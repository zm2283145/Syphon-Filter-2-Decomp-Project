"""Link PARA with its actual controller, physics and vector providers."""
from dataclasses import replace
import os
import struct
import subprocess

import bnr_banks
import combined as c
import embedded
from veh_guard import _text, _words


FILE = "BNR/OBJ_PARA.BNR"
ROOTS = {"OBJ_PARA_" + x for x in ("0000", "0450", "08C0", "21A0")}
SUPPORT = {"OBJ_PARA_" + x for x in ("01BC", "01D4", "025C", "20F4")}
VECTORS = {
    0x4A8: (0x02E02821, 0x24A52A78), 0x908: (0x02E01021, 0x24422A88),
    0x11BC: (0x02E03021, 0x24C62A88), 0x11C8: (0x02E02821, 0x24A52A98),
    0x1814: (0x02E02821, 0x24A52A88), 0x2110: (0x02E02821, 0x24A52A88),
}
NAMES = {"D_80120900": "scrimViewSlot", "D_8011F59C": "gameObjectsModelInfo",
         "D_8012AAD0": "sf_gPlayer2Info", "sf_func_80012CD4": "EGSDisplayAddAnim",
         "sf_func_80012D70": "EGSDisplayDeleteAnim", "sf_func_80042CF4": "CASRequestAction",
         "sf_func_80013610": "EGSDisplayQueueInterrupt", "sf_func_8015BB50": "LevelCreateGOBJ",
         "sf_func_80056530": "JoystickSetCamtrollerModeParachute"}


def storage(directory, original, image, base):
    path = directory / "para_vectors.o"
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                    "-c", os.path.relpath(c.ROOT / "link/para_vectors.c"), "-o", path], check=True)
    elf = c.read_elf(path)
    index, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".data"]
    data = elf["sections"][index]["data"]
    prior, = [s["data"] for s in c.read_elf(original.path)["sections"] if s["name"] == ".data"]
    start = base + 0x2A58
    fields = {s["name"]: (start + s["value"], s["size"]) for s in elf["symbols"]
              if s["binding"] and s["section"] == index}
    if (elf["type"] != 1 or len(data) != 80 or data != image[0x2A58:0x2AA8] or prior != data[:72]
            or tuple(original.parts[".data"]) != (start, 72, c.digest(prior))
            or fields != {"paraVectors": (start, 80), "OBJ_PARA_D_2A78": (start + 32, 16),
                          "OBJ_PARA_D_2A88": (start + 48, 16), "OBJ_PARA_D_2A98": (start + 64, 16)}):
        raise ValueError("Invalid PARA vector owner")
    return c.Unit("para_vectors", path, {".data": (start, 80, c.digest(data))},
                  {k: addr for k, (addr, _) in fields.items()}, {}, 0)


def check_sites(source, image, base, *, constructor=0x8015BB50):
    sites, calls = {}, set()
    for name in ROOTS | SUPPORT:
        unit = source[name]
        start = unit.parts[".text"][0] - base
        if name != f"OBJ_PARA_{start:04X}" or unit.definitions.get(name) != base + start:
            raise ValueError("Invalid PARA routine placement")
        code, rel = _text(unit)
        for offset, kind, sym in rel:
            pos = start + offset
            if kind == 7:
                move, operand = VECTORS[pos]
                if sym != f"OBJ_PARA_D_{operand & 65535:04X}" or pos in sites:
                    raise ValueError("Invalid PARA vector reference")
                _words(code, offset - 4, move, operand & 0xFFFF0000)
                _words(image, pos - 4, move, operand)
                sites[pos] = sym
            if sym == "sf_func_8015BB50":
                if kind != 4 or unit.references[sym] != constructor:
                    raise ValueError("Invalid PARA level constructor")
                calls.add(pos)
                _words(code, offset, 0x0C000000)
                _words(image, pos, bnr_banks.jal(constructor), 0xA2000026)
    if sites.keys() != VECTORS.keys() or calls != {0x174, 0x233C}:
        raise ValueError("Missing PARA call or vector")
    # TargetUp loads the final two words too, despite the tracked boundary.
    _words(image, 0x11CC, 0x8CA20000, 0x8CA30004, 0x8CA40008, 0xAFA200E8, 0xAFA300EC,
           0xAFA400F0, 0x8CA2000C, 0, 0xAFA200F4)


def qualify(directory, local, images, base, shared, *, witnesses, report):
    image, = images
    pal = witnesses.get("pal_shift")
    prior = SUPPORT - {"OBJ_PARA_20F4"} if pal else SUPPORT
    placements = sorted((r["disc"], r["fog"]) for r in report["bnr_placements"])
    if (base != 0x80180000 or report["file"] != FILE or report["placements"] != 2
            or placements != [(1, "FOG/COLO.FOG"), (1, "FOG/WRECK.FOG")]
            or sorted((r["disc"], r["fog"]) for r in witnesses["levels"]
                      if r["fog"] in {p[1] for p in placements}) != placements
            or len(image) != 0x2AB0 or c.digest(image) != report["retail_sha256"]
            or not prior <= set(report["closed_objects"])):
        raise ValueError("Unexpected PARA image inventory")
    source = {u.name: u for u in local}
    check_sites(source, image, base, constructor=pal(0x8015BD90) if pal else 0x8015BB50)
    result = [storage(directory, source[embedded.PARA_DATA], image, base)]
    for name in sorted(ROOTS | SUPPORT):
        u = source[name]
        path = directory / (name.lower() + ".o")
        path.write_bytes(u.path.read_bytes())
        changes = {n: NAMES[n] for n in u.references if n in NAMES}
        if changes:
            c.rename_symbols(path, changes)
        refs = {changes.get(k, k): v for k, v in u.references.items()}
        if len(refs) != len(u.references):
            raise ValueError("Duplicate PARA import")
        result.append(replace(u, path=path, references=refs))
    for u in result:
        for symbol, address in u.references.items():
            if symbol.startswith("OBJ_PARA_"):
                candidates = result + list(shared[FILE].values())
            else:
                candidates = shared["INIT" if symbol == "LevelCreateGOBJ" else "MAIN"].values()
            match = [v for v in candidates if symbol in v.definitions]
            if len(match) != 1:
                raise ValueError(f"Missing or ambiguous PARA provider {symbol}")
            owner, = match
            if owner.definitions[symbol] != address:
                raise ValueError(f"Wrong PARA provider: {symbol}")
    return result
