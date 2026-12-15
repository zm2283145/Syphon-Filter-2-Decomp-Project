"""Prove the US VEH timer path uses s7 for its callback and gp for MAIN."""
import struct

import combined


MODULE = 0x80180000  # link origin only, loaded dynamically by __relocDispatch
DRIVE = "OBJ_VEH_1358"
QUEUE = "OBJ_VEH_1308"
CALLBACK = "OBJ_VEH_1250"


def _text(unit):
    obj = combined.read_elf(unit.path)
    if obj["type"] != 1:
        raise ValueError("VEH proof requires relocatable inputs")
    text, = [s["data"] for s in obj["sections"] if s["name"] == ".text"]
    rel, = [s["data"] for s in obj["sections"] if s["name"] == ".rel.text"]
    return text, [(off, tag & 255, obj["symbols"][tag >> 8]["name"])
                  for off, tag in struct.iter_unpack("<II", rel)]


def _words(data, offset, *expected):
    if (offset < 0 or offset + 4 * len(expected) > len(data)
            or struct.unpack_from(f"<{len(expected)}I", data, offset) != expected):
        raise ValueError(f"Unexpected VEH instruction or descriptor at {offset:#x}")


def _resident(support, name, address):
    unit, source = support[name]
    if (unit.definitions.get(name) != address or source.base != 0x8000F800
            or len(source.images) != 2):
        raise ValueError(f"Wrong VEH resident provider for {name}")
    return unit, source


def register_sites(data):
    """Explicit s7 and gp operands in this set of integer MIPS routines."""
    seen = []
    for i, (w,) in enumerate(struct.iter_unpack("<I", data)):
        op = w >> 26
        if op not in (2, 3) and ((w >> 21) & 31 in (23, 28) or (w >> 16) & 31 in (23, 28)
                                  or op == 0 and (w >> 11) & 31 in (23, 28)):
            seen.append((4 * i, w))
    return seen


