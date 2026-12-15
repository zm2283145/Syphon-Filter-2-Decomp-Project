"""Module-relative weather vectors and the uncredited RAIN transform copy."""
from dataclasses import replace
import os
import subprocess

import bnr_storage
import combined as c
from veh_guard import _text, _words


RAIN, SNOW = "BNR/OBJ_RAIN.BNR", "BNR/OBJ_SNOW.BNR"
ROOTS = {
    RAIN: {"OBJ_RAIN_" + n for n in ("0000", "01C4", "03D4", "0C18")},
    SNOW: {"OBJ_SNOW_" + n for n in ("0000", "05E8", "069C", "07B4")},
}
LAYOUT = {
    RAIN: ("Obj_RainData_00F10", "rainVectors", 0xF10, 96, [0xF30, 0xF40, 0xF50, 0xF60],
           {0xF70: 4, 0xF74: 1, 0xF78: 1, 0xF80: 2, 0xF88: 2, 0xFA0: 1}),
    SNOW: ("Obj_SnowData_00E04", "snowVectors", 0xE04, 68, [0xE28, 0xE38], {0xE50: 1}),
}
SITES = {
    RAIN: {
        0x06C: 0x24A50F30, 0x0E4: 0xA2E00F78, 0x0EC: 0xA2E00FA0,
        0x144: 0x86E20F80, 0x160: 0xA6E30F80, 0x168: 0x86E30F88, 0x190: 0xA6E20F88,
        0x204: 0x24A50F40, 0x230: 0x24420F30, 0x2B4: 0xA2E70F78, 0x2D0: 0xA2E70FA0,
        0x3D8: 0x92E20F74, 0x410: 0x24840458, 0x42C: 0x25080458, 0x434: 0x8EEC0F70,
        0x444: 0xAEEC0F70, 0x44C: 0xA2E20F74, 0x504: 0x92E20FA0, 0x7B8: 0x92E40FA0,
        0x868: 0x92E20FA0, 0x93C: 0x92E20FA0, 0xA00: 0x92E20FA0, 0xA38: 0x8EE30F70,
        0xB4C: 0x8EE60F70, 0xC2C: 0x24A50F50, 0xC60: 0x24C60F60, 0xCB0: 0x92E20FA0,
    },
    SNOW: {0x1C0: 0xA2E20E50, 0x1D0: 0x24A50E28, 0x5FC: 0x24A50E28,
           0x6C8: 0x24C60E38, 0xABC: 0x92E20E50},
}


def storage(directory, bank, original, image, base):
    tag = bank[4:-4]
    path = directory / "weather.o"
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                    "-fdata-sections", "-fno-zero-initialized-in-bss", "-D" + tag, "-c",
                    os.path.relpath(c.ROOT / "link/weather_storage.c"), "-o", path], check=True)
    elf = c.read_elf(path)
    _, vectors, start, length, offsets, fields = LAYOUT[bank]
    prior, = [s["data"] for s in c.read_elf(original.path)["sections"] if s["name"] == ".data"]
    if (elf["type"] != 1 or len(prior) != length - 4 or prior != image[start:start + length - 4]
            or original.parts[".data"] != (base + start, length - 4, c.digest(prior))):
        raise ValueError("Unexpected weather data prefix")
    layout = {vectors: (start, length)} | {f"{tag}_D_{off:04X}": (off, size) for off, size in fields.items()}
    parts, definitions = {}, {}
    for name, (off, size) in layout.items():
        key = ".data." + name
        idx, = [i for i, s in enumerate(elf["sections"]) if s["name"] == key]
        section = elf["sections"][idx]
        symbols = {s["name"]: (s["value"], s["size"], s["type"]) for s in elf["symbols"]
                   if s["binding"] and s["section"] == idx}
        expected = {name: (0, size, 1)}
        if name == vectors:
            expected.update({f"{tag}_D_{pos:04X}": (pos - start, 16, 1) for pos in offsets})
        raw = image[off:off + size]
        if (section["type"] != 1 or section["size"] != size or symbols != expected
                or section["data"] != raw or (name != vectors and any(raw))):
            raise ValueError(f"Invalid weather storage: {key}")
        parts[key] = (base + off, size, c.digest(raw))
        definitions.update({s: base + off + value for s, (value, _, _) in symbols.items()})
    return c.Unit("weather_storage", path, parts, definitions, {}, 0)


