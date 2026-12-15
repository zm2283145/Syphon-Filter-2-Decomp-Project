"""FNPC dispatch, with a module-relative tail and one dormant multiplayer call."""
from dataclasses import replace
import os
import struct
import subprocess

import bnr_banks
import combined as c
import mission_calls
import veh_guard

ROOT = "OBJ_FNPC_0000"
LAYOUT = {0x1BD8: (0x1338,), 0x2160: (0x51C, 0x7D0, 0x160C),
          0x21C0: (0x5D8, 0x76C, 0x159C), 0x2220: (0x278, 0xF48, 0x1698),
          0x2230: (0x148, 0xC6C, 0xDAC, 0x16F0, 0x18E4, 0x1AAC)}
FIELDS = {f"OBJ_FNPC_D_{pos:04X}": pos for pos in LAYOUT}
SITES = {
    pos + i * 12: (f"OBJ_FNPC_D_{start:04X}", start + i * 4)
    for start, positions in LAYOUT.items() for pos in positions
    for i in range(4 if start in (0x2160, 0x21C0) and pos != 0x159C else 1)
}


def storage(directory, images, base):
    path = directory / "fnpc_storage.o"
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                    "-fno-zero-initialized-in-bss", "-c", os.path.relpath(c.ROOT / "link/fnpc_storage.c"), "-o", path],
                   check=True)
    elf = c.read_elf(path)
    index, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".data"]
    section = elf["sections"][index]
    fields = {s["name"]: base + 0x1BD8 + s["value"] for s in elf["symbols"]
              if s["section"] == index and s["binding"]}
    raw = section["data"]
    if (elf["type"] != 1 or section["type"] != 1 or len(raw) != 1712 or any(raw)
            or any(img[0x1BD8:] != raw for img in images)
            or fields != {k: base + v for k, v in FIELDS.items()}):
        raise ValueError("Incorrect FNPC storage layout")
    return c.Unit("fnpc_storage", path, {".data": (base + 0x1BD8, len(raw), c.digest(raw))}, fields, {}, 0)


def check_dispatch(shared, module="OBJ_FNPC"):
    main = shared["MAIN"]
    table = main["MainRdata_80108AF0"]
    template = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0) + module.encode("ascii")
    off = table.definitions[module + "_descriptor"] - table.parts[".rodata"][0]
    raw, = [s["data"] for s in c.read_elf(table.path)["sections"] if s["name"] == ".rodata"]
    stub = main["__reloc"]
    dispatch = main["__relocDispatch"]
    text, rel = veh_guard._text(dispatch)
    if (off < 0 or raw[off:off + len(template)] != template or stub.definitions["__reloc"] != 0x80010000
            or veh_guard._text(stub)[1] != [(0, 5, "__relocDispatch"), (4, 6, "__relocDispatch")]
            or (0x68, 4, "EGSHogGetBlockByName") not in rel):
        raise ValueError(f"Unverified {module} dispatch")
    # __relocDispatch loads s7 from the resolved HOG entry before calling it.
    veh_guard._words(text, 0xC, 0xAFB70044, 0x00A0B821)
    veh_guard._words(text, 0x6C, 0x02E03021, 0x8EE20004, 0, 0x34420001, 0xAEE20004, 0x8EE20000,
                     0, 0x0040B821, 0x02002021, 0x00002821, 0x02203021, 0x0040F809, 0x02403821)


