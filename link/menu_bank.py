"""MENU in the shared texture-cache window, with separate MOVIE file bytes."""
import struct

import combined as c
from mission_storage import Access, verify_accesses


def words(images, expected):
    if len(images) != 2 or any(
            image[off:off + len(seq) * 4] != struct.pack(f"<{len(seq)}I", *seq)
            for image in images for off, seq in expected.items()):
        raise ValueError("Invalid MENU bank evidence")


def reloc(unit, base, positions, symbol, kind):
    elf = c.read_elf(unit.path)
    table, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    start = unit.parts[".text"][0] - base
    seen = [(start + pos, info & 255) for pos, info in struct.iter_unpack("<II", table)
            if elf["symbols"][info >> 8]["name"] == symbol]
    if sorted(seen) != [(off, kind) for off in positions]:
        raise ValueError(f"Unexpected {unit.name} relocation for {symbol}")


def verify_state(units, images, base):
    """State 7 requests MENU through SysStall. Check stream and fallback destinations."""
    words(images, {
        0xF98CC: (0x8002BC0C,), 0x1C40C: (0x10A00006, 0, 0x27840278, 0x3C068003,
                                          0x24C6B698, 0x0C00ADFC, 0x2405000E),
        0x1BFF8: (0x00808021,), 0x1C074: (0x1200000E, 0x27A40010, 0x27850270,
                    0x0C03C117, 0x02003021, 0x3C048012, 0x248479C0, 0x0C03E096,
                    0x27A50010, 0x3C058003, 0x24A5B788, 0x0C00ACA8, 0x27A40010),
        0x1BACC: (0x24A59094, 0x0C03C117, 0x02003021),
        0x1BB04: (0x3C058014, 0x24A52150, 0x3C060001, 0x24C69800, 0x92020000,
                  0x3C07FF00, 0xAFB20010, 0x0C028F6E),
        0x1C120: (0x3C048012, 0x248479C0, 0x3C058014, 0x24A52150, 0x0C00AD31, 0x00003021),
        0xF92D4: (0x80029AAC,), 0x1A2AC: (0x3C018012, 0xA032F658, 0x0C052AB4),
    })
    if (base != 0x8000F800 or c.GP != 0x8011EC64
            or any(img[0x10F6D4:0x10F6E1] != b"%s.OVL\0\0MENU\0" or
                   img[0xF9894:0xF989E] != b"\\BIN\\%s;1\0" for img in images)):
        raise ValueError("Unexpected MENU loader names")
    source = {u.name: u for u in units}
    for caller, site, symbol, kind in (
            ("iSysStartState", 0x1C414, "sf_sys_menu_stall_name_8011eedc", 7),
            ("iSysStartState", 0x1C420, "SysStall", 4),
            ("SysStall", 0x1C07C, "sf2_stall_name_format", 7),
            ("SysStall", 0x1C0A0, "SysStreamTextureCacheOverlay", 4),
            ("SysStreamTextureCacheOverlay", 0x1BB20, "StreamOverlay", 4),
            ("SysStallCheck", 0x1C130, "SysLoadOverlay", 4),
            ("MainLoop", 0x1A2B4, "menu_08980", 4)):
        reloc(source[caller], base, [site], symbol, kind)
    if source["MainLoop"].references.get("menu_08980") != 0x8014AAD0:
        raise ValueError("Wrong MENU update entry")


