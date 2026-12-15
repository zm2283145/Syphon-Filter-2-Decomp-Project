"""State 8 in MainLoop consumes INIT's loading text and briefing plasma."""
import struct

import combined as c
from menu_bank import reloc
from mission_storage import Access, verify_accesses


def check(images, rows):
    for pos, values in rows.items():
        expected = struct.pack(f"<{len(values)}I", *values)
        if len(images) != 2 or any(img[pos:pos + len(expected)] != expected for img in images):
            raise ValueError(f"Loading screen evidence mismatch at {pos:#x}")


def pairs(unit, base, symbol, sites):
    elf = c.read_elf(unit.path)
    table, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    start = unit.parts[".text"][0] - base
    seen = [(start + pos, info & 255) for pos, info in struct.iter_unpack("<II", table)
            if elf["symbols"][info >> 8]["name"] == symbol]
    if sorted(seen) != [(p + offset, kind) for p in sites for offset, kind in ((0, 5), (4, 6))]:
        raise ValueError(f"Wrong {unit.name} relocation pairs for {symbol}")


def validate(runs):
    _, images, base = runs["MAIN"][1]
    _, init, origin = runs["INIT"][1]
    main = {u.name: u for u in runs["MAIN"][2]}
    overlay = {u.name: u for u in runs["INIT"][2]}
    loop = main["MainLoop"]
    setup = overlay["InitFunction_04854"]
    runtime = main["runtime"]
    verify_level_fields(runtime, overlay, init, origin)
    addr = runtime.definitions["D_8011F634"]
    if (runtime.parts[".bss.D_8011F634"] != (addr, 4, None)
            or overlay["SetupTerrain"].references["terrainLoadMode"] != addr):
        raise ValueError("Unexpected resident terrain control word")
    check(init, {0x9F68: (0x24020005, 0x3C018012, 0xAC22F634)})
    pairs(overlay["SetupTerrain"], origin, "terrainLoadMode", [0x9F6C])
    verify_accesses("MAIN", images, base, main.values(), {"D_8011F634": (addr - base, 4)}, (
        Access("TerrainUpdateActivation", "D_8011F634", 0x93018, (0x3C018012, 0xAC22F634)),
        Access("TerrainUpdateActivation", "D_8011F634", 0x93464, (0x3C048012, 0x8C84F634)),
        Access("TerrainUpdateActivation", "D_8011F634", 0x93858, (0x3C028012, 0x8C42F634))))
    # ParticleInit clears flags and life in each of the 120 MAIN particles.
    particle = overlay["ParticleInit"]
    check(init, {
        0xC00C: (0x3C048013, 0x2484FCBC),
        0xC044: (0x3C018013, 0x00250821, 0xA427FCC2, 0x24A50074, 0x8C820000, 0x26100001,
                 0x00461024, 0xAC820000, 0x2A020078, 0x1440FFF6, 0x24840074),
        0xC0F8: (0x3C018012, 0xA020F830, 0x3C018012, 0xA020F82C, 0x3C018012, 0xA020F828,
                 0x3C018013, 0xAC203304, 0x3C018013, 0xAC203300, 0x3C018013, 0xAC2032FC),
    })
    pairs(particle, origin, "D_8011F82C", [0xC100])
    pairs(particle, origin, "D_80133300", [0xC118])
    defs = runtime.definitions
    for field, addr in (("D_8011F82C", defs["D_8011F828"] + 4),
                        ("D_8012FCBC", defs["D_8012FC9C"] + 32),
                        ("D_80133300", defs["particleWind"] + 4)):
        if particle.references[field] != addr or defs[field] != addr:
            raise ValueError(f"Invalid ParticleInit field {field}")
    # State 8 is pushed after INIT creates the text. A demo loads into
    # the cache at +32 KiB instead of executing the overlaid MENU there.
    check(images, {
        0xF92D8: (0x80029B1C,),
        0x1A428: (0x3C048017, 0x8C848888, 0x2785021C, 0x0C02A01A),
        0x1A460: (0x3C018017, 0xAC228888),
        0x1A49C: (0x3C058011, 0x24A58AA0, 0x00021080, 0x3C018011, 0x00220821, 0x8C26C874,
                  0x3C028015, 0x2442A150, 0x3C018012, 0xAC22F69C, 0x0C03C117, 0x02002021, 0x02002021,
                  0x3C058012, 0x24A5F69C, 0x0C00AC34, 0x24061000),
        0x1A510: (0x3C048017, 0x24849BC0, 0x0C0309B5),
        0x1A538: (0x3C048017, 0x8C848888),
    })
    pairs(loop, base, "D_8014A150", [0x1A4B4])
    pairs(loop, base, "D_8011F69C", [0x1A484, 0x1A4BC, 0x1A4D0])
    pairs(loop, base, "D_80168888", [0x1A428, 0x1A460, 0x1A538])
    pairs(loop, base, "D_80169BC0", [0x1A510])
    reloc(loop, base, [0x1A4D8], "SysLoadData", 4)
    reloc(loop, base, [0x1A518], "PlasmaRun", 4)
    cache = runtime.definitions["_SN_OVL_tcache_org"]
    if (base != 0x8000F800 or origin != 0x80158878 or cache != 0x80142150
            or loop.references["D_8014A150"] != cache + 0x8000
            or cache + 0x9000 > runtime.definitions["_SN_OVL_title_org"]
            or any(img[0xF92A0:0xF92B1] != b"\\COMMON\\%s.DEM;1\0" for img in images)):
        raise ValueError("Invalid demo destination")
    check(init, {
        0x43D8: (0x3C108017, 0x26109BC0, 0x02002021, 0x2405000A, 0x24060020, 0x0C030918, 0x2407001A),
        0x4914: (0x3C048012, 0x24840AE0, 0x0C00557B, 0x24050190),
        0x4984: (0x3C038012, 0x2463F5B0, 0x3C02800C, 0x244233F0, 0xAC620000, 0x3C018012, 0xAC23F6B8),
        0x5220: (0x0C029C0E, 0x24070055, 0x00402021, 0x3C018017, 0xAC248888),
        0x526C: (0x0C02A004, 0x00003821, 0x0C00AF11, 0x24040008),
    })
    pairs(setup, origin, "D_80168888", [0x522C, 0x523C, 0x525C, 0x52A0])
    pairs(setup, origin, "D_80120AE0", [0x4914])
    pairs(setup, origin, "D_8011F060", [0x4AD0, 0x4AF8, 0x4ED4])
    pairs(setup, origin, "D_801279AB", [0x5180])
    pairs(setup, origin, "D_800C33F0", [0x498C])
    for name, site in (("D_8011F550", 0x4D7C), ("D_8011F578", 0x509C), ("D_8011F584", 0x4DA4),
                       ("D_8011F5B0", 0x4984), ("D_8011F690", 0x50D8)):
        pairs(setup, origin, name, [site])
        if setup.references[name] != runtime.definitions[name]:
            raise ValueError(f"Wrong INIT storage provider for {name}")
    reloc(setup, origin, [0x4924, 0x5274], "SysStatePush", 4)
    reloc(overlay["InitFunction_04250"], origin, [0x43EC], "PlasmaInit", 4)
    if (loop.references["D_80168888"] != setup.references["D_80168888"]
            or setup.references["D_80168888"] != overlay["InitData_0FEF8"].definitions["gLoadingString"]
            or overlay["InitFunction_04250"].references["D_8016FEE0"] != loop.references["D_80169BC0"]
            or loop.references["D_80169BC0"] != overlay["init_runtime"].definitions["D_80169BC0"]):
        raise ValueError("Unverified loading-screen storage")
    # The excluded animation archive lies exactly between the last
    # UpdateScenery instruction and gCASDat. It earns no data credit.
    text, length, _ = main["UpdateScenery"].parts[".text"]
    start = text + length
    end = main["gCASDat"].definitions["gCASDat"]
    row, = [r for r in c.config("main_code_exclusions")["ranges"] if int(r["start"], 16) == start]
    if (setup.references["D_800C33F0"] != start or end != int(row["end"], 16)
            or end - start != row["size"] or row["size"] != 169580):
        raise ValueError("Invalid player animation archive extent")
    for img in images:
        archive = img[start - base:end - base]
        _, entries = c.hog.parse(archive)
        if (c.digest(archive) != row["sha256"] or len(entries) != 166
                or entries[0][0] != "CLIMBA.HAN" or entries[-1][0] != "WKRHL2.UPR"):
            raise ValueError("Invalid player animation archive")