def verify(local, support, retail):
    if retail.base != MODULE or not retail.images or combined.GP != 0x8011EC64:
        raise ValueError("Wrong VEH or MAIN link origin")
    # jalr a1,t0 sets a1 to the entry just past the delay slot. Its first
    # two words hold the resolved block pointer and the loaded bit.
    descriptor, = [u for u, _ in support.values() if "OBJ_VEH_descriptor" in u.definitions]
    start = 0x80108B7C
    if descriptor.definitions["OBJ_VEH_descriptor"] != start:
        raise ValueError("Wrong VEH descriptor")
    raw, = [s["data"] for s in combined.read_elf(descriptor.path)["sections"] if s["name"] == ".rodata"]
    header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0) + b"OBJ_VEH\0"
    pos = start - descriptor.parts[".rodata"][0]
    if pos < 0 or raw[pos:pos + len(header)] != header:
        raise ValueError("Missing VEH template")
    stub, _ = _resident(support, "__reloc", 0x80010000)
    dispatch, source = _resident(support, "__relocDispatch", 0x8002A094)
    timer, _ = _resident(support, "SysExeTickQueueTimer", 0x8002C5EC)
    ambient, _ = _resident(support, "ObjectStartAmbientSoundCheck", 0x80044F80)
    song, _ = _resident(support, "ObjectPlaySong", 0x80044E38)
    if (ambient.references.get("ObjectPlaySong") != 0x80044E38
            or _text(ambient)[1] != [(0x1C, 4, "ObjectPlaySong")]):
        raise ValueError("Unexpected VEH ambient return path")
    if (_text(stub)[1] != [(0, 5, "__relocDispatch"), (4, 6, "__relocDispatch")]
            or (0x68, 4, "EGSHogGetBlockByName") not in _text(dispatch)[1]
            or dispatch.references.get("EGSHogGetBlockByName") != 0x80026E00
            or timer.references.get("exeTickTimerList") != combined.GP + 0x8DC
            or [r for r in _text(timer)[1] if r[1] == 7] !=
               [(i, 7, "exeTickTimerList") for i in (8, 0x4C, 0xA8)]):
        raise ValueError("Wrong MAIN trampoline or timer GP relocations")
    for image in source.images:
        _words(image, 0x3579C, 0x0C01138E, 0xAFA30018, 0x8FBF0020, 0x27BD0028, 0x03E00008, 0)
        for unit in (ambient, song):
            addr, size, digest = unit.parts[".text"]
            pos = addr - source.base
            data = image[pos:pos + size]
            if combined.digest(data) != digest or register_sites(data):
                raise ValueError(f"Unexpected direct gp/s7 use in {unit.name}")
        pos = start - source.base
        if image[pos:pos + len(header)] != header:
            raise ValueError("Retail VEH template differs")
        _words(image, 0x80010000 - source.base, 0x3C088003, 0x2508A094, 0x01000008, 0)
        pos = 0x8002A094 - source.base
        _words(image, pos + 0xC, 0xAFB70044, 0x00A0B821)
        _words(image, pos + 0x68, 0x0C009B80, 0x02E03021, 0x8EE20004, 0, 0x34420001,
               0xAEE20004, 0x8EE20000, 0, 0x0040B821, 0x02002021, 0x00002821, 0x02203021,
               0x0040F809, 0x02403821, 0x8FBF0048, 0x8FB70044)
        for site, word in ((8, 0x8F8508DC), (0x4C, 0x278408DC), (0xA8, 0x278408DC)):
            _words(image, 0x8002C5EC - source.base + site, word)
    objects = {u.name: u for u in local}
    # Only the final two routines are candidates for additional link credit.
    # The earlier callers establish how s7 reaches these functions.
    for offset, sites, target in ((0, (0xC4, 0x1B4), 0x10DC), (0x10DC, (0x11C,), 0x1358),
                                  (0x1358, (0x3D0,), 0x1308)):
        caller = objects[f"OBJ_VEH_{offset:04X}"]
        callee = f"OBJ_VEH_{target:04X}"
        if (caller.parts[".text"][0] != MODULE + offset
                or caller.references.get(callee) != MODULE + target
                or [r for r in _text(caller)[1] if r[2] == callee] != [(i, 10, callee) for i in sites]):
            raise ValueError("Wrong VEH path relocation")
        for site in sites:
            pc = offset + site
            for image in retail.images:
                _words(image, pc, 0x04110000 | (((target - pc - 4) // 4) & 0xFFFF))
    queue = objects[QUEUE]
    text, relocs = _text(queue)
    if (queue.references != {"ObjectStartAmbientSoundCheck": 0x80044F80, CALLBACK: MODULE + 0x1250,
                             "SysExeTickQueueTimer": 0x8002C5EC}
            or objects[CALLBACK].definitions.get(CALLBACK) != MODULE + 0x1250
            or relocs != [(0x20, 4, "ObjectStartAmbientSoundCheck"), (0x2C, 7, CALLBACK),
                          (0x34, 4, "SysExeTickQueueTimer")]):
        raise ValueError("Unexpected VEH timer relocations")
    _words(text, 0x28, 0x02E02021, 0x24840000)
    for image in retail.images:
        _words(image, 0x1328, 0x0C0113E0, 0xAFA00010, 0x02E02021, 0x24841250,
               0x24050005, 0x0C00B17B, 0x02003021)
    for name, moves in (("OBJ_VEH_0000", [(0x594, 0x02E03021), (0x59C, 0x02E03821), (0x63C, 0x02E03821)]),
                        ("OBJ_VEH_10DC", []), (DRIVE, []), (QUEUE, [(0x28, 0x02E02021)]), (CALLBACK, [])):
        # Check every explicit gp/s7 operand in these MIPS I routines. Do
        # not interpret jump-target bits or immediates as register fields.
        unit = objects[name]
        addr, size, sha = unit.parts[".text"]
        pos = addr - MODULE
        for image in retail.images:
            data = image[pos:pos + size]
            if len(data) != size or combined.digest(data) != sha:
                raise ValueError(f"Incorrect VEH retail span for {name}")
            if register_sites(data) != moves:
                raise ValueError(f"Unexpected gp/s7 use in {name}")