def check_sites(unit, images, base, *, pal_shift=None):
    text, rel = veh_guard._text(unit)
    if (len(text) != 0x1BB4 or unit.parts[".text"][0] != base or unit.definitions != {ROOT: base}
            or sorted((p, n) for p, t, n in rel if t == 7) != sorted((p, n) for p, (n, _) in SITES.items())
            or any(unit.references.get(n) != base + pos for n, pos in FIELDS.items())):
        raise ValueError("Invalid FNPC module references")
    for pos, (_, expected) in SITES.items():
        origin, word = struct.unpack_from("<II", text, pos - 4)
        reg = (word >> 21) & 31
        if ((origin & 0xFFE0FFFF) != (0x02E00021 | reg << 11)
                or (origin >> 16) & 31 not in (0, 2, 6)
                or (word & 65535) != expected - FIELDS[SITES[pos][0]]):
            raise ValueError(f"Incorrect s7 base or addend at {pos:#x}")
        for img in images:
            veh_guard._words(img, pos - 4, origin, (word & ~65535) | expected)
    for name, sites in (("LevelCreateGOBJ", [0x19F4, 0x1A74]), ("func_8014C8A4", [0xCBC])):
        if [(p, t) for p, t, n in rel if n == name] != [(p, 4) for p in sites]:
            raise ValueError(f"Wrong FNPC call sites for {name}")
        for pos in sites:
            veh_guard._words(text, pos, 0x0C000000)
    flag = pal_shift(0x8011F6F0) if pal_shift else 0x8011F624
    if ((0xCA8, 5, "gMultiPlayerFlag") not in rel or (0xCAC, 6, "gMultiPlayerFlag") not in rel
            or unit.references["gMultiPlayerFlag"] != flag):
        raise ValueError("Missing FNPC multiplayer guard")
    for img in images:
        sound = bnr_banks.jal(pal_shift(0x8014CAD4)) if pal_shift else 0x0C053229
        veh_guard._words(img, 0xCA8, 0x3C028012, 0x90420000 | (flag & 0xffff), 0, 0x10400005, 0xAE430004,
                         sound, 0, 0x04010008, 0x24040001, 0x000410C0)
        constructor = bnr_banks.jal(pal_shift(0x8015BD90)) if pal_shift else 0x0C056ED4
        veh_guard._words(img, 0x19F0, 0x86440002, constructor, 0x00002821)
        veh_guard._words(img, 0x1A70, 0x86040002, constructor, 0x00002821)


def qualify(directory, local, images, base, shared, *, witnesses, report):
    levels = witnesses["levels"]
    mission_calls.check_selection(levels)
    pal = witnesses.get("pal_shift")
    sites = [(1, "FOG/HWAY.FOG"), (2 if pal else 3, "FOG/GULAG2.FOG")]
    if (base != 0x80180000 or len(images) != 1 or report["placements"] != 2
            or report["file"] != "BNR/OBJ_FNPC.BNR"
            or any(len(img) != 0x2288 or c.digest(img) != report["retail_sha256"] for img in images)
            or sorted((p["disc"], p["fog"]) for p in report["bnr_placements"]) != sites
            or sorted((r["disc"], r["fog"]) for r in levels if r["bank"] in ("HWAY", "GULAG2")) != sites):
        raise ValueError("Unverified FNPC placements")
    # Both placements are single-player. The guarded arena JAL is a static
    # import only. Neither level executes a call into its local mission here.
    unit, = local
    check_sites(unit, images, base, pal_shift=pal)
    tail = storage(directory, images, base)
    changes = {"func_8014C8A4": "MultiPlayerWpnSnd", "gLevData": "D_8011F6E0",
               "gWeaponInfo": "npcItemView", "gPlayer2Info": "sf_gPlayer2Info",
               "sf2_level_index": "gSysInfo"}
    refs = {changes.get(n, n): a for n, a in unit.references.items()}
    if (len(refs) != len(unit.references) or refs["MultiPlayerWpnSnd"] != (pal(0x8014CAD4) if pal else 0x8014C8A4)
            or refs["LevelCreateGOBJ"] != (pal(0x8015BD90) if pal else 0x8015BB50)
            or refs["npcItemView"] != shared["MAIN"]["runtime"].definitions["gWeaponInfo"] + 16):
        raise ValueError("Unexpected FNPC imports")
    for n, v in refs.items():
        if n in tail.definitions:
            continue
        bank = {"MultiPlayerWpnSnd": "ARENA1", "LevelCreateGOBJ": "INIT"}.get(n, "MAIN")
        owner, = [u for u in shared[bank].values() if n in u.definitions]
        if (owner.definitions[n] != v or bank != "MAIN" and owner.parts[".text"][0] != v):
            raise ValueError(f"Unverified FNPC provider: {n}")
    path = directory / "fnpc_root.o"
    path.write_bytes(unit.path.read_bytes())
    c.rename_symbols(path, changes)
    return [replace(unit, path=path, references=refs), tail]