def verify_level_fields(runtime, overlay, init, origin):
    load = "iLevelLoadDatFile"
    strings = "iLevelLoadStringDatFile"
    fields = {name: (runtime.definitions[name] - origin, size) for name, size in (
        ("InitGlobal_8011F5A0", 1), ("D_8011F9D4", 4), ("terrainHeader", 4), ("terrainCacheBase", 4),
        ("D_8012B114", 0x90))}
    if any(runtime.parts[".bss." + name] != (pos + origin, size, None)
           for name, (pos, size) in fields.items()):
        raise ValueError("Invalid resident INIT fields")
    verify_accesses("INIT", init, origin, overlay.values(), fields, (
        Access("SetupTerrain", "terrainHeader", 0xA020, (0x3C018012, 0xAC36F978)),
        Access("SetupTerrain", "terrainCacheBase", 0xA3E4, (0x3C018012, 0xAC23F97C)),
        Access("SNEAKFAILObjInit", "InitGlobal_8011F5A0", 0x8F88, (0x3C018012, 0xA026F5A0)),
        Access("ScriptInit", "D_8011F9D4", 0xC834, (0x3C058012, 0x24A5F9D4)),
        Access("ScriptInit", "D_8011F9D4", 0xC84C, (0x3C038012, 0x8C63F9D4)),
        Access(load, "D_8012B114", 0x3140, (0x3C028013, 0x2442B114)),
        Access(load, "gLevData", 0x3148, (0x3C018012, 0xAC22F6E0)),
        Access(load, "gLevData", 0x315C, (0x3C058012, 0x24A5F6E0)),
        Access(strings, "gLevData", 0x2F24, (0x3C038012, 0x8C63F6E0)),
        Access(strings, "D_8012B114", 0x2F50, (0x3C068013, 0x24C6B114)),
        Access(strings, "gLevData2", 0x2F80, (0x3C018012, 0xAC22F6C4))))
    # 0x1000 is the transfer request. Only the header through +0x90,
    # before the 16-byte room records, is placed as resident storage.
    check(init, {
        0x3140: (0x3C028013, 0x2442B114, 0x3C018012, 0xAC22F6E0, 0x12000006, 0,
                 0x27A40010, 0x3C058012, 0x24A5F6E0, 0x0C00AC34, 0x24061000, 0x0C056DE5),
        0x2F44: (0x8C620088, 0x24060001, 0xA3A60018, 0x3C068013, 0x24C6B114, 0x00021100,
                 0x24420090, 0x00621821, 0x00661823, 0x00031882, 0x00031080, 0x00461021,
                 0x24630010, 0x00031880, 0x00661821, 0x3C018012, 0xAC22F6C4),
        0xC83C: (0x0C00AC34, 0x00003021, 0x10400035, 0x00002821, 0x3C038012, 0x8C63F9D4, 0, 0x8C620000),
    })
    reloc(overlay[load], origin, [0x3164], "SysLoadData", 4)
    reloc(overlay[load], origin, [0x316C], "func_8015B794", 4)
    reloc(overlay["ScriptInit"], origin, [0xC83C], "SysLoadData", 4)