def verify_copy(image, source, main):
    # EGSMiscMemcpy copies 24 words including the following function's
    # first word. The transform itself returns after 23 words.
    _words(image, 0x40C, 0x02E02021, 0x24840458, 0x3C058001, 0x24A507B4, 0x24060018,
           0x0C0041D4, 0, 0x02E04021, 0x25080458, 0, 0x8EEC0F70, 0x01006021,
           0x24020001, 0, 0xAEEC0F70, 0, 0xA2E20F74)
    transform = main["EGSDisplayTransformWorldToScreen"]
    following = main["EGSFastCalculateZ"]
    text, _ = _text(source)
    if (transform.parts[".text"][:2] != (0x800107B4, 92) or following.parts[".text"][0] != 0x80010810
            or source.definitions.get(bnr_storage.OBJECT) != 0x80180458 or any(text[132:228])):
        raise ValueError("Unexpected RAIN copy storage")
    raw, = [s["data"] for s in c.read_elf(transform.path)["sections"] if s["name"] == ".text"]
    _words(raw, 84, 0x03E00008, 0xACA70000)
    copy = main["EGSMiscMemcpy"]
    code, = [s["data"] for s in c.read_elf(copy.path)["sections"] if s["name"] == ".text"]
    _words(code, 0, 0x20C6FFFC, 0x04C0000E, 0, 0x8CA90000, 0x8CAA0004, 0x8CAB0008, 0x8CAC000C,
           0xAC890000, 0xAC8A0004, 0xAC8B0008, 0xAC8C000C, 0x24840010, 0x14C0FFF3, 0x24A50010)


def verify_sites(bank, source, image, base):
    actual = {}
    for unit in source:
        code, relocs = _text(unit)
        for off, kind, name in relocs:
            if kind != 7:
                continue
            pos = unit.parts[".text"][0] - base + off
            word = SITES[bank].get(pos)
            if not word or name != f"{bank[4:-4]}_D_{word & 65535:04X}" or pos in actual:
                raise ValueError("Unexpected weather GP operand")
            actual[pos] = word
            _words(code, off, word & 0xFFFF0000)
            _words(image, pos, word)
            reg = word >> 21 & 31
            if reg != 23:
                _words(code, off - 4, 0x02E00021 | reg << 11)
                _words(image, pos - 4, 0x02E00021 | reg << 11)
    if actual != SITES[bank]:
        raise ValueError("Missing weather GP operands")
    # The last vector extends one full word beyond the original data owner.
    off, save = (0xC60, 0x30) if bank == RAIN else (0x6C8, 0x10)
    _words(image, off + 4, 0x8CC30000, 0x8CC40004, 0x8CC50008, 0xAFA30000 + save,
           0xAFA40004 + save, 0xAFA50008 + save, 0x8CC3000C, 0, 0xAFA3000C + save)


def qualify(directory, local, images, base, shared, *, witnesses, report):
    bank = report["file"]
    image, = images
    worlds = ({"SLUMS", "SLUMS2"} if bank == RAIN else
              {"COLO", "HWAY", "DARKMUSE", "LABS2", "MOSCOW", "MOSCOW2", "MOSCOW3"})
    placements = {(r["disc"], r["fog"]) for r in report["bnr_placements"]}
    if (report["placements"] != len(worlds) or len(placements) != len(worlds)
            or placements != {(r["disc"], r["fog"]) for r in witnesses["levels"] if r["bank"] in worlds}):
        raise ValueError("Incorrect weather placement")
    data, = [u for u in local if u.name == LAYOUT[bank][0]]
    source = [u for u in local if u != data]
    verify_sites(bank, source, image, base)
    if bank == RAIN:
        owner, = [u for u in source if u.name == bnr_storage.OWNER]
        verify_copy(image, owner, shared["MAIN"])
    result = [storage(directory, bank, data, image, base)]
    names = {"externalWindFlag": "D_8011F7E8", "sf2_level_index": "gSysInfo",
             "D_8012AAD0": "sf_gPlayer2Info", "gCameraArray": "scrimViewSlot"}
    for u in source:
        path = directory / (u.name.lower() + ".o")
        path.write_bytes(u.path.read_bytes())
        changes = {s: names[s] for s in u.references if s in names}
        if changes:
            c.rename_symbols(path, changes)
        refs = {changes.get(k, k): a for k, a in u.references.items()}
        if len(refs) != len(u.references):
            raise ValueError("Ambiguous weather binding")
        result.append(replace(u, path=path, references=refs))
    for u in result:
        for name, address in u.references.items():
            candidates = result if name.startswith("OBJ_") else shared["MAIN"].values()
            owner, = [v for v in candidates if name in v.definitions]
            if owner.definitions[name] != address:
                raise ValueError("Wrong weather import")
    return result
