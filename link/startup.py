"""Translate the two measured SNMAIN spans and verify their actual storage."""
import struct

import combined as c
from mission_storage import signed_low


def section_refs(obj):
    sections = {s.name: s for s in obj.sections.values()}
    sbss, data = sections[".sbss"], sections[".data"]
    text, ctors = sections[".text"], sections[".ctors"]
    expected = {("__SN_ENTRY_POINT", text.id, 0), ("__main", text.id, 168),
                ("__do_global_dtors", text.id, 280), ("__heapbase", data.id, 4),
                ("__heapsize", data.id, 8)}
    if (not expected <= set(obj.xdefs.values()) or sbss.data or sbss.bss != 4
            or ctors.data or ctors.bss or ctors.patches or data.data != bytes(36)):
        raise ValueError("Unexpected SNMAIN declarations")

    def length(sec):
        return (("op", 46), ("secstart", sec.id), ("secend", sec.id))

    def offset(sec, pos):
        return (("op", 44), ("secbase", sec.id), ("const", pos))

    descriptors = [p for i, sec in enumerate((text, data, sections[".bss"]))
                   for p in ((12 + i * 8, 16, ("secstart", sec.id)), (16 + i * 8, 16, length(sec)))]
    if list(data.patches) != descriptors:
        raise ValueError("Wrong SNMAIN section descriptors")
    # All patched immediate fields start at zero in this library.
    return {
        ("secstart", sbss.id): ("D_8011F488", 4, 0),
        ("secend", sections[".bss"].id): ("_SN_OVL_tcache_org", 0, 0),
        ("secstart", sections[".sdata"].id): ("_gp", 0, 0),
        offset(data, 0): ("D_8011CF88", 16, 0),
        offset(data, 4): ("D_8011CF9C", 0, 0),
        offset(data, 8): ("D_8011CFA0", 0, 0),
        offset(sbss, 0): ("snSavedReturn", 0, 0),
        ("secstart", ctors.id): ("D_8011F488", 4, 0),
        (("op", 50), ("const", 4), length(ctors)): ("snConstructorCount", 0, 0),
    }


def saved_return(images, start):
    addresses = set()
    if len(images) != 2:
        raise ValueError("Expected both executables")
    for img in images:
        if img[:8] != b"PS-X EXE" or struct.unpack_from("<I", img, 16)[0] != start + 0x8000F800:
            raise ValueError("Wrong entry point in EXE header")
        for site, op in ((116, 0xAC3F), (144, 0x8FFF)):
            hi, lo = struct.unpack_from("<II", img, start + site)
            if (hi >> 16, lo >> 16) != ((0x3C01 if site == 116 else 0x3C1F), op):
                raise ValueError("Unexpected startup return address access")
            addresses.add(((hi & 65535) << 16) + signed_low(lo))
    if len(addresses) != 1:
        raise ValueError("Conflicting startup return address slots")
    return addresses.pop()


