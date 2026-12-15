"""Module-local state for the two camera and image BNR entry points."""
from dataclasses import replace
import os
import struct
import subprocess

import bnr_banks
import combined as c
import veh_guard


BANKS = {
    "BNR/OBJ_SCAM.BNR": ("LABS1", 0xD68, 0x80108B10, {
        "OBJ_SCAM_D_0D58": (0xD58, 1, ((0x660, 0x92E3), (0x694, 0xA2E6))),
        "OBJ_SCAM_D_0D60": (0xD60, 1, ((0x3BC, 0x92E2), (0x404, 0xA2E2), (0xCA4, 0xA2E0))),
    }),
    "BNR/OBJ_IMAG.BNR": ("GULAG", 0x580, 0x80108DAC, {
        "OBJ_IMAG_D_0570": (0x570, 12, ((0x514, 0x24A5),)),
    }),
}


def storage(directory, tag, fields, image, base):
    name = tag.lower() + "_storage"
    path = directory / (name + ".o")
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                    "-fdata-sections", "-fno-zero-initialized-in-bss", "-D" + tag, "-c",
                    os.path.relpath(c.ROOT / "link/camera_module_storage.c"), "-o", path], check=True)
    elf = c.read_elf(path)
    parts, definitions = {}, {}
    for field, (off, size, _) in fields.items():
        symbol, = [s for s in elf["symbols"] if s["binding"] and s["name"] == field]
        section = elf["sections"][symbol["section"]]
        raw = image[off:off + size]
        if (elf["type"] != 1 or symbol["type"] != 1 or symbol["size"] != size
                or symbol["value"] or section["name"] != ".data." + field or section["type"] != 1
                or section["size"] != size or section["data"] != raw or any(raw)):
            raise ValueError("Invalid module-local initializer")
        parts[section["name"]] = base + off, size, c.digest(raw)
        definitions[field] = base + off
    return c.Unit(name, path, parts, definitions, {}, 0)


def check_sites(tag, unit, image, fields, *, pal_shift=None):
    text, rel = veh_guard._text(unit)
    expected = []
    for field, (off, _, sites) in fields.items():
        for pos, insn in sites:
            expected.append((pos, 7, field))
            veh_guard._words(text, pos, insn << 16)
            veh_guard._words(image, pos, insn << 16 | off)
    if sorted(expected) != sorted(r for r in rel if r[1] == 7):
        raise ValueError("Invalid camera module GP relocations")
    init = bnr_banks.jal(pal_shift(0x80161828)) if pal_shift else 0x0C05857A
    if tag == "OBJ_SCAM":
        # Two relative BALs to the already linked local routine.
        for pos in (0xB58, 0xB7C):
            expected.append((pos, 10, "OBJ_SCAM_0CC8"))
            veh_guard._words(text, pos, 0x0411FFFF)
            veh_guard._words(image, pos, 0x04110000 | ((0xCC8 - pos - 4) // 4), 0x02402821)
        veh_guard._words(image, 0xC94, 0x02402021, init, 0x24050072)
        expected.append((0xC98, 4, "InitFunction_08D70"))
    else:
        veh_guard._words(image, 0x4CC, 0x02402021, init, 0x2405002F)
        create = bnr_banks.jal(pal_shift(0x801603F8)) if pal_shift else 0x0C05806E
        texture = bnr_banks.jal(pal_shift(0x80018EC8)) if pal_shift else 0x0C0063A4
        veh_guard._words(image, 0x4F4, create, 0x02402021)
        veh_guard._words(image, 0x510, 0x02E02821, 0x24A50570, texture, 0)
        expected.extend(((0x4D0, 4, "InitFunction_08D70"), (0x4F4, 4, "IMAGEObjInit"),
                         (0x518, 4, "EGSDisplayGetGMDTextureInfo")))
    names = {n for _, _, n in expected}
    if sorted(expected) != sorted(r for r in rel if r[2] in names):
        raise ValueError("Invalid camera module calls")


def qualify(directory, local, images, base, shared, *, witnesses, report):
    bank = report["file"]
    tag = bank[4:-4]
    level, size, descriptor, fields = BANKS[bank]
    pal = witnesses.get("pal_shift")
    if pal:
        descriptor = pal(descriptor + 0xC4)
    image, = images
    site, = report["bnr_placements"]
    world, = [r for r in witnesses["levels"] if r["bank"] == level and r["fog"] == site["fog"]]
    if (base != 0x80180000 or len(image) != size or report["placements"] != 1
            or c.digest(image) != report["retail_sha256"]
            or (world["disc"], world["fog"]) != (site["disc"], site["fog"])
            or (site["disc"], site["fog"]) != (2 if pal else 3, f"FOG/{level}.FOG")):
        raise ValueError("Unexpected camera module placement")
    table = shared["MAIN"]["MainRdata_80108AF0"]
    off = descriptor - table.parts[".rodata"][0]
    payload, = [s["data"] for s in c.read_elf(table.path)["sections"] if s["name"] == ".rodata"]
    header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0) + tag.encode()
    if (table.definitions.get(tag + "_descriptor") != descriptor or off < 0
            or payload[off:off + len(header)] != header):
        raise ValueError("Missing camera BNR descriptor")
    root, = [u for u in local if u.name == tag + "_0000"]
    if root.definitions != {root.name: base} or root.parts[".text"][0] != base:
        raise ValueError("Invalid camera module entry")
    check_sites(tag, root, image, fields, pal_shift=pal)
    tail = storage(directory, tag, fields, image, base)
    changes = {"gPathData_80114010": "gObjPathScaleVector"}
    if tag == "OBJ_SCAM":
        changes["gPlayer2Info"] = "sf_gPlayer2Info"
    else:
        # The GMD routine outputs six halfwords at offsets 0..10.
        writer = shared["MAIN"]["EGSDisplayGetGMDTextureInfo"]
        code, = [s["data"] for s in c.read_elf(writer.path)["sections"] if s["name"] == ".text"]
        stores = [w & 65535 for w, in struct.iter_unpack("<I", code) if w >> 21 == (41 << 5 | 5)]
        if sorted(stores) != list(range(0, 12, 2)):
            raise ValueError("Unexpected texture info record")
    refs = {changes.get(n, n): a for n, a in root.references.items()}
    if len(refs) != len(root.references):
        raise ValueError("Repeated camera module binding")
    for name, address in refs.items():
        dest = ("INIT" if name in ("InitFunction_08D70", "IMAGEObjInit") else
                bank if name == "OBJ_SCAM_0CC8" else "MAIN")
        if name in fields:
            owner = tail
        else:
            owner, = [u for u in shared[dest].values() if name in u.definitions]
        if owner.definitions[name] != address:
            raise ValueError(f"Wrong provider for {name}")
    path = directory / (tag.lower() + "_entry.o")
    path.write_bytes(root.path.read_bytes())
    c.rename_symbols(path, changes)
    return [replace(root, path=path, references=refs), tail]