def verify_storage(runs):
    _, images, base = runs["MENU"][1]
    units = runs["MENU"][2]
    source = {u.name: u for u in units}
    main = next(u for u in runs["MAIN"][2] if u.name == "runtime")
    _, init_images, init_base = runs["INIT"][1]
    verify_accesses("INIT", init_images, init_base, runs["INIT"][2],
                    {"gBriefings": (main.definitions["gBriefings"] - init_base, 4)},
                    [Access("iLevelLoadDatFileInit", "gBriefings", 0x98C, (0x3C018012, 0xAC22F5C8))])
    fields = {key: (owner.definitions[key] - base, width)
              for owner, definitions in (
                  (main, {"gBriefings": 4, "D_8012A90D": 1, "D_8013E6AA": 2}),
                  (source["menu_runtime"], {"mapTextLines": 24, "menuItems_8014B1F8": 396,
                   "MenuTable_8014B288": 252, "mPrevMenuModes": 22, "groupText0": 201, "groupText1": 100}))
              for key, width in definitions.items()}
    fields["D_8012DB4D"] = fields["D_8012A90D"]
    verify_accesses("MENU", images, base, units, fields, [
        Access("iExecuteMain", "gBriefings", 0x1B64, (0x3C028012, 0x8C42F5C8)),
        Access("iInitializeController", "D_8012A90D", 0x67A4, (0x3C058013, 0x90A5A90D)),
        Access("iMenuDoController", "D_8012DB4D", 0x4588, (0x3C018013, 0xA025A90D)),
        Access("menu_05098", "D_8013E6AA", 0x5118, (0x3C078014, 0x94E7E6AA)),
        Access("iPreinitializeMap", "mapTextLines", 0x56CC, (0x3C108015, 0x2610B1D8)),
        Access("menu_04AC4", "menuItems_8014B1F8", 0x4AD4, (0x3C108015, 0x2610B1F8)),
        Access("iInitializeLevel", "MenuTable_8014B288", 0x6664, (0x3C048015, 0x2484B288)),
        Access("iMenuPushMenu", "mPrevMenuModes", 0x129C, (0x3C018015, 0x9024B388), 8),
        Access("menu_04AC4", "groupText0", 0x4BB4, (0x3C118015, 0x2631B3A8)),
        Access("menu_04AC4", "groupText1", 0x4E08, (0x3C128015, 0x2652B40C)),
    ])
    # Verify the 10 shifts reading through slot ten, two 100-byte strides,
    # six map lines, 21 levels and count*12 - 4 in the final row reader.
    words(images, {
        0x1294: (0x24C50001, 0x00051040), 0x12D4: (0x28C2000A, 0x1440FFEE),
        0x4C74: (0xA2200064,), 0x4C8C: (0x26310064,),
        0x4E5C: (0xA2400064,), 0x4E74: (0x26510064,),
        0x56FC: (0x26100004, 0x0C02A004, 0x26310001, 0x2E220006, 0x1440FFF7),
        0x6690: (0x2463000C, 0x2484000C, 0x24C60004, 0x24E70001, 0x28E20015, 0x1440FFF7),
        0x6554: (0x00021840, 0x00621821, 0x00031880, 0x3C018015, 0x00230821, 0x8C22B1F4),
        0x6910: (0x0C03D935,), 0x6A0C: (0x0C03D935,), 0x6B10: (0x0C03D935,),
    })
    reloc(source["iFlashMapMarkers"], base, [0x6910, 0x6A0C, 0x6B10], "rsin", 4)


def previous_row(u, *, items=0x8014B1F8):
    """Recover the signed addend on the count-indexed last item in the scratch ET_REL."""
    old, owner = "menuRows_8014B1F4", "menuItems_8014B1F8"
    elf = c.read_elf(u.path)
    i, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".text"]
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    sites = [(off, info & 255) for off, info in struct.iter_unpack("<II", rel)
             if elf["symbols"][info >> 8]["name"] == old]
    if (u.references[old] + 4 != u.references[owner] or u.references[owner] != items
            or sites != [(0x104, 5), (0x10C, 6)]
            or struct.unpack_from("<6I", elf["sections"][i]["data"], 0xF8) != (
                0x00021840, 0x00621821, 0x00031880, 0x3C010000, 0x00230821, 0x8C220000)):
        raise ValueError("Unexpected MENU last-row addressing")
    data = bytearray(u.path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    start, = struct.unpack_from("<I", data, shoff + i * stride + 16)
    struct.pack_into("<h", data, start + 0x10C, -4)
    u.path.write_bytes(data)
    c.rename_symbols(u.path, {old: owner})
    u.references = {k: a for k, a in u.references.items() if k != old}


def qualify_menu(units, tags):
    """Scope collisions in the copied ET_RELs to their actual local owners."""
    # The old MENU draft labels a call to MAIN rcos as rsin. Resolve only
    # the recorded call to the separately measured SDK entry point.
    flash, = [u for u in units if tags[u.name] == "MENU" and u.name == "iFlashMapMarkers"]
    cosine, = [u for u in units if tags[u.name] == "MAIN" and u.name == "rcos"]
    if (flash.references.get("rsin") != 0x800F64D4
            or cosine.definitions.get("rcos") != 0x800F64D4
            or cosine.parts[".text"][0] != 0x800F64D4):
        raise ValueError("Unverified MENU cosine import")
    c.rename_symbols(flash.path, {"rsin": "rcos"})
    flash.references = {"rcos" if s == "rsin" else s: a for s, a in flash.references.items()}
    qualify_collisions(units, tags)


def qualify_collisions(units, tags):
    outside = {s for u in units if tags[u.name] != "MENU" for s in u.definitions}
    local = [u for u in units if tags[u.name] == "MENU"]
    collisions = {s: a for u in local for s, a in u.definitions.items() if s in outside}
    for u in local:
        for defined, symbols in ((True, u.definitions), (False, u.references)):
            changes = {s: "MENU_" + s for s in symbols if s in collisions}
            if not changes:
                continue
            if any(symbols[s] != collisions[s] for s in changes):
                raise ValueError(f"Invalid MENU binding: {u.name}")
            c.rename_symbols(u.path, changes, defined=defined)
            renamed = {changes.get(k, k): v for k, v in symbols.items()}
            if defined:
                u.definitions = renamed
            else:
                u.references = renamed