def declarations(units, images, base, entry, *, pal_shift=None):
    rows = {u.name: u for u in units}
    owner = rows["MainData_8011BD98"]
    fields = owner.definitions
    first = fields["D_8011CF88"] + 16
    scope = c.config("main_data_scope")
    regions = {s["name"]: (int(s["start"], 16), int(s["end"], 16)) for s in scope["sections"]}
    bounds, expected_gp, bss_size = c.BSS, c.GP, 0x22704
    if pal_shift:
        bounds = pal_shift(0x8011F558), pal_shift(0x80142384)
        expected_gp, bss_size = pal_shift(0x8011ED28), 0x2286C
        data_start = pal_shift(0x8010C2A8)
        regions = {"rdata": (pal_shift(0x801088A0), data_start), "data": (data_start, expected_gp),
                   "sdata": (expected_gp, bounds[0])}
    last = rows["MainSdata_8011F11C"]
    gp = rows["MainSdata_8011EC64"].definitions["_gp"]
    data = regions["data"][0]
    start = owner.references["L_80010000"]
    bss = owner.references["D_8011FA4C"]
    saved = saved_return(images, entry - base)
    if (base != 0x8000F800 or start != base + 2048 or owner.references["hmdMin"] != data
            or regions["data"][1] != gp or regions["sdata"] != (gp, bounds[0]) or gp != expected_gp
            or last.definitions["D_8011F488"] + 4 != bounds[0]
            or sum(last.parts[".sdata"][:2]) != bounds[0] or bss + bss_size != bounds[1]
            or fields["D_8011CF9C"] != first + 4 or fields["D_8011CFA0"] != first + 8
            or {u.references["CueNextRead"] for u in units if "CueNextRead" in u.references} != {saved + 4}):
        raise ValueError("Unexpected startup memory layout")
    symbols = {s["name"]: s["size"] for s in c.read_elf(owner.path)["symbols"]}
    if [symbols[n] for n in ("D_8011CF88", "D_8011CF9C", "D_8011CFA0")] != [20, 4, 28]:
        raise ValueError("Invalid SDK data owners")
    end = regions["rdata"][0]
    record = struct.pack("<9I", 0, 0, 0, start, end - start, data, gp - data, bss, bounds[1] - bss)
    if any(img[first - base:first - base + 36] != record for img in images):
        raise ValueError("Invalid section metadata")
    return {"snSavedReturn": saved, "snConstructorCount": 0, "_SN_OVL_tcache_org": bounds[1]}


def translate(lib, table, pending, result, definitions, units, images, base, directory, *,
              pal_shift=None, first_index=0):
    if [r["name"] for r in pending] != ["__SN_ENTRY_POINT", "__main"]:
        raise ValueError("Unexpected remaining SDK exports")
    obj, = [m.obj for m in c.psyq_lib.parse_lib((lib / "LIBSN.LIB").read_bytes()) if m.name == "SNMAIN"]
    refs = section_refs(obj)
    entry = int(pending[0]["address"], 16)
    defs = definitions | declarations(units, images, base, entry, pal_shift=pal_shift)
    expected = (0x800296E0, pal_shift(0x80104978)) if pal_shift else (0x80029624, 0x801047B0)
    if (int(pending[1]["address"], 16) != entry + 168 or (defs["main"], defs["InitHeap"]) != expected
            or defs["_stacksize"] + 4 != defs["_ramsize"]):
        raise ValueError("Wrong startup exports")
    for row, size, patches in zip(pending, (168, 112), (22, 8), strict=True):
        routine = table["LIBSN.LIB", "SNMAIN", row["name"]]
        if len(routine[0]) != row["size"] or size != row["size"] or len(routine[1]) != patches:
            raise ValueError("Wrong startup routine extent")
        asm = c.sdk_assembly(row["name"], routine, defs, section_refs=refs)
        if not asm:
            raise ValueError("Unsupported SDK startup relocation")
        result.append(c.translated_export(directory, first_index + len(result), row, asm,
                                          gp=defs["_gp"] if pal_shift else c.GP))


def verify_entry(path, selected, tags, images):
    """Verify the entry and direct startup chain in the final shared ELF."""
    by_name = {u.name: u for u in selected}
    symbols = {s["name"]: s for s in c.read_elf(path)["symbols"] if s["binding"]}
    entry, = struct.unpack_from("<I", path.read_bytes(), 24)
    if (len(images) != 2 or any(struct.unpack_from("<I", img, 16)[0] != entry for img in images)
            or entry != symbols["__SN_ENTRY_POINT"]["value"]):
        raise ValueError("Unexpected linked entry point")
    for caller, target in (("__SN_ENTRY_POINT", "InitHeap"), ("__SN_ENTRY_POINT", "main"),
                           ("main", "__main"), ("main", "MainLoop")):
        symbol = symbols[target]
        if (tags[caller] != "MAIN" or tags[target] != "MAIN"
                or symbol["type"] != 2 or not 0 < symbol["section"] < 0xFF00
                or by_name[caller].references.get(target) != symbol["value"]
                or (symbol["value"], symbol["size"]) != by_name[target].parts[".text"][:2]):
            raise ValueError(f"Invalid entry call to {target}")
