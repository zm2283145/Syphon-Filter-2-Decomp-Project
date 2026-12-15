"""Audit and link US source objects without per-function address assignments."""
import argparse
from collections import defaultdict
from dataclasses import dataclass, replace
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
from time import perf_counter

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "docs/formats/tools"))
import hog
import psximg
from bootstrap_matching import unit_dir
from elf32 import read_elf, write_text_elf
from match_sdk import library_routines, load_manifest
from match_shared import rdata_bytes, rdata_matches, text_overrun
import particle_storage
import psyq_lib
import movie_sdk
import sdk_tags

BUILD = ROOT / "local/build"
GP = 0x8011EC64
BSS = (0x8011F48C, 0x80142150)
TARGETS = ("MAIN", "INIT", "MENU", "MOVIE", "TITLE")
LD = ([str(Path(os.environ["SF_LINK_ZIG"]).resolve()), "ld.lld"]
      if "SF_LINK_ZIG" in os.environ else ["ld.lld"]) + ["-m", "elf32ltsmip"]
CC = ([LD[0], "cc", "-target", "mipsel-freestanding-none"] if "SF_LINK_ZIG" in os.environ
      else ["clang", "-target", "mipsel-none-elf"])


def config(name):
    return json.loads((ROOT / "config" / (name + ".json")).read_bytes())


def digest(data):
    return hashlib.sha256(data).hexdigest()


ASSEMBLER = [*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-x", "assembler", "-c", "-"]
assembler_key = None


def assemble_sdk(text, output):
    """Only cache pre-prepare SDK assembly, never linked bytes or audit results."""
    source = text.encode()
    if assembler_key:
        entry = BUILD / "combined" / "asm-cache" / digest(assembler_key + source)
        if entry.exists():
            data = entry.read_bytes()
            if hashlib.sha256(data[32:]).digest() != data[:32]:
                raise ValueError(f"Corrupt SDK assembly cache: {entry}")
            output.write_bytes(data[32:])
            return
    subprocess.run([*ASSEMBLER, "-o", output], input=source, check=True)
    if assembler_key:
        entry.parent.mkdir(parents=True, exist_ok=True)
        data = output.read_bytes()
        entry.write_bytes(hashlib.sha256(data).digest() + data)


@dataclass
class Unit:
    name: str
    path: Path
    parts: dict
    definitions: dict
    references: dict
    padding: int


def verify_init_globals(uses):
    """Check active INIT references against the surrounding MAIN allocations."""
    def check(origin, offsets):
        if len(uses[origin]) != 1 or None in uses[origin]:
            raise ValueError(f"Invalid MAIN anchor: {origin}")
        base, = uses[origin]
        for symbol, offset in offsets.items():
            if uses[symbol] != {base + offset}:
                raise ValueError(f"Inconsistent INIT storage: {symbol}")

    check("gCASActionData", {"gCASAnimData": 4})
    check("npcVisibilityDistance", {"D_8011F870": 4, "D_8011F874": 8, "msggameDamageSenderID": 12})
    check("generatedIDTick", {"D_8011F89C": 4, "npcGenSlotInc": 8})
    check("gTexturePageMap", {"gVRAMMap": -2 * 33 * 16, "terrainHogName": 64,
                              "D_80136BB4": 64 + 40, "gStreamReqs": 64 + 80})


def shared_level_references(directory, uses):
    """Only active INIT, TITLE and MENU relocations can anchor these MAIN fields."""
    fields = {"InitGlobal_8011F5A0", "terrainHeader", "terrainCacheBase", "D_8011F9D4", "D_8012B114",
              "D_8011F550", "D_8011F578", "D_8011F584", "D_8011F5B0", "D_8011F690",
              "D_80120AE0", "D_801279AB", "D_8011F82C", "D_8012FCBC", "D_80133300",
              "gBriefings", "D_801385D4", "InitArray_8013867C", "InitArray_801385D0", "D_80138558",
              "D_8011F674", "D_8011F688", "InitBytes_8012B0BC", "D_8012B0BC",
              "InitArray_80138304", "D_80138554", "D_80127CB8", "mLevelObjectives",
              "gTextureAnimations", "D_801282CC", "lensFlareResults_8013C9B0", "initResult_8011F6DC",
              "InitArray_8013BB10", "InitArray_8013BB40", "npcData_8013490C", "npcSlots_801340D4",
              "animationResources", "initBuffer_8012A1D4", "InitGlobal_8012A1D4", "alternateOptions",
              "CameraBuffer0", "CameraBuffer1", "CameraBuffer2", "CameraGlobal1", "CameraGlobal2",
              "CameraGlobal3", "InitGlobal_8012C7D8", "D_8012C7D8", "flightState",
              "D_8011F55C", "D_8011F65C", "D_8011F560", "D_8011F568", "D_8011F5A4", "gLevelSpecificFinishGobjInitCallback",
              "D_8012A16C", "D_8011F9E8", "gModelHogs", "gModelHeaders", "D_8013BF04", "D_8013BF10",
              "gNPCGrenadeFrame", "gNPCGrenadeGobj", "extraObject", "skinResources",
              "gCASAnimData", "D_8011F870", "D_8011F874", "D_8011F89C", "terrainHogName", "D_80136BB4"}
    menu_fields = {"D_8012A90D", "D_8013E6AA"}
    title_fields = {"D_8012A504", "mpOptionIndex_8012A544", "tallyArena"}
    files = config("overlay_data_objects")["files"]
    for row in config("overlay_functions")["functions"]:
        target = row["target_file"]
        wanted = {"BIN/INIT.OVL": fields, "BIN/TITLE.OVL": title_fields, "BIN/MENU.OVL": menu_fields}.get(target)
        if not wanted or not wanted.intersection(row.get("linker_symbols", {})):
            continue
        base = int(files[target]["load_address"], 16)
        path = BUILD / "overlay_functions" / unit_dir(row["name"]) / "function.o"
        parts = {".text": row}
        if "rdata_address" in row:
            table = rdata_matches(rdata_bytes(path.with_suffix(".elf")), row["rdata_sha256"])
            if not table:
                raise ValueError(f"Stale switch table: {row['name']}")
            parts[".rodata"] = dict(address=row["rdata_address"], size=len(table), target_sha256=digest(table))
        unit = prepare(row, path, parts, directory / (row["name"] + ".evidence.o"), base)
        for symbol in wanted.intersection(unit.references):
            uses[symbol].add(unit.references[symbol])
    verify_init_globals(uses)
    grenades, = uses["gNPCGrenadeGobj"]
    skins, = uses["skinResources"]
    if (uses["gNPCGrenadeFrame"] != {grenades + 0x78} or uses["InitBytes_8012B0BC"] != {grenades + 0x84}
            or uses["gLevData2"] != {skins + 8}):
        raise ValueError("Inconsistent PlayerInit storage")
    model_hog, = uses["D_8011F9E8"]
    model_anim, = uses["D_8013BF04"]
    if uses["gModelHogs"] != {model_hog + 16} or uses["D_8013BF10"] != {model_anim + 12}:
        raise ValueError("Inconsistent INIT model streaming storage")
    setup = config("title_mp_setup_globals_data")
    path = BUILD / "title_mp_setup_globals_data" / "movies.o"
    unit = prepare(setup, path, {".data": dict(setup, address=setup["link_address"])},
                   directory / "setup.evidence.o", int(files["BIN/TITLE.OVL"]["load_address"], 16))
    uses["mMpArenaNamesSource"].add(unit.references["mMpArenaNamesSource"])
    frames, = uses["CameraBuffer0"]
    cameras, = uses["gCameraList"]
    if (uses["gCameraOriginalProjections"] != {frames - 20} or uses["CameraBuffer1"] != {frames + 0x230}
            or uses["gCameraOriginalMatrices"] != {frames + 0x230 + 0x1950}
            or uses["CameraBuffer2"] != {cameras} or uses["CameraGlobal1"] != {cameras - 4}
            or uses["CameraGlobal3"] != {cameras + 8} or uses["CameraGlobal2"] != {cameras + 12}):
        raise ValueError("Unexpected INIT camera pools")
    sounds, = uses["gObjectSoundTable"]
    if uses["InitGlobal_8012C7D8"] != {sounds + 92} or uses["D_8012C7D8"] != {sounds + 92}:
        raise ValueError("Inconsistent shared target record")
    packets, = uses["scrimPackets"]
    if uses["D_8012A16C"] != {packets + 13 * 32} or uses["animationResources"] != {packets + 13 * 40}:
        raise ValueError("Inconsistent scrim packet and rectangle pools")
    objectives, = uses["mLevelObjectives"]
    if (uses["gTextureAnimations"] != {objectives + 0x34C}
            or uses["D_801282CC"] != {objectives + 0x34C + 8 * 92}
            or uses["SfCamSpringScalar"] != {objectives + 0x34C + 8 * 92 + 2 * 24}):
        raise ValueError("Inconsistent level loader layout")
    levels, = uses["D_801385D4"]
    if (uses["gStringTable"] != uses["D_80138554"] or uses["gStringTable"] != {levels - 32 * 4}
            or uses["gLockedStringTable"] != {levels + 43 * 4}
            or uses["InitArray_80138304"] != uses["gUseMsgs"] or uses["InitBytes_8012B0BC"] != uses["D_8012B0BC"]):
        raise ValueError("Inconsistent shared string layout")


# These linker symbols describe the load map, not storage at the same address.
LOAD_EXPRESSIONS = {
    "snConstructorCount": "SIZEOF(.sn_ctors) / 4",
    "_SN_OVL_tcache_org": "D_8011FA4C + 0x22704",
    "sf2_texture_cache_base": "_SN_OVL_tcache_org",
    "_SN_OVL_title_org": "_SN_OVL_tcache_org + 0x9800",
    "D_8014A150": "_SN_OVL_tcache_org + 0x8000",
    "D_800C33F0": "gCASDat - 169580",
    "_SN_OVL_tcache_size": "_SN_OVL_title_org - _SN_OVL_tcache_org",
    "sf2_static_chunk_start": "_SN_OVL_title_org + 0xcf28",
    "sf2_change_overlay_destination": "sf2_static_chunk_start",
    "gINTRFACEHog": "sf2_change_overlay_destination + 0x11b90",
    "D_80190418": "gINTRFACEHog + 0x26010",
    "D_801B92A8": "ALIGN(D_80190418 + 0x28e8c, 8)",
    "D_00011B90": "ALIGN(D_8016A3D0 + 52, 8) - (D_80168AA8 - 0x10230)",
}


def archive_origins(image, base, start):
    """Walk excluded load-group directories without importing any payload."""
    origins = {}
    for symbol, count, first in (("gINTRFACEHog", 87, "AMGA.TIM"), ("D_80190418", 97, "90SIDE.TIM")):
        origins[symbol] = start
        data = image[start - base:]
        _, blocks = hog.parse(data)
        if len(blocks) != count or blocks[0][0] != first:
            raise ValueError("Unexpected texture archive directory")
        for index, (name, offset, span) in enumerate(blocks):
            size = psximg.parse_tim(data, offset)["size"]
            if not name.endswith(".TIM") or size > span or (index < count - 1 and size != span):
                raise ValueError("Invalid embedded TIM extent")
        end = offset + size
        aligned = (end + 7) & ~7
        if any(data[end:aligned]):
            raise ValueError("Nonzero archive alignment")
        start += aligned
    _, blocks = hog.parse(image[start - base:])
    if [name for name, _, _ in blocks] != ["BEEPSX.VB", "BEEPSX.VH", "GLOBAL.DAT", "INIT.OVL",
                                           "MOVIE.OVL", "TITLE.HOG", "TITLE.OVL", "ZZZZLOAD.TXT"]:
        raise ValueError("Unexpected XLOAD directory")
    origins["D_801B92A8"] = start
    return origins


def loader_symbols(target, uses, bounds):
    files = config("overlay_data_objects")["files"]
    sizes = config("overlay_data_scope")["retail_files"]
    title = int(files["BIN/TITLE.OVL"]["load_address"], 16)
    init = int(files["BIN/INIT.OVL"]["load_address"], 16)
    if target == "MAIN":
        cache = bounds[1]
        if (any(int(files[f"BIN/{t}.OVL"]["load_address"], 16) != cache for t in ("MENU", "MOVIE"))
                or title + sizes["TITLE.OVL"]["size"] != init):
            raise ValueError("Inconsistent overlay load map")
        values = {"_SN_OVL_tcache_org": cache, "sf2_texture_cache_base": cache,
                  "_SN_OVL_title_org": title, "_SN_OVL_tcache_size": title - cache,
                  "sf2_static_chunk_start": init, "sf2_change_overlay_destination": init}
    else:
        if bounds[1] - init != sizes["INIT.OVL"]["size"]:
            raise ValueError("Inconsistent INIT load extent")
        values = {"D_00011B90": bounds[1] - init}
    if any(uses.get(s) != {v} for s, v in values.items()):
        raise ValueError("Inconsistent loader references")
    return values


def verify_cas_flash(units, runtime, images, base):
    """The animation handler loads the same item color as the indexed path."""
    from mission_storage import Access, verify_accesses
    by_name = {u.name: u for u in units}
    fixed, indexed = by_name["PlayerKnifeTaserCAS"], by_name["iPlayerShoot"]
    effect = by_name["EGSAnimGunFlash2"]
    field = "sf_taser_flash_8012F8F0"
    table = runtime.definitions["gWeaponInfo"]
    slot = table + 19 * 36 + 32
    target = effect.parts[".text"][0]
    if (runtime.parts[".bss.gWeaponInfo"] != (table, 34 * 36, None)
            or runtime.definitions.get(field) != slot or effect.definitions.get(effect.name) != target
            or fixed.references.get(field) != slot or indexed.references.get("gWeaponInfo") != table
            or len(images) != 2):
        raise ValueError("Incorrect animation color field")
    pos = fixed.parts[".text"][0] - base + 0x50
    verify_accesses("MAIN", images, base, [fixed], {field: (slot - base, 4)},
                    [Access(fixed.name, field, pos, (0x3C068013, 0x8CC6F8F0))])
    for unit, call in ((fixed, 0x58), (indexed, 0x46C)):
        obj = read_elf(unit.path)
        rel, = [s for s in obj["sections"] if s["name"] == ".rel.text"]
        active = {(off, info & 255, obj["symbols"][info >> 8]["name"])
                  for off, info in struct.iter_unpack("<II", rel["data"])}
        pos = unit.parts[".text"][0] - base
        if (unit.references.get(effect.name) != target or (call, 4, effect.name) not in active
                or any(struct.unpack_from("<2I", img, pos + call) !=
                       (0x0C000000 | ((target >> 2) & 0x03FFFFFF), 0x24050003) for img in images)):
            raise ValueError("Incorrect animation effect call")
        if unit is indexed:
            # The index is multiplied by nine and then four. The load carries
            # a 32-byte addend relative to the start of the item table.
            if (not {(0x460, 5, "gWeaponInfo"), (0x468, 6, "gWeaponInfo")} <= active
                    or any(struct.unpack_from("<6I", img, pos + 0x454) != (
                        0x000310C0, 0x00431021, 0x00021080, 0x3C018013, 0x00220821, 0x8C26F644)
                           for img in images)):
                raise ValueError("Incorrect indexed animation color access")


def verify_fog_field(units, runtime, images, base):
    from mission_storage import Access, verify_accesses
    by_name = {u.name: u for u in units}
    draw, setter = by_name["EGSDisplaySort"], by_name["GsSetFogParam"]
    view = "D_801209E4"
    origin = runtime.definitions["scrimViewSlot"]
    target = setter.parts[".text"][0]
    site = draw.parts[".text"][0] + 0x6DC - base
    start = target - base
    if (runtime.parts[".bss.scrimViewSlot"] != (origin, 5 * 480, None)
            or runtime.definitions.get(view) != origin + 228
            or draw.references.get(setter.name) != target or setter.definitions.get(setter.name) != target
            or setter.parts[".text"][1] < 0x34 or len(images) != 2
            or any(struct.unpack_from("<I", img, site + 8)[0] != 0x0C000000 | ((target >> 2) & 0x03FFFFFF)
                   or struct.unpack_from("<I", img, start + 8)[0] != 0x00808021
                   or struct.unpack_from("<I", img, start + 0x10)[0] != 0x86040000
                   or struct.unpack_from("<I", img, start + 0x1C)[0] != 0x8E040004
                   or struct.unpack_from("<3I", img, start + 0x28) !=
                   (0x92040008, 0x92050009, 0x9206000A) for img in images)):
        raise ValueError("Unexpected camera fog access")
    verify_accesses("MAIN", images, base, [draw], {view: (origin + 228 - base, 11)},
                    [Access(draw.name, view, site, (0x3C048012, 0x248409E4))])


def verify_subdivisions(units, runtime, images, base):
    """Prove the reachable prefix with the assembly producer and the C consumer."""
    by_name = {u.name: u for u in units}
    reader, writer = by_name["sf_func_80013E9C"], by_name["EGSDisplaySortSector"]
    reset = by_name["EGSDisplaySort"]
    count, array = "D_8011F4D8", "D_80121340"
    if (runtime.parts.get(".bss." + array) != (0x80121340, 95 * 32, None)
            or reader.references.get(array) != 0x80121340
            or reader.references.get(count) != GP + 0x874 or reset.references.get(count) != GP + 0x874
            or runtime.parts.get(".bss." + count) != (0x8011F4D8, 4, None) or len(images) != 2):
        raise ValueError("Unexpected subdivision layout")

    def words(unit, pos, expected):
        start, size, _ = unit.parts[".text"]
        if not 0 <= pos <= size - 4 * len(expected) or any(
                struct.unpack_from(f"<{len(expected)}I", img, start - base + pos) != expected
                for img in images):
            raise ValueError(f"{unit.name}: unexpected subdivision access")

    # Count, base, signed bound, rejection branch, stride and destination.
    words(writer, 0x118C, (0x3C088012, 0x8D08F4D8, 0x3C0B8012, 0x256B1340))
    words(writer, 0x11A4, (0x2901005F, 0x1020FEFF, 0x00085140, 0x11A00003, 0x016A5820))
    words(writer, 0x11D8, (0x25080001, 0x3C018012, 0xAC28F4D8, 0xAD640000))
    words(writer, 0x1238, (0xAD68001C,))
    words(reset, 0x4C, (0xAF800874,))
    words(reader, 0x50, (0x8F820874,))
    words(reader, 0x74, (0x00121140, 0x3C038012, 0x24631340, 0x00438021))
    words(reader, 0x190, (0x8F820874, 0x26520001, 0x0242102B, 0x1440FFB6, 0x00121140))
    for unit, expected in ((reset, [(0x4C, 7, count)]),
                           (reader, [(0x50, 7, count), (0x78, 5, array), (0x7C, 6, array),
                                     (0x190, 7, count)])):
        elf = read_elf(unit.path)
        sites = [(pos, info & 255, elf["symbols"][info >> 8]["name"])
                 for s in elf["sections"] if s["name"] == ".rel.text"
                 for pos, info in struct.iter_unpack("<II", s["data"])
                 if elf["symbols"][info >> 8]["name"] in (count, array)]
        if sorted(sites) != expected:
            raise ValueError(f"{unit.name}: unexpected subdivision relocations")


def runtime_storage(directory, units, target="MAIN", bounds=BSS):
    """Place source-defined storage only where the active US references agree."""
    name = "runtime" if target == "MAIN" else target.lower() + "_runtime"
    path = directory / (name + ".o")
    subprocess.run([*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-ffreestanding",
                    "-g0", "-fno-common", "-fdata-sections", "-I", ROOT / "include",
                    "-c", ROOT / "link" / (name + ".c"), "-o", path], check=True)
    elf = read_elf(path)
    uses = defaultdict(set)
    for unit in units:
        for symbol, address in unit.references.items():
            uses[symbol].add(address)
    if target == "MAIN":
        shared_level_references(directory, uses)
        import embedded
        for symbol, address in embedded.dispatch_storage_references(directory).items():
            uses[symbol].add(address)
        counter, address = embedded.efx_counter_reference(directory)
        uses[counter].add(address)
        import level_modules
        level_modules.references(directory, uses)
        lists = embedded.para_list_references(directory)
        if (uses["gMissionFailed"] != {lists["D_8011F644"] - 4}
                or uses["gNightVisionGobjID"] != {lists["D_8011F644"] + 4}
                or uses["gTerrSector"] != {lists["D_8011F67C"] + 4}):
            raise ValueError("Inconsistent MAIN parachute list locations")
        for symbol, address in lists.items():
            uses[symbol].add(address)
        header, = uses["levelLoadHeader"]
        origin, = uses["D_8011FA4C"]
        options, = uses["gMpGameInfo"]
        for symbol, address in embedded.arena_main_references(directory, origin, options).items():
            uses[symbol].add(address)
        if (uses["objActivationList"] != {header - 8} or uses["gameObjectsModelInfo"] != {header + 4}
                or uses["gUserXACallbackFrame"] != {origin - 4} or origin + 0x22704 != BSS[1]):
            raise ValueError("Unexpected MAIN loader or BSS layout")
        movies, = uses["gMovieStartSector"]
        cue, = uses["TheCue"]
        if (uses["gStallName"] != {movies - 16} or uses["gMovieEndSector"] != {movies + 27 * 4}
                or uses["gMoveRequests"] != {movies + 54 * 4}
                or uses["sf_xa_sector_header"] != {cue + 256} or uses["gChannelStatus"] != {cue + 320}):
            raise ValueError("Unexpected movie sector or XA buffer layout")
        fog, = uses["fogHeader"]
        if uses["exeTickTimerArray"] != {fog + 144 * 4}:
            raise ValueError("Unexpected fog header extent")
        edge, = uses["D_8013C7E8"]
        if (uses["negatedList"] != {edge - 1600} or uses["D_8013C938"] != {edge + 336}
                or uses["D_8013C958"] != {edge + 368}):
            raise ValueError("Unexpected edge validation workspace")
        # LevelLoadHMD loads 165 names at index 0 and 20 more at index 165.
        names, = [u for u in units if u.name == "MainDataAnimFiles"]
        sections = read_elf(names.path)["sections"]
        pointers, = [s["data"] for s in sections if s["name"] == ".data"]
        relocs, = [s["data"] for s in sections if s["name"] == ".rel.data"]
        resources, = uses["animationResources"]
        if (names.definitions["gGabeAnimFiles"] != names.parts[".data"][0]
                or names.definitions["gAddlLevelAnimFiles"] != names.definitions["gGabeAnimFiles"] + 166 * 4
                or len(pointers) != 187 * 4 or len(relocs) != 185 * 8
                or pointers[660:664] != bytes(4) or pointers[-4:] != bytes(4)
                or sorted(off for off, info in struct.iter_unpack("<II", relocs) if info & 255 == 2)
                != [i * 4 for i in range(187) if i not in (165, 186)]
                or uses["initBuffer_8012A1D4"] != {resources} or uses["InitGlobal_8012A1D4"] != {resources}
                or uses["gMpGameInfo"] != {resources + 185 * 4}):
            raise ValueError("Inconsistent animation resource layout")
        queue, = uses["mMovementTeleportRequestList"]
        if uses["gWeaponInfo"] != {queue - 0x4C8, queue - 0x4B8}:
            raise ValueError("Unexpected item table views")
        uses["npcItemView"] = {queue - 0x4B8}
        uses["gWeaponInfo"] -= uses["npcItemView"]
        items = queue - 0x4C8
        if (uses["mWeaponUsed"] != {items - 120} or uses["mWeaponAnimPool"] != {items - 240}
                or uses["mWeaponPrev"] != {items - 276} or uses["mWeaponNext"] != {items - 324}
                or uses["mWeaponFramePool"] != {items - 324 - 1088}):
            raise ValueError("Unexpected pickup array layout")
        consumers = {u.name for u in units if "_spu_RQ" in u.references}
        if not {"SpuSetKey", "_SpuSetAnyVoice"} <= consumers:
            raise ValueError("Missing SPU request consumers")
    elif target in ("INIT", "MENU"):
        verify_storage_anchors(target, uses, bounds)
    elif target == "TITLE":
        frame, = uses["D_80157388"]
        if (uses["D_801578F8"] != {frame + 1392} or uses["D_80157E68"] != {frame + 2784}
                or uses["mMovieInterruptTime"] != {frame + 2784 + 1128}):
            raise ValueError("Inconsistent TITLE screen buffers")
        strings, = uses["mStrings"]
        if strings + 0x108 not in uses["mMpPlayerHStrings"]:
            raise ValueError("Missing player name string view")
        if (uses["tallyShortLabels"] != {strings + 117 * 4}
                or uses["D_80158868"] != {strings + 126 * 4}
                or uses["D_8015886C"] != {strings + 127 * 4}
                or uses["D_80158870"] != {strings + 128 * 4}
                or strings + 130 * 4 != bounds[1]):
            raise ValueError("Unexpected TITLE string slots")
        uses["playerNameString"] = {strings + 0x108}
        uses["mMpPlayerHStrings"] -= uses["playerNameString"]
    parts, symbols = {}, {}
    for i, sec in enumerate(elf["sections"]):
        key = sec["name"]
        if not sec["size"] or key in (".reginfo", ".MIPS.abiflags"):
            continue
        if sec["type"] in (4, 9):
            raise ValueError(f"Unexpected runtime relocation: {key}")
        if not sec["flags"] & 2:
            continue
        owner = key.removeprefix(".bss.")
        size = sec["size"]
        if (elf["type"] != 1 or sec["type"] != 8 or not key.startswith(".bss.")
                or len(uses[owner]) != 1 or None in uses[owner]):
            raise ValueError(f"Unsupported runtime section: {key}")
        address, = uses[owner]
        if not bounds[0] <= address < address + size <= bounds[1]:
            raise ValueError(f"Outside confirmed {target} BSS: {owner}")
        parts[key] = (address, size, None)
        for sym in elf["symbols"]:
            if sym["section"] == i and sym["binding"]:
                symbol = sym["name"]
                value = address + sym["value"]
                if uses[symbol] != {value} or sym["value"] + sym["size"] > size:
                    raise ValueError(f"Unverified storage symbol: {symbol}")
                symbols[symbol] = value
        if symbols.get(owner) != address:
            raise ValueError(f"Missing storage definition: {owner}")
    if target in ("MAIN", "INIT"):
        symbols.update(loader_symbols(target, uses, bounds))
    if target == "MAIN":
        if uses["snConstructorCount"] != {0}:
            raise ValueError("Unexpected constructor count")
        symbols["snConstructorCount"] = 0
    unit = Unit(name, path, parts, symbols, {}, 0)
    if not parts or layout_overlaps([unit]):
        raise ValueError("Invalid runtime storage layout")
    return unit


def verify_storage_anchors(target, uses, bounds):
    start, end = bounds
    if target == "INIT":
        size = 0x1960
        anchors = {"D_80168AA8": 0, "InitGlobal_80168AE4": 0x3C, "InitGlobal_80168AE8": 0x40,
                   "shadowTexture_80169798": 0xCF0, "mLevelInitSounds": 0x10F0,
                   "D_80169BC0": 0x1118, "D_8016A3D0": 0x1928, "gINTRFACEHog": size}
    else:
        size = 0x588
        anchors = {"MenuSource_8014B128": 0, "mSelectionRect": 0x90, "mPrevMenuModes": 0x260,
                   "mMenuStringTable": size - 118 * 4}
    if end - start != size or any(uses.get(s) != {start + off} for s, off in anchors.items()):
        raise ValueError(f"Inconsistent {target} storage anchors")


def overlay_storage(target, images, base):
    region, = [r for r in config("overlay_data_scope")["confirmed_bss"] if r["file"] == target + ".OVL"]
    lo, hi = region["start"], region["end"]
    if len(images) != 2 or not 0 <= lo < hi or any(len(img) != hi or any(img[lo:]) for img in images):
        raise ValueError(f"Invalid {target} zero suffix")
    return base + lo, base + hi


def dispatch_views(data, modules):
    """Walk the compiled __reloc templates; the final word before each name is the load flag."""
    header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0)
    pending = set(modules) - {"OBJ_SCEN"}
    fields = []
    offset = 32
    while offset < len(data):
        if data[offset:offset + 24] != header:
            raise ValueError("Invalid dispatch template")
        start = offset + 24
        end = data.index(b"\0", start)
        module = data[start:end].decode("ascii")
        limit = (end + 4) & ~3
        if module not in pending or limit > len(data) or any(data[end:limit]):
            raise ValueError(f"Unexpected dispatch module: {module}")
        pending.remove(module)
        fields.append(f"FIELD_VIEW({module}_descriptor, D_80108AF0, {offset}, {limit - offset});")
        offset = limit
    if pending:
        raise ValueError(f"Missing dispatch modules: {sorted(pending)}")
    return "\n".join(fields)


def verify_title_accesses(target, units, images, base):
    """Check the shared flag and three retail string loads outside the prototype prefix."""
    from mission_storage import Access, verify_accesses
    by_name = {u.name: u for u in units}

    def access(user, field, pos, hi, lo, gap=4):
        return Access(user, field, by_name[user].parts[".text"][0] - base + pos, (hi, lo), gap)

    flag = "sf_main_cheat_available_8011f654"
    if target == "MAIN":
        fields = {flag: (0x8011F654 - base, 1)}
        sites = (access("main", flag, 0x20, 0x3C018012, 0xA020F654),
                 access("MainLoop", flag, 0xE4, 0x3C038012, 0x9063F654))
    else:
        fields = {"gCheatAvailableFlag": (0x8011F654 - base, 1)}
        for owner, field in (("title_runtime", "D_80158868"), ("title_runtime", "D_8015886C"),
                             ("title_runtime", "D_80158870"), ("mModes", "D_80156C10")):
            fields[field] = (by_name[owner].definitions[field] - base, 4)
        sites = (access("iTitleCheat", "gCheatAvailableFlag", 0x48, 0x3C028012, 0x9042F654),
                 access("title_04A18", "D_80158868", 0x110, 0x3C048016, 0x8C848868),
                 access("title_04A18", "D_8015886C", 0x120, 0x3C048016, 0x8C84886C),
                 access("title_0369C", "D_80158870", 0x68, 0x3C058016, 0x8CA58870),
                 access("title_01AC0", "D_80156C10", 0x18, 0x3C018015, 0x8C226C10, 8))
    verify_accesses(target, images, base, units, fields, sites)


def verify_title_data(original, viewed, size):
    """A field view must preserve all source pointers, including repeated callbacks."""
    def layout(elf):
        payload, = [s["data"] for s in elf["sections"] if s["name"] == ".data"]
        rels = sorted((pos, info & 255, elf["symbols"][info >> 8]["name"])
                      for s in elf["sections"] if s["name"] == ".rel.data"
                      for pos, info in struct.iter_unpack("<II", s["data"]))
        if len(payload) < size or any(pos + 4 > size or kind != 2 for pos, kind, _ in rels):
            raise ValueError("Invalid TITLE data relocation")
        return payload[:size], rels
    if layout(original) != layout(viewed):
        raise ValueError("TITLE declaration or pointer changed")


DATA_VIEWS = {"MainDataSysTables": "frame_table_view",
              "MainDataCASLists": "cas_view",
              "MainDataMultiTextures": "texture_view", "MainData_8011D13C": "cd_view",
              "MainRdataBarRGB": "bar_view", "MainSdata_8011F04C": "camera_view",
              "MainDataEdgeGrabSound": "target_view",
              "MainDataEdgeDetection": "edge_view", "MainDataParticles": "particle_view",
              "MainSdata_8011F11C": "small_view", "MainDataPeekXA": "peek_view",
              "MainData_8011BD98": "callback_view", "MainDataInterface": "interface_view",
              "MainDataHmdLighting": "hmd_lighting_view"}
TITLE_VIEWS = {"mMpPlayerEntries": "player", "titleQueryNamerState": "query",
               "mModes": "modes", "mTitleMpMode_mMpPositions": "mp_modes",
               "mTitleCheatKeys": "input"}


def inputs(target):
    main = target == "MAIN"
    filename = None if main else f"BIN/{target}.OVL"
    # The old shared INIT trial is also in overlay_functions at its runtime base.
    manifests = (("shared_functions", "sf2_functions") if main else
                 ("overlay_functions", "movie_sdk_c", "movie_sdk_asm"))
    for manifest in manifests:
        for row in config(manifest)["functions"]:
            if row.get("target_file") != filename:
                continue
            path = BUILD / manifest / unit_dir(row["name"]) / "function.o"
            parts = {".text": row}
            if "rdata_address" in row:
                table = rdata_matches(rdata_bytes(path.with_suffix(".elf")), row["rdata_sha256"])
                if not table:
                    raise ValueError(f"Stale switch table: {row['name']}")
                if row["name"] in ("iGameCameraApplyStackValue", "MovementGobjReset",
                                    "PlayerEdgeGrabCASAnimCB", "iSysStartState"):
                    owner, = [o for o in config("main_data_objects")["objects"]
                              if o["name"].startswith("MainRdataJtbl_") and o["address"] == row["rdata_address"]]
                    if (owner["size"] != len(table) - 4 or table[-4:] != bytes(4)
                            or digest(table[:-4]) != owner["target_sha256"]):
                        raise ValueError(f"Unexpected switch extent: {row['name']}")
                    table = table[:-4]
                parts[".rodata"] = dict(address=row["rdata_address"], size=len(table),
                                        target_sha256=digest(table))
            yield row, path, parts
    group = "main_data" if main else "overlay_data"
    for row in config(group + "_objects")["objects"]:
        if row.get("file") == filename:
            parts = {".rodata" if p["section"] == "rdata" else "." + p["section"]: p
                     for p in row.get("parts", [row])}
            path = BUILD / group / row["name"] / (row["name"] + ".o")
            if row["name"] == "MainRdata_80108AF0":
                section, = [s["data"] for s in read_elf(path)["sections"] if s["name"] == ".rodata"]
                fields = dispatch_views(section, [m["id"] for m in config("bnr_module_scope")["modules"]])
                path = BUILD / "combined" / target / "dispatch_views.o"
                subprocess.run([*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                                "-include", ROOT / row["source_path"], "-include", ROOT / "link/field_view.h",
                                "-x", "c", "-c", "-", "-o", path], input=fields.encode(), check=True)
            view = DATA_VIEWS.get(row["name"])
            if view:
                path = BUILD / "combined" / target / (view + ".o")
                subprocess.run([*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                                "-ffreestanding", "-fno-zero-initialized-in-bss", "-include", ROOT / row["source_path"],
                                "-c", ROOT / "link" / (view + ".c"), "-o", path], check=True)
            yield row, path, parts
    if target in ("MOVIE", "TITLE"):
        pattern = "movie_data_globals.json" if target == "MOVIE" else "title_*_data.json"
        for manifest in sorted((ROOT / "config").glob(pattern)):
            row = config(manifest.stem)
            path = BUILD / manifest.stem / ("mModes.o" if row["name"] == "mModes" else "movies.o")
            view = TITLE_VIEWS.get(row["name"])
            if view:
                original = path
                path = BUILD / "combined" / target / (view + ".o")
                subprocess.run([*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                                "-ffreestanding", "-I", ROOT / "include", "-include", ROOT / row["source_path"],
                                "-c", ROOT / "link" / f"title_{view}_view.c", "-o", path], check=True)
                if view in ("modes", "mp_modes", "input"):
                    verify_title_data(read_elf(original), read_elf(path), row["size"])
            if row["name"] == "mTitleModeMovies":
                # One tracked allocation: descriptors and startup pointers,
                # then the two small-data pointers in the same object.
                script = BUILD / "combined" / target / "movies.ld"
                script.write_text("SECTIONS { .data : { *(.data) *(.sdata) } }\n")
                merged = script.with_suffix(".o")
                subprocess.run([*LD, "-EL", "-r", "-T", script, "-o", merged, path], check=True)
                path = merged
            section, = [s["name"] for s in read_elf(path)["sections"]
                        if s["size"] and s["name"] in (".data", ".sdata")]
            file = config("overlay_data_objects")["files"][filename]
            if (row["file"] != filename or row["target_file_sha256"] != file["sha256"]
                    or int(row["link_address"], 16) != int(file["load_address"], 16) + int(row["file_offset"], 16)):
                raise ValueError(f"Wrong overlay placement for {row['name']}")
            yield row, path, {section: dict(row, address=row["link_address"])}


def sdk_assembly(name, routine, definitions, normal_offset=None, section_refs=None, labels=None, text_end=None):
    """Translate supported PsyQ patch expressions without inspecting a retail image."""
    code, patches, imports, exports = routine
    origin = [(sec, off) for sym, sec, off in exports.values() if sym == name and off is not None]
    if name == "LIBPAD_PADIF_text" and not any(sec == 0xF002 for _, sec, _ in exports.values()):
        origin = [(0xF002, 0)]
    if len(origin) != 1 or not re.fullmatch(r"[a-zA-Z_]\w*", name):
        return None
    (section, start), = origin
    lines = [f".word {word:#x}" for word, in struct.iter_unpack("<I", code)]
    bindings, seen = {}, set()
    for offset, kind, expr in patches:
        if offset & 3 or offset in seen or not 0 <= offset <= len(code) - 4:
            raise ValueError(f"Invalid SDK relocation in {name}")
        seen.add(offset)
        word, = struct.unpack_from("<I", code, offset)
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        if (kind == 0x4A and expr[0] == ("op", 44) and expr[1][0] == "const"
                and expr[2] == ("secbase", section)):
            delta = expr[1][1] - start
            if (word & 0x3FFFFFF) * 4 != expr[1][1]:
                return None
            if 0 <= delta < len(code):
                target = f"{name}+{delta}"
            elif section_refs and expr in section_refs:
                symbol, addend, field = section_refs[expr]
                if (field != expr[1][1] or symbol not in definitions or addend < 0
                        or (symbol, section, field - addend) not in exports.values()
                        or (addend and not (text_end and field < text_end)
                            and not any(sec == section and off is not None and off > field
                                        for _, sec, off in exports.values()))
                        or any(sec == section and off is not None and field - addend < off <= field
                               for _, sec, off in exports.values())):
                    return None
                target = f"{symbol}+{addend}" if addend else symbol
                bindings[symbol] = hex(definitions[symbol])
            elif (name == "VectorNormal" and start == 160 and expr[1][1] == 256 and "VectorNormalSS" in definitions
                  and ("VectorNormalSS", section, 208) in exports.values()):
                target = "VectorNormalSS+48"
                bindings["VectorNormalSS"] = hex(definitions["VectorNormalSS"])
            else:
                return None
        elif (kind in (0x52, 0x54) and expr == ("secbase", section) and start == 0
              and name == "LIBCD_CDREAD_private" and not word & 0xFFFF):
            target = name
        elif (kind in (0x52, 0x54) and expr[0] == ("op", 44) and expr[1][0] == "const"
              and expr[2] == ("secbase", section) and not (section_refs and expr in section_refs)):
            delta = expr[1][1] - start
            if (delta & 3 or not 0 <= delta < len(code)
                    or word & 0xFFFF != (0 if kind == 0x52 else expr[1][1])):
                return None
            target = f"{name}+{delta}"
        elif (kind == 0x4A and expr == ("secbase", section) and section_refs
              and section_refs.get(expr) == ("CdBiosReadInterrupt", 0, 0)
              and "CdBiosReadInterrupt" in definitions and word == 0x0C000000):
            target = "CdBiosReadInterrupt"
            bindings[target] = hex(definitions[target])
        elif section_refs and expr in section_refs and kind in (0x52, 0x54):
            symbol, addend, original = section_refs[expr]
            if symbol not in definitions or word & 0xFFFF != (0 if kind == 0x52 else original):
                return None
            bindings[symbol] = hex(definitions[symbol])
            target = f"{symbol}+{addend}" if addend else symbol
        elif (name == "VectorNormalSS" and normal_offset is not None and kind in (0x52, 0x54)
              and expr == (("op", 44), ("const", 20), ("secbase", 0xF003))):
            if word & 0xFFFF != (0 if kind == 0x52 else 0x2C4):
                return None
            target = f"rsin_tbl+{normal_offset + 20}"
            bindings["rsin_tbl"] = hex(definitions["rsin_tbl"])
        elif name == "ratan2" and expr[0] == "secbase" and kind in (0x52, 0x54):
            # RATAN's LNK expression replaces the field, not an implicit ELF addend.
            target = "ratan_tbl"
            if ((target, expr[1], 0) not in exports.values() or target not in definitions
                    or expr[1] == section or word & 0xFFFF != (0 if kind == 0x52 else 0x180)):
                return None
            bindings[target] = hex(definitions[target])
        else:
            addend = 0
            if expr[0] in (("op", 44), ("op", 46)) and expr[1][0] == "const":
                addend, expr = expr[1][1] * (1 if expr[0][1] == 44 else -1), expr[2]
            if expr[0] != "sym":
                return None
            symbol = imports.get(expr[1])
            if symbol not in definitions or not re.fullmatch(r"[a-zA-Z_]\w*", symbol):
                return None
            bindings[symbol] = hex(definitions[symbol])
            target = f"{symbol}{addend:+d}" if addend else symbol
            if kind == 0x4A:
                if addend or word & 0x3FFFFFF:
                    return None
            elif word & 0xFFFF != (((addend + 0x8000) >> 16 if kind == 0x52 else addend) & 0xFFFF):
                return None
        if kind == 0x4A and op in (2, 3):
            line = f"{'jal' if op == 3 else 'j'} {target}"
        elif kind == 0x52 and op == 15 and not rs:
            line = f"lui ${rt}, %hi({target})"
        elif kind == 0x54 and op == 9:
            line = f"addiu ${rt}, ${rs}, %lo({target})"
        elif kind == 0x54 and op in (32, 33, 35, 36, 37, 40, 41, 43):
            mnemonic = {32: "lb", 33: "lh", 35: "lw", 36: "lbu", 37: "lhu", 40: "sb", 41: "sh", 43: "sw"}[op]
            line = f"{mnemonic} ${rt}, %lo({target})(${rs})"
        else:
            return None
        lines[offset // 4] = line
    for offset, label in (labels or {}).items():
        if offset & 3 or not 0 <= offset < len(code) or not re.fullmatch(r"L_[0-9A-F]{8}", label):
            raise ValueError(f"Invalid SDK switch target in {name}")
        lines[offset // 4] = f".globl {label}\n{label}:\n" + lines[offset // 4]
    header = [".text", ".set noreorder", ".set noat", ".option pic0",
              f".globl {name}", f".type {name}, @function", f"{name}:"]
    return "\n".join(header + lines + [f".size {name}, .-{name}", ""]), bindings


def normal_table_offset(lib, units):
    """Locate MSC02's entire unrelocated data section in the compiled GTE array."""
    module, = [m for m in psyq_lib.parse_lib((lib / "LIBGTE.LIB").read_bytes()) if m.name == "MSC02"]
    table = module.obj.sections[0xF003]
    owner, = [u for u in units if "rsin_tbl" in u.definitions]
    data, = [s["data"] for s in read_elf(owner.path)["sections"] if s["name"] == ".data"]
    array = data[owner.definitions["rsin_tbl"] - owner.parts[".data"][0]:]
    if (table.name != ".data" or table.patches or len(table.data) != 416
            or array.count(table.data) != 1 or owner.references):
        raise ValueError("Unverified MSC02 normalization table")
    return array.index(table.data)


def spu_data(directory, units, modules, *, regional_row=None):
    """Use the original unrelocated SDK pitch data, not a pointer-shaped halfword pair."""
    init, pitch = modules["S_INI"], modules["S_N2P"]
    section, offset = next((s, a) for n, s, a in init.xdefs.values() if n == "_spu_isCalled")
    first, second = init.sections[section], pitch.sections[0xF003]
    payload = first.data[offset:] + second.data
    owner, = [u for u in units if u.name == "MainData_8011E444"]
    if (first.patches or second.patches or len(first.data) - offset != 16 or len(second.data) != 288
            or digest(payload) != owner.parts[".data"][2]):
        raise ValueError("Unexpected LIBSPU pitch table")
    asm = ".data\n.globl _spu_isCalled\n_spu_isCalled:\n" + "".join(
        f".word {word:#x}\n" for word, in struct.iter_unpack("<I", payload))
    assemble_sdk(asm, owner.path)
    if regional_row is None:
        row, = [r for r in config("main_data_objects")["objects"] if r["name"] == owner.name]
    else:
        row = regional_row
        if row["name"] != owner.name or row["target_sha256"] != digest(payload):
            raise ValueError("Unexpected regional pitch owner")
    units[units.index(owner)] = prepare(row, owner.path, {".data": row}, owner.path, 0)


def switch_entries(owner, section=".rodata"):
    elf = read_elf(owner.path)
    reloc, = [s for s in elf["sections"] if s["name"] == ".rel" + section]
    return {off: elf["symbols"][info >> 8]["name"]
            for off, info in struct.iter_unpack("<II", reloc["data"]) if info & 255 == 2}


def switch_labels(row, table, switches, base, origin=0):
    labels = {}
    for offset, kind, expr in table.patches:
        delta, = struct.unpack_from("<I", table.data, offset)
        label = f"L_{int(row['address'], 16) + delta - origin:08X}"
        expected = (("op", 44), ("const", delta), ("secbase", 0xF002)) if delta else ("secbase", 0xF002)
        if (kind != 0x10 or expr != expected
                or switches.get(base + offset) != label):
            raise ValueError(f"Unexpected {row['module']} jump table destination")
        labels[delta - origin] = label
    return labels


def sdk_switch(row, module, units, definitions, refs, layout, *, regional=False):
    symbol, first, size, extent = layout
    rodata = module.sections[0xF001]
    owner, = [u for u in units if symbol in u.definitions]
    base, length, _ = owner.parts[".rodata"]
    bias = owner.definitions[symbol] - base
    if (not 0 <= bias <= length - size or len(rodata.data) != extent or any(rodata.data[first + size:])
            or sorted(off for off, _, _ in rodata.patches) != list(range(first, first + size, 4))):
        raise ValueError(f"Unexpected switch extent: {symbol}")
    origin, = [off for name, sec, off in module.xdefs.values() if name == row["name"] and sec == 0xF002]
    text_size = len(module.sections[0xF002].data)
    expr = ("secbase", 0xF001)
    if first:
        strings, = [u for u in units if "D_8010B71C" in u.definitions]
        if (strings.parts[".rodata"] != (definitions["D_8010B71C"], first, digest(rodata.data[:first]))
                or definitions["D_8010B730"] != definitions["D_8010B71C"] + 20):
            raise ValueError("Unexpected sprintf digits")
        refs = {**refs, expr: ("D_8010B71C", 0, text_size),
                (("op", 44), ("const", 20), expr): ("D_8010B730", 0, text_size + 20)}
        expr = (("op", 44), ("const", first), expr)
    refs = {**refs, expr: (symbol, 0, text_size + first)}
    # The shared C table retains US label names. Check each PAL destination
    # independently before exporting the label at its original library offset.
    naming = dict(row, address=row["us_address"]) if regional else row
    labels = switch_labels(naming, rodata, switch_entries(owner), bias - first, origin)
    if regional and any(owner.references[label] != int(row["address"], 16) + delta
                        for delta, label in labels.items()):
        raise ValueError(f"Unexpected regional switch target: {symbol}")
    return refs, labels


def source_labels(row, table, owner, base, section=".rodata"):
    """PAL C jump tables retain US spellings but must point to PAL instructions."""
    labels = switch_labels(dict(row, address=row["us_address"]), table, switch_entries(owner, section), base)
    if any(owner.references[label] != int(row["address"], 16) + delta for delta, label in labels.items()):
        raise ValueError(f"Unexpected regional switch target: {row['name']}")
    return labels


def spu_relocations(row, module, switches, *, regional_owner=None):
    """Map section expressions and jump targets using the original LIBSPU records."""
    refs, labels = {}, {}
    name = row["module"]

    def bind(section, offset, symbol, addend, field):
        expr = ("secbase", section)
        if offset:
            expr = (("op", 44), ("const", offset), expr)
        refs[expr] = symbol, addend, field

    if name == "S_N2P":
        for offset in (0, 24):
            bind(0xF003, offset, "_spu_isCalled", 16 + offset, 512 + offset)
    elif name in ("S_SCA", "S_SVA"):
        table = module.sections[0xF001]
        bias = 64 if name == "S_SVA" else 0
        if len(table.data) != 64 or len(table.patches) != (14 if bias else 16):
            raise ValueError(f"Invalid switch extent: {name}")
        for offset in (0, 32):
            bind(0xF001, offset, "jtbl_8010C114", bias + offset, row["size"] + offset)
        labels = (source_labels(row, table, regional_owner, 12 + bias) if regional_owner else
                  switch_labels(row, table, switches, 12 + bias))
    return refs, labels


def plain_export(directory, index, row, code):
    if digest(code) != row["target_sha256"] or row["name"] != row["symbol"]:
        raise ValueError(f"Unverified SDK export: {row['name']}")
    # For a zero-VMA symbol at offset zero only the wrapper's e_type differs.
    path = directory / f"sdk{index}.o"
    write_text_elf(path, code, 0, row["symbol"])
    data = bytearray(path.read_bytes())
    struct.pack_into("<H", data, 16, 1)
    path.write_bytes(data)
    return prepare(row, path, {".text": row}, path, 0)


def translated_export(directory, index, row, asm, tag=None, *, gp=GP):
    text, bindings = asm
    parts = {".text": row}
    if tag is not None:
        parts[".rodata"] = dict(address=hex(int(row["address"], 16) - len(tag)),
                                size=len(tag), target_sha256=digest(tag))
        text += '.section .rodata,"a",@progbits\n.byte ' + ",".join(map(str, tag)) + "\n"
    path = directory / f"sdk{index}.o"
    assemble_sdk(text, path)
    return prepare(dict(row, linker_symbols=bindings), path, parts, path, 0, gp=gp)


def movie_card_refs(module, obj, definitions, *, shift=0):
    """Map LNK section offsets to real BSS, initialized data and callback owners."""
    refs = {}

    def bind(section, offset, symbol, addend, original):
        sec, = [s for s in obj.sections.values() if s.name == section]
        if offset < 0 or offset + 4 > len(sec.data) + sec.bss:
            raise ValueError(f"Invalid {module} {section} reference")
        expr = ("secbase", sec.id)
        if offset:
            expr = (("op", 44), ("const", offset), expr)
        refs[expr] = symbol, addend, original
        if section != ".text":
            address = movie_sdk.BASE + shift + movie_sdk.SECTIONS[module][section] + offset - addend
            if definitions.setdefault(symbol, address) != address:
                raise ValueError(f"Conflicting {module} owner: {symbol}")

    size, original = {"BIOS": (64, 0x6B0), "USERFUNC": (80, 0x140), "LIBMCRD": (144, 0x1E50)}[module]
    bss, = [s for s in obj.sections.values() if s.name == ".bss"]
    if bss.bss != size or bss.data:
        raise ValueError(f"Unexpected {module} BSS")
    if module == "LIBMCRD":
        for offset, symbol, addend in [(32, "mcSyncCommand", 0), (36, "mcSyncResult", 0),
                                       (48, "mcState", 0), (52, "mcState", 4),
                                       (68, "mcState", 20), (116, "mcState", 68)]:
            bind(".bss", offset, symbol, addend, original + offset)
        for offset in (4, 8, 12, 16):
            bind(".data", offset, f"D_{movie_sdk.BASE + 0x5584 + offset:08X}", 0, 0x1E30 + offset)
        for offset in (0, 252, 292, 328, 372, 420, 456, 552, 644):
            bind(".rdata", offset, f"D_{movie_sdk.BASE + 0x80 + offset:08X}", 0, 0x1BA0 + offset)
        for offset, symbol, origin in ((280, "MemCardExistCallback", 280), (1152, "MemCardAcceptCallback", 1152),
                                       (2476, "MemCardReadData", 2292), (2976, "MemCardWriteData", 2792),
                                       (6716, "MemCardUnformat", 6536), (6800, "MemCardUnformat", 6536),
                                       (6972, "MemCardUnformat", 6536)):
            bind(".text", offset, symbol, offset - origin, offset)
    else:
        for offset in range(0, size, 4):
            bind(".bss", offset, "cardEvents" if module == "BIOS" else "cardUserState", offset, original + offset)
        if module == "BIOS":
            for symbol, sid, offset in obj.xdefs.values():
                if obj.sections[sid].name == ".text" and symbol in definitions:
                    bind(".text", offset, symbol, 0, offset)
        else:
            bind(".data", 0, "D_80147700", 0, 0x130)
    return refs


def movie_decoder_refs(modules, units, *, shift=0):
    refs = {"LIBPRESS": {}, "USERFUNC": {}}
    for module, section, size, offsets in (
            ("LIBPRESS", 0xF001, 80, (0, 28, 44, 60)),
            ("LIBPRESS", 0xF003, 336, (0, 132, 272, 276, 280, 284, 288, 292, 320, 324, 328)),
            ("USERFUNC", 0xF001, 32, (0,))):
        obj = modules[module]
        original = obj.sections[section]
        base = movie_sdk.BASE + movie_sdk.SECTIONS[module][original.name]
        key = ".rodata" if section == 0xF001 else ".data"
        owner, = [u for u in units if f"D_{base:08X}" in u.definitions]
        pos = base + shift - owner.parts[key][0]
        source, = [s["data"] for s in read_elf(owner.path)["sections"] if s["name"] == key]
        # The compiled MOVIE table, not the 4.4 archive, owns the differing MDEC tail.
        differences = [i for i, (x, y) in enumerate(zip(original.data, source[pos:pos+size])) if x != y]
        if (original.patches or len(original.data) != size or not 0 <= pos <= len(source) - size
                or differences != ([267, 268, 269, 270, 271] if section == 0xF003 else [])):
            raise ValueError(f"Unexpected MOVIE {module} {key}")
        bias = len(obj.sections[0xF002].data) + (len(obj.sections[0xF001].data) if section == 0xF003 else 0)
        for offset in offsets:
            symbol = f"D_{base + offset:08X}"
            if owner.definitions[symbol] != base + shift + offset:
                raise ValueError(f"Misplaced MOVIE field: {symbol}")
            expr = ("secbase", section)
            if offset:
                expr = (("op", 44), ("const", offset), expr)
            refs[module][expr] = symbol, 0, bias + offset
    if len(modules["LIBPRESS"].sections[0xF002].data) != 1680:
        raise ValueError("Unexpected LIBPRESS text extent")
    for offset in (704, 944, 1088):
        refs["LIBPRESS"][(("op", 44), ("const", offset), ("secbase", 0xF002))] = (
            "DecDCToutCallback", offset - 668, offset)
    return refs


def movie_card_labels(obj, units, *, shift=0):
    owner, = [u for u in units if u.name == "MovieRdata_00008"]
    entries = switch_entries(owner)
    table = obj.sections[0xF001]
    if len(table.data) != 656 or len(table.patches) != 97:
        raise ValueError("Unexpected MOVIE card tables")
    labels = {"MemCardUnformat": {}, "MemCardReadFile": {}, "MemCardWriteFile": {}}
    for offset in (6716, 6972):
        labels["MemCardUnformat"][offset - 6536] = f"L_{movie_sdk.text_address('LIBMCRD', offset) + shift:08X}"
    for offset, kind, expr in table.patches:
        if offset < 456:
            continue  # The C callback emits its own switch.
        target, = struct.unpack_from("<I", table.data, offset)
        name, origin = ("MemCardReadFile", 3292) if offset < 552 else ("MemCardWriteFile", 3892)
        address = movie_sdk.text_address("LIBMCRD", target) + shift
        symbol = entries[offset + 0x80 - 8]
        if (kind != 16 or expr != (("op", 44), ("const", target), ("secbase", 0xF002))
                or not origin <= target < origin + 600 or owner.references[symbol] != address):
            raise ValueError("Invalid MOVIE card switch target")
        labels[name][target - origin] = f"L_{address:08X}"
    return labels


def movie_exports(directory, lib, table, units, *, regional_rows=None, shift=0, first_index=0):
    manifest = config("movie_sdk")
    overlay, = [o for o in config("overlay_code_scope")["overlays"] if o["name"] == "MOVIE"]
    rows = movie_sdk.validate(manifest, overlay)
    if regional_rows is not None:
        pins = {r["symbol"]: r for r in regional_rows}
        if len(pins) != len(regional_rows) or pins.keys() != {r["symbol"] for r in rows}:
            raise ValueError("Unexpected regional MOVIE export set")
        for row in rows:
            pin = pins[row["symbol"]]
            if (pin["size"] != row["size"] or int(pin["address"], 16) !=
                    movie_sdk.BASE + shift + int(row["offset"], 16)):
                raise ValueError(f"Unexpected regional MOVIE extent: {row['symbol']}")
        rows = [dict(r, target_sha256=pins[r["symbol"]]["target_sha256"]) for r in rows]
    for archive, expected in manifest["archives"].items():
        if digest((lib / archive).read_bytes()) != expected:
            raise ValueError(f"Wrong MOVIE SDK archive: {archive}")
    modules = {m.name: m.obj for m in psyq_lib.parse_lib((lib / "LIBMCRD.LIB").read_bytes())}
    for name, archive in (("LIBPRESS", "LIBPRESS.LIB"), ("PATCH", "LIBCARD.LIB")):
        modules[name], = [m.obj for m in psyq_lib.parse_lib((lib / archive).read_bytes()) if m.name == name]
    definitions = {n: a for u in units for n, a in u.definitions.items()}
    definitions.update({r["symbol"]: movie_sdk.BASE + shift + int(r["offset"], 16) for r in rows})
    refs = {m: movie_card_refs(m, modules[m], definitions, shift=shift) for m in ("BIOS", "USERFUNC", "LIBMCRD")}
    labels = movie_card_labels(modules["LIBMCRD"], units, shift=shift)
    for module, bindings in movie_decoder_refs(modules, units, shift=shift).items():
        refs.setdefault(module, {}).update(bindings)
    patch = modules["PATCH"]
    text = patch.sections[0xF002]
    if (len(text.data) != 464 or any(o < 152 for o, _, _ in text.patches)
            or ("_patch_card", 0xF002, 152) not in patch.xdefs.values()
            or patch.sections[0xF006].bss != 16):
        raise ValueError("Unexpected card patch payload")
    definitions["cardPatchReturn"] = movie_sdk.BASE + shift + movie_sdk.SECTIONS["PATCH"][".bss"]
    refs["PATCH"] = {("secbase", 0xF006): ("cardPatchReturn", 0, 464),
                     ("secbase", 0xF002): ("private_prefix", 0, 0)}
    for offset in (112, 132, 152):
        refs["PATCH"][(("op", 44), ("const", offset), ("secbase", 0xF002))] = (
            ("_patch_card", 0, offset) if offset == 152 else ("private_prefix", offset, offset))
    result, pending = [], []
    for row in rows:
        name, offset = row["symbol"], int(row["offset"], 16)
        archive, module, pos, lo, hi, _ = next(r for r in movie_sdk.RANGES if name in r[5].split())
        routine = table.get((archive, module, name))
        if module == "LIBMCRD" and name in ("MemCardExist", "MemCardAccept", "MemCardUnformat"):
            code, patches, imports, exports = routine
            size = hi - lo
            if name == "MemCardUnformat":
                if code[size:] != bytes(8) or any(o >= size for o, _, _ in patches):
                    raise ValueError("Unexpected MOVIE card alignment")
            elif (size != 104 or code[size-8:size] != bytes.fromhex("0800e00300000000")
                  or definitions[name + "Callback"] != movie_sdk.text_address(module, hi) + shift):
                raise ValueError("Unexpected MOVIE card callback boundary")
            routine = code[:size], [p for p in patches if p[0] < size], imports, exports
        if module == "PATCH" and name == "private_prefix":
            if row["size"] != 152 or lo + offset != pos:
                raise ValueError("Unexpected card patch prefix")
            entry = dict(row, name=name, address=hex(movie_sdk.BASE + shift + offset))
            result.append(plain_export(directory, first_index + len(result), entry, text.data[:152]))
            continue
        if not routine or len(routine[0]) != row["size"]:
            pending.append(name)
            continue
        if not any(n == name and off == lo + offset - pos for n, _, off in routine[3].values()):
            raise ValueError(f"Unexpected MOVIE SDK offset: {name}")
        entry = dict(row, name=name, address=hex(movie_sdk.BASE + shift + offset))
        if not routine[1]:
            result.append(plain_export(directory, first_index + len(result), entry, routine[0]))
            continue
        asm = sdk_assembly(name, routine, definitions, section_refs=refs.get(module), labels=labels.get(name),
                           text_end={"LIBPRESS": 1680, "LIBMCRD": 7064}.get(module))
        if not asm:
            pending.append(name)
            continue
        result.append(translated_export(directory, first_index + len(result), entry, asm))
    return result, pending


def common_bindings(archive, exports, layout):
    """Require the original LNK common declaration before binding a runtime owner."""
    result = {}
    for name, (address, size) in layout.items():
        index, = [i for i, entry in exports.items() if entry == (name, 0xF006, None)]
        record = struct.pack("<BHHIB", 48, index, 0xF006, size, len(name)) + name.encode()
        if archive.count(record) != 1:
            raise ValueError(f"Unexpected common declaration: {name}")
        result[name] = address
    return result


def sdk_data_refs(module, owner, symbol, displacement, size):
    """Map offsets only inside a verified, relocation-free SDK data allocation."""
    text, data = module.sections[0xF002], module.sections[0xF003]
    origin = 0
    if symbol == "GEnv":
        exports = {n: off for n, sec, off in module.xdefs.values() if sec == 0xF003}
        origin = exports["GEnv"]
        if exports["_qin"] != origin + size:
            raise ValueError("Unexpected graphics environment extent")
    elif symbol in ("_spu_EVdma", "_spu_voice_centerNote", "_spu_isCalled"):
        origin, = [off for n, sec, off in module.xdefs.values() if n == symbol and sec == 0xF003]
        if len(data.data) != 128 or (origin, size) not in ((8, 52), (60, 52), (112, 16)):
            raise ValueError("Unexpected SPU initialization data")
    elif symbol == "_padFuncNextPort":
        origin = 8
        if len(data.data) != origin + size or ("_padFuncNextPort", 0xF003, origin) not in module.xdefs.values():
            raise ValueError("Unexpected PADMAIN data layout")
        for name, section, offset in module.xdefs.values():
            if section == 0xF003 and owner.definitions[name] != owner.definitions[symbol] + offset - origin:
                raise ValueError(f"Unexpected PADMAIN field: {name}")
    elif symbol == "CD_intstr":
        base, = [off for n, sec, off in module.xdefs.values() if n == symbol and sec == 0xF003]
        origin = base + displacement
        address, length, _ = owner.parts[".data"]
        if base != 172 or len(data.data) != 800 or owner.definitions[symbol] + 628 != address + length:
            raise ValueError("Unexpected CD driver layout")
    elif symbol == "D_80117D70":
        # VSYNC's first eight bytes are a version tag, not a relocation target.
        origin = 8
        if (len(data.data) != 32 or ("Hcount", 0xF003, 16) not in module.xdefs.values()
                or owner.definitions["Hcount"] != owner.definitions[symbol] + displacement + 8):
            raise ValueError("Unexpected VSYNC counter layout")
    elif len(data.data) != size:
        raise ValueError(f"Unexpected SDK section size at {symbol}")
    start = owner.definitions[symbol] - owner.parts[".data"][0] + displacement
    elf = read_elf(owner.path)
    source, = [s["data"] for s in elf["sections"] if s["name"] == ".data"]
    if (data.name != ".data" or start < 0 or origin + size > len(data.data)
            or any(off < origin + size and origin < off + 4 for off, _, _ in data.patches)
            or source[start:start + size] != data.data[origin:origin + size]
            or any(off < start + size and start < off + 4 for sec in elf["sections"]
                   if sec["name"] == ".rel.data" for off, _ in struct.iter_unpack("<II", sec["data"]))):
        raise ValueError(f"Unverified SDK data at {symbol}")
    refs = {}
    for _, kind, expr in text.patches:
        if kind not in (0x52, 0x54):
            continue
        if expr == ("secbase", 0xF003):
            offset = 0
        elif expr[0] == ("op", 44) and expr[1][0] == "const" and expr[2] == ("secbase", 0xF003):
            offset = expr[1][1]
        else:
            continue
        if origin <= offset < origin + size:
            field = len(module.sections[0xF001].data) + len(text.data) + offset
            refs[expr] = (symbol, displacement + offset - origin, field)
    return refs


def bios_refs(module, units, definitions):
    """Bind the CD BIOS prefix, driver fields, timeout state and original diagnostic strings."""
    rodata, text, data, bss = (module.sections[k] for k in (0xF001, 0xF002, 0xF003, 0xF006))
    interrupt, = [u for u in units if u.name == "CdBiosReadInterrupt"]
    if (("CD_sync", 0xF002, 1372) not in module.xdefs.values() or bss.bss != 48
            or interrupt.parts[".text"][1] != 1380):
        raise ValueError("Unexpected CD interrupt prefix or state")
    refs = {("secbase", 0xF002): ("CdBiosReadInterrupt", 0, 0)}

    def bind(section, offset, symbol, field):
        expr = ("secbase", section)
        if offset:
            expr = (("op", 44), ("const", offset), expr)
        refs[expr] = (symbol, 0, field)

    for symbol, section, offset in module.xdefs.values():
        if section == 0xF002 and symbol in ("CD_sync", "CD_flush", "CD_cw"):
            bind(section, offset, symbol, offset)
        if section == 0xF003 and offset <= 172:
            target = "D_8011D1D9" if symbol == "CD_com" else symbol
            if definitions[target] != definitions["CD_cbsync"] - 8 + offset:
                raise ValueError(f"Unexpected CD driver field: {symbol}")
            bind(section, offset, target, len(text.data) + len(rodata.data) + offset)
    driver, = [u for u in units if "CD_intstr" in u.definitions]
    bias = definitions["CD_intstr"] - driver.parts[".data"][0] - 172
    if ((744, 16, (("op", 44), ("const", 740), ("secbase", 0xF003))) not in data.patches
            or switch_entries(driver, ".data").get(bias + 744) != "D_8011D498"
            or definitions["D_8011D498"] != definitions["CD_intstr"] + 568):
        raise ValueError("Unexpected CD initialization pointer")
    refs[(("op", 44), ("const", 744), ("secbase", 0xF003))] = (
        "CD_intstr", 572, len(text.data) + len(rodata.data) + 744)
    if (("CD_set_test_parmnum", 0xF002, 5756) not in module.xdefs.values()
            or len(text.data) != 5756 + 228):
        raise ValueError("Unexpected BIOS callback owner")
    refs[(("op", 44), ("const", 5768), ("secbase", 0xF002))] = ("CD_set_test_parmnum", 12, 5768)
    for offset, name in ((316, "MainRdataStrings_8010BFF0"), (452, "MainRdataStrings_8010C078"),
                         (560, "MainRdataStrings_8010C0E4")):
        owner, = [u for u in units if u.name == name]
        start, size, sha = owner.parts[".rodata"]
        if (digest(rodata.data[offset:offset + size]) != sha
                or any(pos < offset + size and offset < pos + 4 for pos, _, _ in rodata.patches)):
            raise ValueError(f"Unexpected CD diagnostics: {name}")
        for symbol, value in owner.definitions.items():
            index = offset + value - start
            bind(0xF001, index, symbol, len(text.data) + index)
    first = interrupt.references["syncResult"]
    for offset, symbol in ((0, "syncResult"), (8, "readyResult"), (16, "endResult"),
                           (24, "cdWaitStart"), (28, "cdWaitLimit"), (32, "cdWaitCount")):
        if interrupt.references.get(symbol, first + offset) != first + offset:
            raise ValueError(f"Unexpected CD result buffer: {symbol}")
        definitions[symbol] = first + offset
        bind(0xF006, offset, symbol, len(text.data) + len(rodata.data) + len(data.data) + offset)
    return refs


def padif_assembly(row, module, units, definitions, *, regional=False):
    """PADIF has one private text section with five C callback pointers."""
    text, data = module.sections[0xF002], module.sections[0xF003]
    pan, = [u for u in units if "gPanTable" in u.definitions]
    callbacks, = [u for u in units if "padIntFunc" in u.definitions]
    pan_bytes, = [s["data"] for s in read_elf(pan.path)["sections"] if s["name"] == ".data"]
    callback_bytes, = [s["data"] for s in read_elf(callbacks.path)["sections"] if s["name"] == ".data"]
    if (row["symbol"] != ".text" or len(text.data) != row["size"] or len(data.data) != 48
            or ("padIntFunc", 0xF003, 16) not in module.xdefs.values()
            or pan.parts[".data"][0] != definitions["gPanTable"] or len(pan_bytes) != 768
            or definitions["gPanTable"] + 768 != definitions["padIntFunc"]
            or callbacks.parts[".data"][0] != definitions["padIntFunc"]
            or pan_bytes[-16:] != data.data[:16] or callback_bytes[20:32] != data.data[36:]
            or sorted(off for off, _, _ in data.patches) != list(range(16, 36, 4))
            or any(callback_bytes[:20])):
        raise ValueError("Unexpected PADIF allocation")
    labels = (source_labels(row, data, callbacks, -16, ".data") if regional else
              switch_labels(row, data, switch_entries(callbacks, ".data"), -16))
    refs = {}
    for off in range(0, 16, 4):
        expr = ("secbase", 0xF003)
        if off:
            expr = (("op", 44), ("const", off), expr)
        refs[expr] = ("gPanTable", 752 + off, len(text.data) + off)
    routine = text.data, text.patches, module.xrefs, module.xdefs
    return sdk_assembly(row["name"], routine, definitions, section_refs=refs, labels=labels)


def cdread_prefix(module, event, definitions, refs):
    """Retain the original private code but not the omitted CdReadBreak export."""
    text = module.sections[0xF002]
    exports = sorted((off, n) for n, sid, off in module.xdefs.values() if sid == 0xF002)
    fields = {n: off for n, sid, off in event.xdefs.values() if sid == 0xF003}
    if (exports[:3] != [(1376, "CdReadBreak"), (1792, "CdRead"), (2204, "CdReadSync")]
            or fields != {"CD_cbread": 0, "CD_read_dma_mode": 4}
            or definitions["CD_read_dma_mode"] != definitions["CD_cbread"] + 4):
        raise ValueError("Unexpected CDREAD or EVENT layout")
    size = exports[0][0]
    patches = [p for p in text.patches if p[0] < size]
    if len(patches) != 102:
        raise ValueError("Unexpected CDREAD private relocation count")
    name = "LIBCD_CDREAD_private"
    refs[(("op", 44), ("const", 888), ("secbase", 0xF002))] = (name, 888, 888)
    # Expose the real section start to the two public readers. The next
    # original export bounds their interior calls even though it is not linked.
    return text.data[:size], patches, module.xrefs, {**module.xdefs, -1: (name, 0xF002, 0)}


def interrupt_refs(modules, units, row, refs, *, regional=False):
    """Verify the original INTR table against the C relocations and SetIntrMask body."""
    module = modules["INTR"]
    data = module.sections[0xF003]
    owner, = [u for u in units if "D_8011BD98" in u.definitions]
    entries = switch_entries(owner, ".data")
    source, = [s["data"] for s in read_elf(owner.path)["sections"] if s["name"] == ".data"]
    origin, = [o for n, sec, o in module.xdefs.values() if n == row["name"] and sec == 0xF002]
    targets = {4288: (0xF001, 0, "D_8010BA7C"), 4316: (0xF003, 88, "D_8011BDF0"),
               4320: (0xF003, 4288, "P_8011CE58")}
    labels = {}
    expected = bytearray(data.data)
    if (len(expected) != 4352 or origin + row["size"] != len(module.sections[0xF002].data)
            or sorted(o for o, _, _ in data.patches) != [4288, 4296, 4300, 4304, 4312, 4316, 4320]):
        raise ValueError("Unexpected INTR layout")
    for off, kind, expr in data.patches:
        field, = struct.unpack_from("<I", expected, off)
        if off in targets:
            section, delta, name = targets[off]
        else:
            section, delta = 0xF002, field
            name = f"L_{int(row['us_address' if regional else 'address'], 16) + delta - origin:08X}"
            if regional and owner.references[name] != int(row["address"], 16) + delta - origin:
                raise ValueError("Unexpected PAL interrupt target")
            labels[delta - origin] = name
        base = {0xF001: 1728, 0xF002: 0, 0xF003: 1840}[section]
        target = ("secbase", section)
        if delta:
            target = (("op", 44), ("const", delta), target)
        if kind != 16 or expr != target or field != base + delta or entries.get(off) != name:
            raise ValueError("Invalid interrupt callback relocation")
        struct.pack_into("<I", expected, off, 0)
    if source[:len(expected)] != expected:
        raise ValueError("Unexpected compiled interrupt data")
    for off in (88, 90, 92, 136, 148, 4320, 4324, 4328, 4332, 4336):
        name = "D_8011BD98" if off < 240 else f"D_{(0x8011BD98 if regional else owner.parts['.data'][0]) + off:08X}"
        if owner.definitions[name] != owner.parts[".data"][0] + (0 if off < 240 else off):
            raise ValueError("Unexpected INTR field")
        expr = (("op", 44), ("const", off), ("secbase", 0xF003))
        refs[expr] = (name, off if off < 240 else 0, 1840 + off)
    return labels


def gpu_refs(module, units, rows, definitions, refs, *, regional=False):
    """Check the SYS driver table, diagnostic pool and mutually recursive exports."""
    text, data, strings = (module.sections[k] for k in (0xF002, 0xF003, 0xF001))
    if len(text.data) != 12080 or len(data.data) != 416 or len(strings.data) != 544 or strings.patches:
        raise ValueError("Unexpected GPU SYS layout")
    start = definitions["D_8010B7FC"]
    end = start + len(strings.data)
    cursor = start
    for owner in sorted((u for u in units if ".rodata" in u.parts), key=lambda u: u.parts[".rodata"][0]):
        base, size, _ = owner.parts[".rodata"]
        if base >= end or base + size <= start:
            continue
        source, = [s["data"] for s in read_elf(owner.path)["sections"] if s["name"] == ".rodata"]
        if (max(base, start) != cursor or base + size > end or owner.references
                or source[cursor-base:] != strings.data[cursor-start:base+size-start]):
            raise ValueError("Unexpected GPU diagnostics")
        for name, address in owner.definitions.items():
            if start < address < end:
                pos = address - start
                refs[(("op", 44), ("const", pos), ("secbase", 0xF001))] = (name, 0, len(text.data) + pos)
        cursor = base + size
    if cursor != end:
        raise ValueError("Incomplete GPU diagnostics")

    owner, = [u for u in units if "jtbl_80117BC4" in u.definitions]
    entries = switch_entries(owner, ".data")
    source, = [s["data"] for s in read_elf(owner.path)["sections"] if s["name"] == ".data"]
    bias = definitions["GEnv"] - owner.parts[".data"][0] - 80
    exports = {n: off for n, sec, off in module.xdefs.values() if sec == 0xF002}
    driver = {r["name"]: r for r in rows if r["library"] == "LIBGPU.LIB" and r["module"] == "SYS"}
    origin = exports["SetDrawEnv"]
    # The leading eight-byte version tag is not a relocation target.
    if (source[bias+8:bias+80] != bytes(72) or source[bias+80:bias+416] != data.data[80:]
            or sorted(o for o, _, _ in data.patches) != list(range(8, 80, 4))
            or definitions["_qin"] != definitions["GEnv"] + 296 or definitions["_qout"] != definitions["_qin"] + 4):
        raise ValueError("Unexpected GPU data")
    labels = {}
    for off, kind, expr in data.patches:
        field, = struct.unpack_from("<I", data.data, off)
        if off == 8:
            target, name, value = ("secbase", 0xF001), "D_8010B7FC", len(text.data)
        elif off == 72:
            target, name, value = (("op", 44), ("const", 8), ("secbase", 0xF003)), "P_80117BC0", 12632
        elif off == 76:
            index, = [i for i, symbol in module.xrefs.items() if symbol == "printf"]
            address = definitions["printf"]
            if regional:
                original, = [r["us_address"] for r in rows if r["name"] == "printf"]
                address = int(original, 16)
            target, name, value = ("sym", index), f"L_{address:08X}", 0
            if regional and owner.references[name] != definitions["printf"]:
                raise ValueError("Unexpected PAL GPU printf target")
        else:
            target = (("op", 44), ("const", field), ("secbase", 0xF002))
            entry = driver["SetDrawEnv"]
            name = f"L_{int(entry['us_address' if regional else 'address'], 16) + field - origin:08X}"
            if regional and owner.references[name] != int(entry["address"], 16) + field - origin:
                raise ValueError("Unexpected PAL GPU dispatch target")
            labels[field - origin] = name
            value = field
        if kind != 16 or expr != target or field != value or entries.get(bias + off) != name:
            raise ValueError("Invalid GPU dispatch relocation")
    for off, name in [(8, "D_80117BC0"), (72, "D_80117C00"), (76, "GPU_printf"),
                      (376, "_qin"), *[(i, "_qout") for i in range(380, 404, 4)]]:
        delta = off - (definitions[name] - definitions["GEnv"] + 80)
        if delta != (off - 380 if name == "_qout" else 0):
            raise ValueError("Invalid GPU field")
        refs[(("op", 44), ("const", off), ("secbase", 0xF003))] = (name, delta, 12624 + off)
    for name, offsets in (("DrawSync", (996,)), ("SetDrawEnv", (5056, 5712, 5864, 6016, 9156, 9764)),
                          ("_GPU_ResetCallback", (12040,))):
        for off in offsets:
            delta = off - exports[name]
            if not 0 <= delta < driver[name]["size"]:
                raise ValueError("GPU helper outside export")
            refs[(("op", 44), ("const", off), ("secbase", 0xF002))] = (name, delta, off)
    return labels


def diagnostic_refs(module, sections, units, ranges):
    diagnostic = sections[0xF001]
    if diagnostic.patches or len(diagnostic.data) != sum(size for _, size in ranges):
        raise ValueError(f"Unexpected {module} diagnostic layout")
    refs = {}
    offset = 0
    for symbol, size in ranges:
        owner, = [u for u in units if symbol in u.definitions]
        if not offset:
            base = owner.definitions[symbol]
        expected = digest(diagnostic.data[offset:offset + size])
        if size < owner.parts[".rodata"][1] and offset + size == len(diagnostic.data):
            tail, = [s["data"] for s in read_elf(owner.path)["sections"] if s["name"] == ".rodata"]
            if owner.parts[".rodata"][0] != base + offset or digest(tail[:size]) != expected:
                raise ValueError(f"Unexpected {module} diagnostic tail")
            continue
        if owner.parts[".rodata"] != (base + offset, size, expected):
            raise ValueError(f"Unexpected {module} diagnostic contents")
        for label, address in owner.definitions.items():
            pos = address - base
            expr = ("secbase", 0xF001)
            if pos:
                expr = (("op", 44), ("const", pos), expr)
            refs[expr] = (label, 0, len(sections[0xF002].data) + pos)
        offset += size
    return refs


def graphics_commons(graphics, gs, world, draw, packet):
    if draw + 0x98 != packet:
        raise ValueError("Unexpected LIBGS display layout")
    definitions = {}
    for module, layout in {
            "GS_107": {"_LC": (world + 32, 32), "GsLIGHTWSMATRIX": (world + 64, 32)},
            "GS_123": {"GsWSMATRIX": (world, 32), "GsWSMATRIX_ORG": (world - 96, 32),
                       "GsIDMATRIX": (world - 64, 32), "GsIDMATRIX2": (world - 32, 32)},
            "GS_001": {"GsORGOFSX": (draw - 36, 2), "GsORGOFSY": (draw - 32, 2),
                       "CLIP2": (draw - 28, 8), "PSDCNT": (draw - 20, 4),
                       "PSDGPU": (draw - 16, 2), "PSDIDX": (draw - 12, 2),
                       "PSDBASEX": (draw - 8, 4), "PSDBASEY": (draw - 4, 4),
                       "GsDRAWENV": (draw, 92), "PSDOFSX": (draw + 92, 4),
                       "PSDOFSY": (draw + 96, 4), "POSITION": (draw + 100, 4),
                       "GsDISPENV": (draw + 104, 20)},
            "MATRIX": {"DSTACK": (packet + 16, 128)},
            "GS_104": {"HWD0": (packet + 0x300, 4), "VWD0": (packet + 0x304, 4),
                       "GsLIGHT_MODE": (packet + 0x308, 4), "GsCLIP3far": (packet + 0x30C, 4),
                       "GsCLIP3near": (packet + 0x310, 4)}}.items():
        definitions.update(common_bindings(graphics, gs[module].xdefs, layout))
    return definitions


def sdk_objects(directory, units, images, image_base):
    """Translate complete PsyQ symbol spans, never match_sdk's linked ELFs."""
    lib = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "local/inputs/psyq44/LIB"))
    table = library_routines(lib)
    if not table:
        raise ValueError("Set SF_PSYQ_LIB to the supplied PsyQ 4.4 LIB directory")
    if directory.name == "MOVIE":
        return movie_exports(directory, lib, table, units)
    result, pending = [], []
    rows = load_manifest()["functions"]
    tags = {}
    for _, row, obj, prefix, routine in sdk_tags.tagged_modules(rows):
        key = row["library"], row["module"], row["symbol"]
        if row["name"] != row["symbol"] or routine != table[key]:
            raise ValueError(f"Inconsistent SDK export: {row['module']}")
        table[key] = routine
        tags[row["name"]] = prefix, obj
    for row in rows:
        key = row["library"], row["module"], row["symbol"]
        routine = table.get(key)
        if not routine or routine[1] or row["name"] in tags or len(routine[0]) != row["size"]:
            pending.append(row)
            continue
        result.append(plain_export(directory, len(result), row, routine[0]))
    spu = (lib / "LIBSPU.LIB").read_bytes()
    modules = {m.name: m.obj for m in psyq_lib.parse_lib(spu)}
    spu_data(directory, units, modules)
    switch_owner, = [u for u in units if u.name == "MainRdata_8010C108"]
    switches = switch_entries(switch_owner)
    definitions = {n: a for u in units + result for n, a in u.definitions.items()}
    # The SPU module's common declaration is a 20-byte NOBITS object.
    # SpuSetKey references the base; _SpuSetAnyVoice uses the base - 392.
    definitions.update(common_bindings(spu, modules["SPU"].xdefs, {"_spu_RQ": (0x8014210C, 20)}))
    for symbol in ("GsOUT_PACKET_P", "GsLIGHTWSMATRIX"):
        address, = {u.references[symbol] for u in units if symbol in u.references}
        definitions[symbol] = address
    # LIBGS places the 32-byte light color matrix between the world and light matrices.
    world, = {u.references["D_8013CC50"] for u in units if "D_8013CC50" in u.references}
    if world + 64 != definitions["GsLIGHTWSMATRIX"]:
        raise ValueError("Unexpected graphics matrix layout")
    graphics = (lib / "LIBGS.LIB").read_bytes()
    gs = {m.name: m.obj for m in psyq_lib.parse_lib(graphics)}
    draw, = {u.references["GsDRAWENV"] for u in units if "GsDRAWENV" in u.references}
    packet = definitions["GsOUT_PACKET_P"]
    definitions.update(graphics_commons(graphics, gs, world, draw, packet))
    # The prototype's CD globals keep their offsets from both adjacent
    # sound pools. Unused words remain gaps, not inferred definitions.
    channels, = {u.references["gChannelStatus"] for u in units if "gChannelStatus" in u.references}
    auto_free, = {u.references["gAutoFreeState"] for u in units if "gAutoFreeState" in u.references}
    first = channels + 0x6D0
    if first != auto_free - 0xC8:
        raise ValueError("Unexpected streaming pool layout")
    cd = (lib / "LIBCD.LIB").read_bytes()
    order = ("StFunc1", "StFunc2", "StEmu_Addr", "StCdIntrFlag", "CChannel", "StCHANNEL",
             "Stframe_no", "StRgb24", "StEndFrame", "StSTART_FLAG", "StEmu_Idx", "Stsector_offset",
             "StFinalSector", "StRingBase", "StRingAddr", "StRingIdx1", "StRingIdx2", "StRingIdx3",
             "StRingSize", "StStartFrame")
    for module, symbol, indices in [("C_005", "StSetStream", range(2)), ("CDROM", "StSetRing", range(2, 20))]:
        layout = {order[i]: (first + 4 * i, 2 if order[i] == "Stsector_offset" else 4)
                  for i in indices}
        definitions.update(common_bindings(cd, table["LIBCD.LIB", module, symbol][3], layout))
    wait = table["LIBPAD.LIB", "WAITRC2", "setRC2wait"][3]
    definitions.update(common_bindings((lib / "LIBPAD.LIB").read_bytes(), wait, {
        "_waitTime": (definitions["_spu_RQ"] - 24, 4), "_startTime": (definitions["_spu_RQ"] - 20, 4)}))
    normal_offset = normal_table_offset(lib, units)
    section_refs = {}
    archives = {"LIBGS.LIB": gs, "LIBSPU.LIB": modules}
    for library in ("LIBCD.LIB", "LIBAPI.LIB", "LIBGTE.LIB", "LIBGPU.LIB", "LIBETC.LIB",
                    "LIBC.LIB", "LIBPAD.LIB", "LIBMCRD.LIB"):
        raw = cd if library == "LIBCD.LIB" else (lib / library).read_bytes()
        archives[library] = {m.name: m.obj for m in psyq_lib.parse_lib(raw)}
    archives["LIBGTE.LIB"]["MSC00"] = tags["InitGeom"][1]
    for library, module, ranges in (
            ("LIBGS.LIB", "GS_108", [("D_8010BA1C", 32)]),
            ("LIBETC.LIB", "VSYNC", [("D_8010BA6C", 16)]),
            ("LIBETC.LIB", "INTR", [("D_8010BA7C", 52), ("D_8010BAB0", 56), ("D_8010BAE8", 4)]),
            ("LIBETC.LIB", "INTR_DMA", [("D_8010BE84", 44), ("D_8010BEB0", 4)]),
            ("LIBCD.LIB", "CDREAD", [("D_8010BB3C", 68), ("D_8010BB80", 12)]),
            ("LIBCD.LIB", "EVENT", [("D_8010BB0C", 24), ("D_8010BB24", 8)]),
            ("LIBCD.LIB", "ISO9660", [("D_8010BB8C", 492), ("D_8010BD78", 4)]),
            ("LIBCD.LIB", "C_011", [("D_8010BE34", 24), ("D_8010BE4C", 8)]),
            ("LIBGS.LIB", "2D_COM1", [("D_8010BE54", 44), ("D_8010BE80", 4)]),
            ("LIBSPU.LIB", "SPU", [("D_8010C194", 72), ("D_8010C1DC", 8)])):
        sections = archives[library][module].sections
        section_refs[library, module] = diagnostic_refs(module, sections, units, ranges)
    for library, module, symbol, displacement, size in (
            ("LIBGTE.LIB", "MTX_006", "D_801178A8", 0, 784),
            ("LIBGTE.LIB", "MSC00", "gPanTable", 736, 16),
            ("LIBETC.LIB", "INTR_VB", "gRevRamUse", 40, 48),
            ("LIBETC.LIB", "INTR_DMA", "gRevRamUse", 88, 48),
            ("LIBGPU.LIB", "SYS", "GEnv", 0, 296),
            ("LIBGPU.LIB", "BREAK", "D_8011CFBC", 0, 32),
            # The two register ranges straddle six relocated driver pointers.
            ("LIBCD.LIB", "BIOS", "CD_intstr", 32, 540),
            ("LIBCD.LIB", "BIOS", "CD_intstr", 596, 32),
            ("LIBCD.LIB", "SYS", "D_8011CEB8", 0, 128),
            ("LIBCD.LIB", "EVENT", "CD_cbread", 0, 16),
            ("LIBCD.LIB", "CDREAD", "D_8011CF48", 0, 64),
            ("LIBCD.LIB", "ISO9660", "D_8011CF88", 0, 16),
            ("LIBCD.LIB", "C_011", "D_8011CFEC", 0, 80),
            ("LIBCD.LIB", "C_003", "debug_cause", 24, 16),
            ("LIBC.LIB", "SPRINTF", "D_80117898", 0, 16),
            ("LIBPAD.LIB", "PADMAIN", "_padFuncNextPort", 0, 120),
            ("LIBPAD.LIB", "PADPORTD", "D_8011CE98", 0, 16),
            ("LIBSPU.LIB", "SPU", "_spu_RXX", 0, 96),
            ("LIBSPU.LIB", "S_M", "D_8011EC54", 0, 16),
            ("LIBSPU.LIB", "S_INI", "_spu_EVdma", 0, 52),
            ("LIBSPU.LIB", "S_INI", "_spu_voice_centerNote", 0, 52),
            ("LIBSPU.LIB", "S_INI", "_spu_isCalled", 0, 16),
            ("LIBAPI.LIB", "COUNTER", "_ramsize", 4, 32),
            ("LIBETC.LIB", "VSYNC", "D_80117D70", 16, 24),
            ("LIBETC.LIB", "VMODE", "D_8011CEB8", 128, 16)):
        original = archives[library][module]
        owner, = [u for u in units if symbol in u.definitions]
        section_refs.setdefault((library, module), {}).update(
            sdk_data_refs(original, owner, symbol, displacement, size))

    section_refs["LIBCD.LIB", "BIOS"].update(bios_refs(archives["LIBCD.LIB"]["BIOS"], units, definitions))
    cdread = cdread_prefix(archives["LIBCD.LIB"]["CDREAD"], archives["LIBCD.LIB"]["EVENT"],
                           definitions, section_refs["LIBCD.LIB", "CDREAD"])
    iso = archives["LIBCD.LIB"]["ISO9660"]
    iso_start = definitions["GsCLIP3near"] + 4
    groups, = {u.references["gAMEGroups"] for u in units if "gAMEGroups" in u.references}
    if groups != iso_start + 9216 or definitions["D_8010BD38"] != definitions["D_8010BB8C"] + 428:
        raise ValueError("Inconsistent ISO cache or parent directory string")
    section_refs["LIBCD.LIB", "ISO9660"][(("op", 44), ("const", 430), ("secbase", 0xF001))] = (
        "D_8010BD38", 2, len(iso.sections[0xF002].data) + 430)
    intr, = [r for r in rows if r["name"] == "SetIntrMask"]
    intr_labels = interrupt_refs(archives["LIBETC.LIB"], units, intr, section_refs["LIBETC.LIB", "INTR"])
    gpu = archives["LIBGPU.LIB"]["SYS"]
    gpu_labels = gpu_refs(gpu, units, rows, definitions, section_refs["LIBGPU.LIB", "SYS"])
    scratch = definitions["GsLIGHTWSMATRIX"] + 32
    if scratch + 336 + 6144 + 32 != definitions["GsORGOFSX"]:
        raise ValueError("Unexpected GPU queue layout")
    definitions.update(common_bindings((lib / "LIBGPU.LIB").read_bytes(), gpu.xdefs,
                                       {"_que": (scratch + 336, 6144)}))
    if definitions["StStartFrame"] + 36 != definitions["syncResult"] - 16:
        raise ValueError("Inconsistent controller interrupt layout")
    definitions.update(common_bindings(cd, archives["LIBCD.LIB"]["BIOS"].xdefs,
                                       {"StMode": (auto_free - 24, 4)}))
    if (definitions["StMode"] != definitions["syncResult"] + 48
            or definitions["DSTACK"] + 128 + 624 != definitions["HWD0"]
            or definitions["debug_cause"] != definitions["D_8011CFEC"] + 72):
        raise ValueError("Unexpected streaming or controller layout")
    for library, module, symbol, address, size, offsets in (
            ("LIBCD.LIB", "C_011", "streamInterruptState", first - 16, 16, (0,)),
            ("LIBCD.LIB", "C_004", "streamReadyState", definitions["StMode"] + 4, 16, (0, 4)),
            ("LIBCD.LIB", "ISO9660", "isoDirectoryCache", iso_start, 9216,
             (0, 1, 2, 4, 8, 1500, 1536, 1540, 1544, 1548, 7168, 9216)),
            ("LIBGPU.LIB", "SYS", "gpuScratch", scratch, 336, (0, 40, 72)),
            ("LIBGS.LIB", "GS_001", "gsClearState", definitions["GsORGOFSX"] - 32, 32, (0,)),
            ("LIBPAD.LIB", "PADMAIN", "padInterrupts", definitions["StStartFrame"] + 4, 32, (0, 4, 16, 20)),
            ("LIBPAD.LIB", "PADCMD", "padCommandState", definitions["syncResult"] - 16, 16, (0,)),
            ("LIBPAD.LIB", "PADPORTD", "padPortState", definitions["DSTACK"] + 128, 624, (0, 72, 144)),
            ("LIBGTE.LIB", "PATCHGTE", "gtePatchState", definitions["_spu_RQ"] + 20, 16, (0,)),
            ("LIBAPI.LIB", "FIRST", "firstFileState", definitions["_waitTime"] - 12 - 48, 48, (0, 8))):
        sections = archives[library][module].sections
        if sections[0xF006].bss != size or sections[0xF006].data:
            raise ValueError(f"Unexpected {module} BSS")
        definitions[symbol] = address
        original = sum(len(sections[k].data) for k in (0xF001, 0xF002, 0xF003))
        for offset in offsets:
            expr = ("secbase", 0xF006)
            if offset:
                expr = (("op", 44), ("const", offset), expr)
            section_refs.setdefault((library, module), {})[expr] = (symbol, offset, original + offset)
    section_refs["LIBGS.LIB", "GS_001"][(("op", 44), ("const", 504), ("secbase", 0xF002))] = (
        "GsInitGraph2", 104, 504)
    ds_ready = peripheral_refs(lib, archives, definitions, section_refs, table)
    return translate_main_sdk(directory, units, images, image_base, lib, table, result, pending, tags,
                              definitions, archives, normal_offset, section_refs, cdread, intr_labels,
                              gpu_labels, switches, ds_ready)


def peripheral_refs(lib, archives, definitions, section_refs, table, *, regional=False):
    modules = archives["LIBSPU.LIB"]
    # DSCB supplies the actual three-word MAIN common, not MOVIE's card manager.
    card = archives["LIBMCRD.LIB"]["LIBMCRD"].sections
    if card[0xF006].bss != 144 or card[0xF006].data:
        raise ValueError("Unexpected memory-card state")
    card_base = sum(len(card[k].data) for k in (0xF001, 0xF002, 0xF003))
    ds_path, = [p for p in lib.iterdir() if p.name.upper() == "LIBDS.LIB"]
    ds_library = ds_path.read_bytes()
    dscb, = [m.obj for m in psyq_lib.parse_lib(ds_library) if m.name == "DSCB"]
    ds_text = dscb.sections[0xF002]
    if sorted(off for _, sec, off in dscb.xdefs.values() if sec == 0xF002) != [0, 20, 40, 60]:
        raise ValueError("Unexpected DSCB exports")
    ds_ready = (ds_text.data[20:40], [(o - 20, k, e) for o, k, e in ds_text.patches if 20 <= o < 40],
                dscb.xrefs, dscb.xdefs)
    definitions.update(common_bindings(ds_library, dscb.xdefs,
                                       {"GlobalCallback": (definitions["_waitTime"] - 12, 12)}))
    section_refs["LIBMCRD.LIB", "LIBMCRD"] = {
        (("op", 44), ("const", 116), ("secbase", 0xF006)): ("GlobalCallback", 4, card_base + 116)}
    for name, offset in (("_spu_AllocBlockNum", 0), ("_spu_AllocLastNum", 4), ("_spu_memList", 8)):
        address = definitions["D_8011EC54"] + offset
        label = 0x8011EC54 + offset if regional else address
        if ((name, 0xF003, offset) not in modules["S_M"].xdefs.values()
                or definitions[f"D_{label:08X}"] != address):
            raise ValueError(f"Unexpected SPU allocator field: {name}")
        definitions[name] = address
    for symbol, section, offset in modules["S_INI"].xdefs.values():
        if section == 0xF003 and definitions[symbol] != definitions["_spu_EVdma"] + offset - 8:
            raise ValueError(f"Unexpected SPU initialization field: {symbol}")
    section_refs["LIBSPU.LIB", "S_INI"][(("op", 44), ("const", 232), ("secbase", 0xF002))] = (
        "SpuStart", 0, 232)
    spu_refs = section_refs["LIBSPU.LIB", "SPU"]
    for symbol, section, offset in modules["SPU"].xdefs.values():
        if section == 0xF003 and definitions[symbol] != definitions["_spu_RXX"] + offset:
            raise ValueError(f"Unexpected SPU driver field: {symbol}")
    for offset, symbol, addend in ((640, "_spu_init", 640), (1444, "_spu_t", 0),
                                   (2696, "_spu_FsetPCR", 88), (2736, "_spu_FsetPCR", 128),
                                   (2776, "_spu_Fw1ts", 0)):
        spu_refs[(("op", 44), ("const", offset), ("secbase", 0xF002))] = (symbol, addend, offset)
    for symbol, section, offset in archives["LIBPAD.LIB"]["PADMAIN"].xdefs.values():
        if section == 0xF002 and symbol in ("_padWaitRXready", "_padClrIntSio0", "_padInitSioMode"):
            expr = (("op", 44), ("const", offset), ("secbase", section))
            section_refs["LIBPAD.LIB", "PADMAIN"][expr] = (symbol, 0, offset)
    section_refs["LIBPAD.LIB", "PADMAIN"][(("op", 44), ("const", 1940), ("secbase", 0xF002))] = (
        "_padInitSioMode", 820, 1940)
    for module, name, start, size in (("PADSEQD", "_dirFailAuto", 936, 280),
                                      ("PADCMD", "_padCmdParaMode", 2900, 172)):
        body, _, _, exports = table["LIBPAD.LIB", module, name]
        if ((name, 0xF002, start) not in exports.values() or len(body) != size
                or len(archives["LIBPAD.LIB"][module].sections[0xF002].data) != start + size):
            raise ValueError(f"Unexpected final controller export: {name}")
    section_refs["LIBPAD.LIB", "PADSEQD"] = {
        (("op", 44), ("const", 1160), ("secbase", 0xF002)): ("_dirFailAuto", 224, 1160)}
    pad_refs = section_refs["LIBPAD.LIB", "PADCMD"]
    for name, origin, offsets in (("_padGetActSize", 784, (784,)), ("_padLoadActInfo", 840, (840,)),
                                  ("_padCmdParaMode", 2900, (2932, 2952, 2984, 3016, 3048))):
        for off in offsets:
            pad_refs[(("op", 44), ("const", off), ("secbase", 0xF002))] = (name, off - origin, off)

    return ds_ready


def translate_main_sdk(directory, units, images, image_base, lib, table, result, pending, tags,
                       definitions, archives, normal_offset, section_refs, cdread, intr_labels,
                       gpu_labels, switches, ds_ready):
    modules = archives["LIBSPU.LIB"]
    switches_by_name = {"Gssub_make_matrix": ("jtbl_8010B68C", 0, 140, 144),
                        "sprintf": ("jtbl_8010B744", 40, 180, 224),
                        "PadInfoAct": ("jtbl_8010BAEC", 0, 20, 32)}

    def translate(row, available):
        if row["name"] == "LIBPAD_PADIF_text":
            return padif_assembly(row, archives["LIBPAD.LIB"]["PADIF"], units, available)
        if row["name"] == "LIBCD_CDREAD_private":
            return sdk_assembly(row["name"], cdread, available, section_refs=section_refs["LIBCD.LIB", "CDREAD"])
        routine = table.get((row["library"], row["module"], row["symbol"]))
        asm = None
        if routine and len(routine[0]) == row["size"] and row["name"] == row["symbol"]:
            refs, labels = section_refs.get((row["library"], row["module"]), {}), {}
            if row["module"] == "CDREAD":
                if routine[3] != archives["LIBCD.LIB"]["CDREAD"].xdefs:
                    raise ValueError("Inconsistent original CDREAD exports")
                routine = (*routine[:3], cdread[3])
            if row["name"] == "SetIntrMask":
                labels = intr_labels
            if row["name"] == "SetDrawEnv":
                labels = gpu_labels
            if row["name"] in ("GsSetFlatLight", "Gssub_make_matrix", "StSetStream", "StSetRing",
                               "setRC2wait", "chkRC2wait", "_spu_init", "SetDrawEnv",
                               "GsInitGraph", "GsInitGraph2", "GsInit3D"):
                code, patches, imports, exports = routine
                common = {i: n for i, (n, sec, off) in exports.items()
                          if sec == 0xF006 and off is None and n in definitions}
                if imports.keys() & common.keys():
                    raise ValueError("Conflicting SDK common and external symbols")
                if row["name"] == "GsSetFlatLight" and set(common.values()) != {"GsLIGHTWSMATRIX", "_LC"}:
                    raise ValueError("Unexpected GS_107 common symbols")
                routine = code, patches, imports | common, exports
            if row["name"] in switches_by_name:
                module = archives[row["library"]][row["module"]]
                refs, labels = sdk_switch(row, module, units, definitions, refs, switches_by_name[row["name"]])
            if row["library"] == "LIBSPU.LIB" and row["name"] in (
                    "_spu_note2pitch", "SpuSetCommonAttr", "SpuSetVoiceAttr"):
                refs, labels = spu_relocations(row, modules[row["module"]], switches)
            end = None
            if (row["library"], row["module"]) in (("LIBGPU.LIB", "SYS"), ("LIBPAD.LIB", "PADCMD")):
                end = len(archives[row["library"]][row["module"]].sections[0xF002].data)
            asm = sdk_assembly(row["name"], routine, available,
                               normal_offset if row["module"] == "MSC02" else None, refs, labels, end)
        return asm

    # Neither member of this cycle is admitted without the actual other object.
    pair = [r for r in pending if r["name"] in ("SetDrawEnv", "_GPU_ResetCallback")]
    if len(pair) != 2:
        raise ValueError("Missing GPU driver exports")
    pair_addresses = {r["name"]: int(r["address"], 16) for r in pair}

    # A later export can supply dependencies of earlier callers. Stop when
    # a complete pass adds no definitions, leaving unsupported cycles out.
    while pending:
        retry = []
        for row in pending:
            asm = translate(row, definitions | pair_addresses if row in pair else definitions)
            if not asm:
                retry.append(row)
                continue
            tag = tags[row["name"]][0] if row["name"] in tags else None
            result.append(translated_export(directory, len(result), row, asm, tag))
            definitions.update(result[-1].definitions)
            if row["name"] == "MemCardCallback":
                # Require the two original objects to emit identical instructions
                # and identical symbolic references before sharing one code owner.
                code, patches, imports, exports = ds_ready
                index, = [i for i, (n, _, _) in exports.items() if n == "GlobalCallback"]
                if ("DsReadyCallback", 0xF002, 20) not in exports.values() or index in imports:
                    raise ValueError("Unexpected DSCB callback binding")
                ds = sdk_assembly("DsReadyCallback", (code, patches, imports | {index: "GlobalCallback"}, exports),
                                  definitions)
                if not ds or (ds[0].replace("DsReadyCallback", "MemCardCallback"), ds[1]) != asm:
                    raise ValueError("Inconsistent MAIN ready callback")
                definitions["DsReadyCallback"] = definitions["MemCardCallback"]
        if len(retry) == len(pending):
            break
        pending = retry
    if any(row in pending for row in pair):
        raise ValueError("Incomplete GPU driver cycle")
    import startup
    startup.translate(lib, table, pending, result, definitions, units, images, image_base, directory)
    return result, []


def trim_fill(data, index, size):
    # Only shorten the ELF section header in the working copy. Do not rewrite
    # instructions, relocations or symbol offsets to force a placement.
    offset, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    struct.pack_into("<I", data, offset + index * stride + 20, size)


def rename_symbols(path, changes, *, defined=False):
    """Rename symbols in a scratch ET_REL, keeping all relocation indices intact."""
    elf = read_elf(path)
    data = bytearray(path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    index, = [i for i, sec in enumerate(elf["sections"]) if sec["type"] == 2]
    table = elf["sections"][index]
    start, = struct.unpack_from("<I", data, shoff + index * stride + 16)
    names = bytearray(elf["sections"][table["link"]]["data"])
    found = set()
    for i, sym in enumerate(elf["symbols"]):
        old = sym["name"]
        if bool(sym["section"]) == defined and old in changes:
            struct.pack_into("<I", data, start + i * table["entry_size"], len(names))
            names.extend(changes[old].encode("ascii") + b"\0")
            found.add(old)
    if found != changes.keys():
        raise ValueError(f"Missing symbols: {changes.keys() - found}")
    struct.pack_into("<II", data, shoff + table["link"] * stride + 16, len(data), len(names))
    path.write_bytes(data + names)


def disambiguate(units, conflicts):
    """Use actual unique definitions at the caller's independently recorded destination."""
    by_address = defaultdict(list)
    for u in units:
        for name, address in u.definitions.items():
            if name not in LOAD_EXPRESSIONS:
                by_address[address].append(name)
    renamed = {}
    for u in units:
        changes = {}
        for name in sorted((conflicts.keys() & u.references.keys()) - LOAD_EXPRESSIONS.keys()):
            address = u.references[name]
            candidates = by_address[address]
            if len(candidates) == 1 and candidates[0] != name:
                new = candidates[0]
                if new in u.references and u.references[new] != address:
                    continue
                changes[name] = new
        if changes:
            rename_symbols(u.path, changes)
            renamed[u.name] = changes
            for old, new in changes.items():
                u.references[new] = u.references.pop(old)
    return renamed


def share_constants(units):
    """Resolve local section references to identical named constants in larger data objects."""
    by_name = {u.name: u for u in units}
    shared = {}
    for pair in layout_overlaps(units):
        left, right = (by_name[p[2]] for p in pair)
        if ".text" in left.parts:
            left, right = right, left
        init_vector = left.name == "InitRdata_00000" and right.name == "CollisionDetectorInitParams"
        if (right.name in shared or ".text" in left.parts or ".text" not in right.parts
                or (left.references and not init_vector)
                or any(p[3] != ".rodata" for p in pair)):
            continue
        base, length, _ = left.parts[".rodata"]
        address, size, fingerprint = right.parts[".rodata"]
        xa = right.name == "iSndRegisterXA" and left.name == "MainRdataStrings_8010AA24"
        if not base <= address < address + size <= base + length or (size == length and not xa):
            continue
        symbols = [n for n, a in left.definitions.items() if a == address]
        addend = 0
        # The local origin vector is gEGSMathIdentityMatrix[16..23]
        # in the independently compiled 40-halfword array.
        if (not symbols and right.name == "EGSMath_VectorModulus" and size == 16
                and left.definitions.get("gEGSMathIdentityMatrix") == address - 32):
            symbols = ["gEGSMathIdentityMatrix"]
            addend = 32
        if len(symbols) != 1:
            continue
        name, = symbols
        if init_vector and (name != "D_80158BEC" or size != 16 or fingerprint != digest(bytes(16))):
            raise ValueError("Unexpected INIT shared vector")
        owner, = [s for s in read_elf(left.path)["sections"] if s["name"] == ".rodata"]
        if digest(owner["data"][address - base:address - base + size]) != fingerprint:
            continue
        elf = read_elf(right.path)
        sections = elf["sections"]
        index, = [i for i, s in enumerate(sections) if s["name"] == ".rodata"]
        local = [(i, s) for i, s in enumerate(elf["symbols"]) if s["section"] == index]
        if xa:
            # The unused local name marks the second string. Both active pairs
            # reference the section symbol, with addends zero and 16.
            (_, _), (marker, label) = local
            if (size != 28 or label["binding"] or label["type"] or label["value"] != 16
                    or left.definitions.get("D_8010AA34") != address + 16
                    or any(info >> 8 == marker for sec in sections if sec["type"] == 9
                           for _, info in struct.iter_unpack("<II", sec["data"]))):
                raise ValueError("Unexpected XA string references")
            local = local[:1]
        if (len(local) != 1 or local[0][1]["type"] != 3 or local[0][1]["value"] or local[0][1]["binding"]
                or any(s["name"] in (".rel.rodata", ".rela.rodata") for s in sections)
                or any(s["name"] == name for s in elf["symbols"])
                or digest(sections[index]["data"]) != fingerprint):
            continue
        # Append an undefined global and redirect only references to the
        # local section symbol. Keep the original HI/LO addends and code.
        data = bytearray(right.path.read_bytes())
        shoff, = struct.unpack_from("<I", data, 32)
        stride, = struct.unpack_from("<H", data, 46)
        symidx, = [i for i, s in enumerate(sections) if s["type"] == 2]
        table = sections[symidx]
        strings = sections[table["link"]]["data"]
        refs = []
        for i, sec in enumerate(sections):
            if sec["type"] != 9:
                continue
            start, = struct.unpack_from("<I", data, shoff + i * stride + 16)
            for j, (offset, info) in enumerate(struct.iter_unpack("<II", sec["data"])):
                if info >> 8 == local[0][0]:
                    refs.append((sec["name"], offset, info & 255))
                    struct.pack_into("<I", data, start + j * 8 + 4, len(elf["symbols"]) << 8 | (info & 255))
        if not refs:
            continue
        if init_vector:
            text, = [s["data"] for s in sections if s["name"] == ".text"]
            if (refs != [(".rel.text", 32, 5), (".rel.text", 36, 6)]
                    or struct.unpack_from("<II", text, 32) != (0x3C050000, 0x24A50000)):
                raise ValueError("Unexpected INIT vector relocations")
        if addend:
            text, = [i for i, s in enumerate(sections) if s["name"] == ".text"]
            start, = struct.unpack_from("<I", data, shoff + text * stride + 16)
            if (refs != [(".rel.text", 20, 5), (".rel.text", 24, 6)]
                    or struct.unpack_from("<II", data, start + 20) != (0x3C020000, 0x24420000)):
                raise ValueError("Unexpected vector origin relocation pair")
            struct.pack_into("<H", data, start + 24, addend)
        sym = struct.pack("<IIIBBH", len(strings), 0, 0, 0x10, 0, 0)
        symbols = bytearray(table["data"])
        if xa:
            if refs != [(".rel.text", off, kind) for off, kind in ((56, 5), (60, 6), (212, 5), (216, 6))]:
                raise ValueError("Unexpected XA string relocations")
            symbols[marker * 16:(marker + 1) * 16] = bytes(16)
        for i, payload in [(symidx, symbols + sym), (table["link"], strings + name.encode() + b"\0")]:
            struct.pack_into("<II", data, shoff + i * stride + 16, len(data), len(payload))
            data.extend(payload)
        trim_fill(data, index, 0)
        right.path.write_bytes(data)
        del right.parts[".rodata"]
        right.references[name] = address - addend
        shared[right.name] = name
    return shared


def export_particle_slot(data, elf, layout, *, allocation=None):
    """Expose the assembly object's local storage label without changing section bytes."""
    index, slot = next((i, s) for i, s in enumerate(elf["symbols"])
                       if s["name"] == particle_storage.OBJECT)
    address, size, sha = layout[".text"]
    if allocation is None:
        allocation = particle_storage.ADDRESS, particle_storage.DIGEST
    start, end = address + 80, address + 176
    if ((address, sha) != allocation
            or size != 192 or slot["binding"] or slot["type"] != 1
            or elf["sections"][slot["section"]]["name"] != ".text"
            or address + slot["value"] != start or slot["size"] != end - start):
        raise ValueError("Unexpected assembly storage label")
    i, table = next((i, s) for i, s in enumerate(elf["sections"]) if s["type"] == 2)
    shoff, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    symbols = bytearray(table["data"])
    entry = symbols[index * 16:(index + 1) * 16]
    struct.pack_into("<I", symbols, index * 16, 0)
    entry[12] = 0x11  # STB_GLOBAL | STT_OBJECT; local relocation indices stay valid.
    struct.pack_into("<II", data, shoff + i * stride + 16, len(data), table["size"] + 16)
    data.extend(symbols + entry)
    return start


def normalize_player_slots(unit):
    """PlayerInit stores indices 1..3 at biased bases; keep the regional source intact."""
    elf = read_elf(unit.path)
    data = bytearray(unit.path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    text, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".text"]
    start, = struct.unpack_from("<I", data, shoff + text * stride + 16)
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    changes = {"attachments": "gNPCGrenadeGobj", "attachmentFrames": "gNPCGrenadeFrame"}
    sites = [(pos, info & 255, elf["symbols"][info >> 8]["name"])
             for pos, info in struct.iter_unpack("<II", rel)
             if elf["symbols"][info >> 8]["name"] in changes]
    if sites != [(0x61C, 5, "attachments"), (0x624, 6, "attachments"),
                 (0x628, 5, "attachmentFrames"), (0x630, 6, "attachmentFrames")]:
        raise ValueError("Unexpected PlayerInit slot relocations")
    for (pos, kind, _), word in zip(sites, (0x3C010000, 0xAC300000, 0x3C010000, 0xAC230000)):
        if struct.unpack_from("<I", data, start + pos)[0] != word:
            raise ValueError("Unexpected PlayerInit slot addend or instruction")
        if kind == 6:
            struct.pack_into("<h", data, start + pos, -4)
    unit.path.write_bytes(data)
    rename_symbols(unit.path, changes)
    for old, new in changes.items():
        unit.references[new] = unit.references.pop(old) + 4


def prepare(row, path, parts, output, base, *, gp=GP, pic_size=0, particle_allocation=None):
    elf = read_elf(path)
    if elf["type"] != 1:
        raise ValueError(f"Expected a relocatable object: {path}")
    name = row["name"]
    data = bytearray(path.read_bytes())
    sections = elf["sections"]
    layout = {}
    padding = 0
    for i, sec in enumerate(sections):
        key = sec["name"]
        if not sec["size"] or not sec["flags"] & 2 or key in (".reginfo", ".MIPS.abiflags"):
            continue
        if key not in parts or key in layout or sec["type"] != 1:
            raise ValueError(f"{name}: unexpected allocated section {key}")
        part = parts[key]
        address, size = int(part["address"], 16), part["size"]
        if key == ".text" and "target_file_offset" in row:
            address = base + int(row["target_file_offset"], 16)
        if not 0 < size <= len(sec["data"]):
            raise ValueError(f"{name}: invalid {key} size")
        padding += text_overrun(sec["data"], size)
        trim_fill(data, i, size)
        layout[key] = (address, size, part["target_sha256"])
    if layout.keys() != parts.keys():
        raise ValueError(f"{name}: missing allocated section")
    definitions, refs = {}, {}
    bindings = row.get("linker_symbols", row.get("external_symbols", {})) | row.get("external_bss_symbols", {})
    bindings.update({s: v for s, v in row.get("absolute_symbols", {}).items() if s in LOAD_EXPRESSIONS})
    if "_gp" in bindings and int(bindings["_gp"], 16) != gp:
        raise ValueError(f"{name}: unexpected GP")
    for sym in elf["symbols"]:
        if not sym["section"] or not sym["binding"]:
            continue
        key = sections[sym["section"]]["name"]
        if key not in layout or sym["value"] + sym["size"] > layout[key][1]:
            raise ValueError(f"{name}: unsupported definition {sym['name']}")
        definitions[sym["name"]] = layout[key][0] + sym["value"]
    for sec in sections:
        if sec["type"] != 9 or sec["name"] == ".rel.pdr":
            continue
        key = sec["name"].removeprefix(".rel")
        for offset, info in struct.iter_unpack("<II", sec["data"]):
            kind = info & 255
            if offset & 3 or key not in layout or offset + 4 > layout[key][1]:
                raise ValueError(f"{name}: relocation outside {key}")
            sym = elf["symbols"][info >> 8]
            if kind == 10 and pic_size and key == ".text":
                text, = [s for s in sections if s["name"] == key]
                word, = struct.unpack_from("<I", text["data"], offset)
                address = int(bindings.get(sym["name"], "0"), 16)
                if sym["section"] or word >> 16 != 0x0411 or not base <= address < base + pic_size:
                    raise ValueError(f"{name}: PC-relative call is not a same-module BNR BAL")
            elif kind not in (2, 4, 5, 6, 7):
                raise ValueError(f"{name}: unsupported MIPS relocation {kind}")
            if sym["section"] == 0 and sym["name"]:
                symbol = sym["name"]
                refs[symbol] = int(bindings[symbol], 16) if symbol in bindings else None
    if ".text" in layout and definitions.get(name) != layout[".text"][0]:
        raise ValueError(f"{name}: function not at section start")
    if name == particle_storage.OWNER:
        definitions[particle_storage.OBJECT] = export_particle_slot(data, elf, layout, allocation=particle_allocation)
    for symbol, value in row.get("symbols", {}).items():
        if definitions.get(symbol) != int(value, 16):
            raise ValueError(f"{name}: misplaced data symbol {symbol}")
    output.write_bytes(data)
    unit = Unit(name, output, layout, definitions, refs, padding)
    if name == "PlayerInit":
        normalize_player_slots(unit)
    return unit


def resolve(units):
    owners, uses, addresses = defaultdict(list), defaultdict(set), defaultdict(list)
    for u in units:
        for symbol, address in u.definitions.items():
            owners[symbol].append(u.name)
            addresses[address].append(symbol)
        for symbol, address in u.references.items():
            uses[symbol].add(address)
    duplicates = {s: rows for s, rows in owners.items() if len(rows) > 1}
    conflicts = {s: sorted(values, key=str) for s, values in uses.items() if len(values) > 1}
    aliases, unresolved = {}, {}
    for symbol, values in uses.items():
        if symbol in conflicts:
            continue
        address, = values
        if symbol in owners:
            if symbol not in addresses[address]:
                conflicts[symbol] = [f"definition differs from {address}"]
            continue
        candidates = [] if symbol in LOAD_EXPRESSIONS else [
            s for s in addresses[address] if s not in LOAD_EXPRESSIONS]
        if len(candidates) == 1 and all(re.fullmatch(r"[a-zA-Z_]\w*", n)
                                        for n in (symbol, candidates[0])):
            aliases[symbol] = candidates[0]
        else:
            unresolved[symbol] = address
    return owners, duplicates, conflicts, aliases, unresolved


def closed_group(units, owners, blocked, aliases, excluded):
    selected = {u.name for u in units} - excluded
    while True:
        remaining = {u.name for u in units if u.name in selected and all(
            s not in blocked and owners[aliases.get(s, s)][0] in selected for s in u.references)}
        if selected == remaining:
            return [u for u in units if u.name in selected]
        selected = remaining


def layout_overlaps(units):
    spans = sorted((a, a + n, u.name, key) for u in units for key, (a, n, _) in u.parts.items())
    result = []
    for i, left in enumerate(spans):
        for right in spans[i + 1:]:
            if right[0] >= left[1]:
                break
            result.append((left, right))
    return result


def select_group(units, owners, conflicts, aliases, missing):
    blocked = conflicts.keys() | missing.keys()
    group = closed_group(units, owners, blocked, aliases, set())
    # Prefer compiler-emitted tables only when their function can actually
    # link. Otherwise keep the independently compiled data object.
    data = {u.name for u in group if ".text" not in u.parts}
    excluded = {s[2] for pair in layout_overlaps(group) for s in pair if s[2] in data}
    return closed_group(group, owners, blocked, aliases, excluded)


def link(directory, units, aliases, label, *, gp=GP, pack_runs=False, load_expressions=LOAD_EXPRESSIONS):
    lines = [f"_gp = {gp:#x};", "SECTIONS {", ".sn_ctors : { KEEP(*(.ctors .ctors.*)) }",
             'ASSERT(SIZEOF(.sn_ctors) == 0, "Unexpected startup constructors")']
    used = {s for u in units for s in u.references}
    lines.extend(f"{s} = {name};" for s, name in sorted(aliases.items()) if s in used)
    expected = {}
    end = None
    for address, key, name, u in sorted((part[0], k, u.name, u)
                                        for u in units for k, part in u.parts.items()):
        section = f"{key}.{u.path.stem}"
        expected[section] = (name, u.parts[key])
        origin = "." if pack_runs and address == end else hex(address)
        lines.append(f"{section} {origin} : SUBALIGN(1) {{ {u.path.name}({key}) }}")
        end = address + u.parts[key][1]
    for u in units:
        if u.name in ("runtime", "init_runtime"):
            for symbol, expr in load_expressions.items():
                if symbol in u.definitions:
                    lines.append(f"{symbol} = ABSOLUTE({expr});")
                    lines.append(f'ASSERT({symbol} == {u.definitions[symbol]:#x}, "Invalid {symbol}")')
    if pack_runs:
        # Empty input sections can otherwise align the cursor between packed objects.
        for section in (".text", ".data", ".rodata", ".sdata", ".bss"):
            lines.append(f".remaining{section} : SUBALIGN(1) {{ *({section}) }}")
            lines.append(f'ASSERT(SIZEOF(.remaining{section}) == 0, "Unexpected {section} input")')
    # No GOT input sections or GOT relocations are accepted above. LLD emits
    # two reserved GOT words even for a static non-PIC MIPS link.
    lines.extend(["/DISCARD/ : { *(.got .reginfo .MIPS.abiflags .pdr .mdebug* .comment .gnu.attributes) }", "}"])
    (directory / f"{label}.ld").write_text("\n".join(lines) + "\n")
    cmd = [*LD, "-EL", "-T", f"{label}.ld", "-Map", f"{label}.map",
           "-o", f"{label}.elf", *[u.path.name for u in units]]
    with (directory / f"{label}.log").open("w") as log:
        status = subprocess.run(cmd, cwd=directory, stderr=log).returncode
    return status, expected


def check_link(path, expected, images, base, support=None, overlay_bss=None):
    if len(images) != 2 or (support is not None and len(support[1]) != 2):
        raise ValueError("Expected both US disc images")

    def input_for(name):
        imported = support is not None and name in support[0]
        sources, origin = support[1:] if imported else (images, base)
        bounds = BSS if name == "runtime" else overlay_bss
        return sources, origin, bounds, not imported

    return verify_sections(path, expected, input_for)


def verify_sections(path, expected, input_for):
    elf = read_elf(path)
    if elf["type"] != 2:
        raise ValueError("Expected a final link")
    if any(s["type"] in (4, 9) and s["size"] for s in elf["sections"]):
        raise ValueError("Unexpected relocations after static link")
    sections = {s["name"]: s for s in elf["sections"] if s["flags"] & 2 and s["size"]}
    if sections.keys() != expected.keys():
        raise ValueError(f"Unexpected output sections: {sections.keys() ^ expected.keys()}")
    globals_by_name = {s["name"]: s for s in elf.get("symbols", []) if s["binding"] and s["section"]}
    counts = defaultdict(int)
    for section, (name, (address, size, fingerprint)) in expected.items():
        sec = sections[section]
        sources, origin, bounds, measured = input_for(name)
        if fingerprint is None:
            owner = section.rsplit(".", 1)[0].removeprefix(".bss.")
            symbol = globals_by_name.get(owner)
            if (not section.startswith(".bss.") or sec["type"] != 8 or sec["flags"] & 3 != 3
                    or sec["address"] != address or sec["size"] != size
                    or not symbol or symbol["value"] != address or symbol["size"] != size
                    or elf["sections"][symbol["section"]] != sec
                    or not bounds or not bounds[0] <= address < address + size <= bounds[1]):
                raise ValueError(f"Invalid linked BSS: {section}")
            continue
        if name == particle_storage.OWNER:
            slot = globals_by_name.get(particle_storage.OBJECT)
            if (not slot or slot["type"] != 1 or slot["value"] != address + 80 or size != 192
                    or slot["size"] != 96 or elf["sections"][slot["section"]] != sec
                    or sec["data"][80:176] != bytes(96)):
                raise ValueError("Misplaced particle storage")
        offset = address - origin
        if (sec["type"] != 1 or sec["address"] != address or sec["size"] != size
                or digest(sec["data"]) != fingerprint
                or not sources or offset < 0
                or any(img[offset:offset + size] != sec["data"] for img in sources)):
            raise ValueError(f"Linked bytes or address differ: {name} {section}")
        if measured:
            counts[section.rsplit(".", 1)[0]] += size
    return dict(counts)


def main_dependencies(directory, overlay, linked):
    """Bring real MAIN objects and their transitive dependencies into each overlay link."""
    owners, _, _, aliases, _ = resolve(linked)
    destinations = {a for u in overlay for a in u.references.values()}
    required = {u.name for u in linked if destinations.intersection(u.definitions.values())}
    by_name = {u.name: u for u in linked}
    queue = sorted(required)
    while queue:
        for symbol in by_name[queue.pop()].references:
            owner, = owners[aliases.get(symbol, symbol)]
            if owner not in required:
                required.add(owner)
                queue.append(owner)
    result = []
    for u in linked:
        if u.name in required:
            path = directory / ("main_" + u.path.name)
            path.write_bytes(u.path.read_bytes())
            if u.name == "MemCardCallback" and any(v.name == u.name for v in overlay):
                # MOVIE has its own LIBMCRD. MAIN's only consumer uses DSCB.
                if aliases.get("DsReadyCallback") != u.name or any(u.name in v.references for v in linked):
                    raise ValueError("Ambiguous MAIN callback import")
                rename_symbols(path, {u.name: "DsReadyCallback"}, defined=True)
                u = replace(u, name="DsReadyCallback", definitions={"DsReadyCallback": u.definitions[u.name]})
            result.append(replace(u, path=path, parts=u.parts.copy(), references=u.references.copy()))
    return result


def declaration_fingerprint(unit, original, section, first, end):
    base = unit.parts[section][0]
    start = unit.definitions[first]
    source, = [s["data"] for s in original["sections"] if s["name"] == section]
    expected = bytearray(source[start-base:end-base])
    relocations = {}
    for sec in original["sections"]:
        if sec["name"] != ".rel" + section:
            continue
        for off, info in struct.iter_unpack("<II", sec["data"]):
            pos = base + off - start
            if pos >= len(expected) or pos + 4 <= 0:
                continue
            name = original["symbols"][info >> 8]["name"]
            if (first not in ("D_8011CE58", "D_801422CC", "D_8014AFFC", "gCASAnimSeqList", "gLevelOverlays",
                              "mBorderPaletteColors", "mControllerMenuEntries", "mOptionMenuEntries", "D_80142284",
                              "D_8014C09C", "D_8010A4A0", "LoadLevFileBlock", "strbufPtr")
                    or info & 255 != 2 or pos < 0 or pos & 3 or pos in relocations
                    or expected[pos:pos+4] != bytes(4) or unit.references.get(name) is None):
                raise ValueError(f"Unsupported relocated declaration in {first}")
            relocations[pos] = name
            # Fingerprint only: LLD must resolve the original C pointers itself.
            struct.pack_into("<I", expected, pos, unit.references[name])
    if first == "D_8010A4A0" and (len(expected) != 48 or expected[:4] != bytes(4)
                                  or set(relocations) != set(range(4, 48, 4))):
        raise ValueError("Incomplete interface callback table")
    if first == "LoadLevFileBlock" and (len(expected) != 92 or expected[:4] != bytes(4)
                                        or set(relocations) != set(range(4, 92, 4))):
        raise ValueError("Incomplete level loader table")
    if first == "strbufPtr" and relocations != {0: "menu_09258", 4: "menu_092BC", 8: "menu_09320"}:
        raise ValueError("Incomplete MENU string buffers")
    return digest(expected), relocations


def independent_data(directory, unit, row, first, stop):
    """Compile adjacent complete C declarations without the blocked tables beside them."""
    section = ".rodata" if row["section"] == "rdata" else ".data"
    base, length, _ = unit.parts[section]
    start = unit.definitions[first]
    end = unit.definitions[stop] if stop else base + length
    symbols = {n: a for n, a in unit.definitions.items() if start <= a < end}
    fingerprint, relocations = declaration_fingerprint(unit, read_elf(unit.path), section, first, end)
    path = directory / f"part_{first}_{unit.path.name}"
    obj = directory / f"split_{unit.path.name}"
    pal_cd = row["source_path"] in ("regional/src/english_cd_data.c", "regional/src/pal_cd_data.c",
                                    "regional/src/pal_g_cd_data.c")
    view = ["-include", os.path.relpath(ROOT / "link/callback_view.c")] if first in ("D_8011BD98", "D_8011CEB8") else []
    if pal_cd:
        view.append("-DSF_ENGLISH_PAL")
    subprocess.run([*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", *view,
                    "-ffreestanding", "-fdata-sections", "-fno-zero-initialized-in-bss",
                    "-c", os.path.relpath(ROOT / row["source_path"]), "-o", obj], check=True)
    script = obj.with_suffix(".ld")
    inputs = " ".join(f"*({section}.{n})" for n in sorted(symbols, key=symbols.get))
    script.write_text(f"SECTIONS {{ {section} : {{ {inputs} }} /DISCARD/ : {{ *({section}.*) }} }}\n")
    subprocess.run([*LD, "-EL", "-r", "-T", script, "-o", path, obj], check=True)
    part = dict(address=hex(start), size=end-start, target_sha256=fingerprint)
    bindings = {n: hex(unit.references[n]) for n in relocations.values()}
    fragment = prepare(dict(name=f"{unit.name}.{first}", linker_symbols=bindings), path, {section: part}, path, 0)
    if relocations and switch_entries(fragment, section) != relocations:
        raise ValueError(f"Changed source relocations for {first}")
    emitted = read_elf(path)
    widths = {s["name"]: s["size"] for s in emitted["symbols"] if s["name"] in symbols and s["section"]}
    if first == "D_8011BD98" and (symbols["sf_main_half_8011bdf2"] != start + 90 or widths.pop("sf_main_half_8011bdf2") != 2
                 or symbols["callbackStateWord"] != start + 88 or widths.pop("callbackStateWord") != 4
                 or widths[first] != 240):
        raise ValueError("Unexpected callback state field")
    if first == "D_8011CEB8" and pal_cd:
        if symbols["sf_video_mode_word"] != start + 160 or widths[first] != 128 or widths["sf_video_mode_word"] != 4:
            raise ValueError("Unexpected PAL video mode word")
    elif first == "D_8011CEB8" and (symbols["sf_video_mode_word"] != start + 128
                                 or widths.pop("sf_video_mode_word") != 4 or widths[first] != 144):
        raise ValueError("Unexpected video mode word")
    sizes = sum(widths.values())
    if fragment.definitions != symbols or set(fragment.references) != set(bindings) or sizes != end - start:
        raise ValueError(f"Incomplete source declarations for {first}")
    return fragment


def menu_switch_ends(directory, unit, units):
    """Compile the terminal source elements omitted from three shorter switch tables."""
    source = read_elf(unit.path)
    data, = [s["data"] for s in source["sections"] if s["name"] == ".rodata"]
    rel, = [s["data"] for s in source["sections"] if s["name"] == ".rel.rodata"]
    sites = {pos for pos, info in struct.iter_unpack("<II", rel) if info & 255 == 2}
    by_name = {u.name: u for u in units}
    obj = directory / "menu_tails.o"
    subprocess.run([*CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                    "-ffreestanding", "-fdata-sections", "-fno-zero-initialized-in-bss",
                    "-c", os.path.relpath(ROOT / "link/menu_tails.c"), "-o", obj], check=True)
    for start, end, symbol, owner in (
            ("D_80142400", "D_80142420", "endMain", "iExecuteMain"),
            ("D_80142420", "D_80142438", "endCheats", "menu_01C34"),
            ("D_80142468", "D_801424A8", "endController", "iMenuSetController")):
        lo, hi = unit.definitions[start], unit.definitions[end]
        offset = lo - unit.parts[".rodata"][0]
        size = hi - lo
        if (by_name[owner].parts[".rodata"][:2] != (lo, size - 4)
                or {p - offset for p in sites if offset <= p < offset + size} != set(range(0, size - 4, 4))):
            raise ValueError(f"Changed MENU switch layout for {owner}")
        tail = data[offset+size-4:offset+size]
        script, path = directory / (symbol + ".ld"), directory / (symbol + ".o")
        script.write_text(f"SECTIONS {{ .rodata : {{ *(.rodata.{symbol}) }} "
                          "/DISCARD/ : { *(.rodata.*) } }\n")
        subprocess.run([*LD, "-EL", "-r", "-T", script, "-o", path, obj], check=True)
        part = dict(address=hex(hi - 4), size=4, target_sha256=digest(tail))
        fragment = prepare(dict(name=f"{unit.name}.{symbol}"), path, {".rodata": part}, path, 0)
        if (fragment.references or fragment.definitions != {symbol: hi - 4}
                or [s["data"] for s in read_elf(path)["sections"] if s["name"] == ".rodata"] != [tail]):
            raise ValueError(f"Changed terminal element for {owner}")
        yield fragment


def pickup_queue_refs(elf, symbol):
    pairs = [(sec["name"], offset, info & 255)
             for sec in elf["sections"] if sec["type"] == 9
             for offset, info in struct.iter_unpack("<II", sec["data"]) if info >> 8 == symbol]
    if pairs != [(".rel.text", 136, 5), (".rel.text", 140, 6),
                 (".rel.text", 160, 5), (".rel.text", 164, 6)]:
        raise ValueError("Unexpected pickup queue relocations")
    text, = [s for s in elf["sections"] if s["name"] == ".text"]
    if any(struct.unpack_from("<II", text["data"], offset) != (0x3C080000, 0x25083974)
           for _, offset, kind in pairs if kind == 5):
        raise ValueError("Unexpected pickup queue addend")
    return [offset for _, offset, kind in pairs if kind == 6]


def normalize_pickup_queue(units):
    """PickupObjectSet and PickupObjectTake use the same NPC and second-player queues."""
    by_name = {u.name: u for u in units}
    setter = by_name["PickupObjectSet"]
    queue = by_name["PickupObjectTake"].references["pickupNpcQueue"]
    if (setter.references["gPlayerCameraArray"] + 0x3974 != queue
            or by_name["runtime"].definitions["pickupNpcQueue"] != queue
            or by_name["iPickupObjectTakenMsg"].references["pickupNpcQueue"] != queue
            or by_name["runtime"].definitions["sf_gPlayer2Info"] != queue - 0x424 + 2744
            or setter.references["gPlayerInfo"] + 0x55c + 0x424 != queue + 2744):
        raise ValueError("Inconsistent pickup queue owners")
    elf = read_elf(setter.path)
    symbol, = [i for i, s in enumerate(elf["symbols"]) if not s["section"] and s["name"] == "gPlayerCameraArray"]
    offsets = pickup_queue_refs(elf, symbol)
    data = bytearray(setter.path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    text, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".text"]
    start, = struct.unpack_from("<I", data, shoff + text * stride + 16)
    for offset in offsets:
        struct.pack_into("<H", data, start + offset, 0)
    setter.path.write_bytes(data)
    rename_symbols(setter.path, {"gPlayerCameraArray": "pickupNpcQueue"})
    del setter.references["gPlayerCameraArray"]
    setter.references["pickupNpcQueue"] = queue


def patch_storage(directory, units):
    """Provide the excluded in-text buffer, not an additional measured unit."""
    patch, = [u for u in units if u.name == "_Patch1"]
    start = patch.references["_patch1Array"]
    region, = [r for r in config("main_code_exclusions")["ranges"] if int(r["start"], 16) == start]
    if (region["size"] != 48 or start + 48 != int(region["end"], 16)
            or start + 48 != patch.parts[".text"][0] or region["sha256"] != digest(bytes(48))):
        raise ValueError("Invalid _patch1Array extent")
    source = directory / "patch_storage.o"
    subprocess.run([*ASSEMBLER, "-o", source], check=True, input=b"""
.data
.globl _patch1Array
.type _patch1Array, @object
_patch1Array:
    .zero 48
.size _patch1Array, . - _patch1Array
""")
    part = dict(address=region["start"], size=48, target_sha256=region["sha256"])
    return prepare({"name": "_patch1Array"}, source, {".data": part}, directory / "patch.o", start)


def run(target, main_link=None, reverse=(), originals=None):
    directory = BUILD / "combined" / target
    directory.mkdir(parents=True, exist_ok=True)
    for artifact in ("audit.json", "closed.elf", "all.elf", "combined.o"):
        (directory / artifact).unlink(missing_ok=True)
    main = target == "MAIN"
    filename = f"BIN/{target}.OVL"
    discs = (("disc1", "SCUS_944.51"), ("disc3", "SCUS_944.92"))
    images = [(ROOT / "analysis" / disc / "extracted" / (exe if main else filename)).read_bytes()
              for disc, exe in discs]
    if main:
        base = 0x80010000 - 0x800
        sha = config("bytematch")["target_executable_sha256"]
    else:
        file = config("overlay_data_objects")["files"][filename]
        base, sha = int(file["load_address"], 16), file["sha256"]
    if any(digest(img) != sha for img in images):
        raise ValueError(f"Wrong retail inputs for {target}")
    units = [prepare(row, path, parts, directory / f"u{i}.o", base)
             for i, (row, path, parts) in enumerate(inputs(target))]
    sdk, pending = [], []
    if main or target == "MOVIE":
        sdk, pending = sdk_objects(directory, units if main else units + main_link[0], images, base)
    units.extend(sdk)
    measured = {u.name for u in units}
    support = None
    overlay_bss = None
    if main:
        runtime = runtime_storage(directory, units)
        import frame_storage
        frame_storage.verify(units, runtime, images, base)
        import level_modules
        level_modules.verify_shake(images, base, units)
        verify_subdivisions(units, runtime, images, base)
        verify_cas_flash(units, runtime, images, base)
        verify_fog_field(units, runtime, images, base)
        region, = [r for r in config("main_data_scope")["excluded"] if r["name"] == "embedded_hogs"]
        start = runtime.definitions["sf2_change_overlay_destination"] + config(
            "overlay_data_scope")["retail_files"]["INIT.OVL"]["size"]
        if start != int(region["start"], 16) or any(base + len(img) != int(region["end"], 16) for img in images):
            raise ValueError("Unexpected excluded load group")
        first, second = [archive_origins(img, base, start) for img in images]
        if first != second:
            raise ValueError("Inconsistent load group directories")
        runtime.definitions.update(first)
        units.append(runtime)
        units.append(patch_storage(directory, units))
        normalize_pickup_queue(units)
    else:
        overlay_bss = overlay_storage(target, images, base)
        units.append(runtime_storage(directory, units, target, overlay_bss))
        linked, main_images, main_base = main_link
        for unit in reverse:
            path = directory / ("reverse_" + unit.path.name)
            path.write_bytes(unit.path.read_bytes())
            units.append(replace(unit, path=path, parts=unit.parts.copy(), references=unit.references.copy()))
        imports = main_dependencies(directory, units, linked)
        support = ({u.name for u in imports}, main_images, main_base)
        support[0].update(u.name for u in reverse)
        units.extend(imports)
    if not units or len({u.name for u in units}) != len(units):
        raise ValueError("Missing or duplicate unit names")
    if target in ("MAIN", "TITLE"):
        verify_title_accesses(target, units, images, base)
    shared = share_constants(units)
    initial = resolve(units)[2]
    renamed = disambiguate(units, initial)
    owners, duplicates, conflicts, aliases, missing = resolve(units)
    overlaps = layout_overlaps(units)
    audit = dict(target=target, objects=len(measured), gp=GP, bss=BSS if main else overlay_bss,
                 linker=subprocess.check_output([*LD, "--version"], text=True).strip(),
                 retail_sha256=sha, image_base=base,
                 sdk_objects=len(sdk), sdk_pending=pending,
                 bss_references={s: a for s, a in missing.items() if a and BSS[0] <= a < BSS[1]},
                 duplicates=duplicates, original_conflicts=initial, renamed=renamed, shared_constants=shared,
                 conflicts=conflicts, aliases=aliases, unresolved=missing,
                 overlaps=overlaps, objects_by_name={u.name: dict(object=u.path.name, parts=u.parts,
                     definitions=u.definitions, references=u.references, fill=u.padding) for u in units})
    report = directory / "audit.json"
    report.write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
    print(target, len(measured), "measured objects;", len(duplicates), "duplicates;", len(conflicts),
          "conflicts;", len(aliases), "aliases;", len(missing), "missing;", len(overlaps), "overlaps", flush=True)
    subprocess.run([*LD, "-EL", "-r", "-o", "combined.o",
                    *[u.path.name for u in units]], cwd=directory, check=True)
    status, expected = link(directory, units, aliases, "all")
    audit["all_link_exit"] = status
    if status and "undefined symbol:" not in (directory / "all.log").read_text():
        raise ValueError(f"Unexpected all-object link failure: {directory / 'all.log'}")
    if status == 0:
        audit["all_sections"] = check_link(directory / "all.elf", expected, images, base, support, overlay_bss)
    selected = select_group(units, owners, conflicts, aliases, missing)
    # Only the closed subset uses fragments. Keep the full link and measured
    # inventory intact; never credit a fragment as its whole parent object.
    ranges = {
        "MAIN": {"MainRdata_8010A4A0": [("D_8010A4A0", "D_8010A4D0"), ("D_8010A4D0", None)],
                  "MainRdata_8010BD78": [("D_8010BD78", "jtbl_8010BD7C")],
                  "MainRdata_8010C060": [("D_8010C060", "jtbl_8010C064")],
                  "MainDataCASLists": [("gCASAnimSeqList", "gCASFuncList")],
                  "MainData_8011BD98": [("D_8011BD98", "__heapbase"), ("D_8011CE58", "D_8011CE98"),
                                       ("D_8011CE98", "D_8011CEB8"), ("D_8011CEB8", "D_8011CF9C"),
                                       ("D_8011CFBC", None)],
                  "MainData_8011E344": [("_spu_RXX", None)]},
        "MOVIE": {"MovieRdata_00008": [("D_80142158", "D_80142200"), ("D_801422CC", None)]},
        "INIT": {"InitRdata_00000": [("D_80158878", "D_80158954"), ("D_80158A00", None)],
                 "InitData_0FEF8": [("gLevelOverlays", "LoadLevFileBlock"), ("mBorderPaletteColors", None)]},
        "MENU": {"MenuRdata_00008": [("D_80142158", "D_80142284"), ("D_80142284", "D_801423F0"),
                                     ("D_801423F0", "D_80142400"), ("D_80142460", "D_80142468"),
                                     ("D_801424E4", "D_80142510"),
                                     ("D_8014255C", "D_80142588")],
                 "MenuData_08AE0": [("mMenuWindow", "mMainMenuEntries"),
                                    ("mOptionMenuEntries", "mControllerMenuEntries"),
                                    ("mControllerMenuEntries", "mMenuModes"),
                                    ("D_8014AFFC", "D_8014B03C"),
                                    ("mMenuCheatKeys", "strbufPtr")]},
        "TITLE": {"TitleRdata_00008": [("D_8014B958", "D_8014BD98"), ("D_8014BF80", "D_8014BFC0"),
                                       ("D_8014BF04", "D_8014BF20"), ("D_8014BFD4", "D_8014C078"),
                                       ("D_8014C09C", "D_8014C0C4"),
                                       ("D_8014C0C4", "D_8014C0D0"), ("D_8014C0E8", None)]},
    }[target]
    if originals is not None:
        originals[target] = ([u for u in units if not support or u.name not in support[0]], images, base)
    candidates = units
    if ranges:
        rows = {row["name"]: row for row in config("main_data_objects" if main else "overlay_data_objects")["objects"]}
        candidates = []
        for u in units:
            if u.name in ranges and u not in selected:
                fragments = [independent_data(directory, u, rows[u.name], first, stop)
                             for first, stop in ranges[u.name]]
                if u.name == "MenuRdata_00008":
                    fragments.extend(menu_switch_ends(directory, u, units))
                for part in fragments:
                    audit["objects_by_name"][part.name] = dict(object=part.path.name, parts=part.parts,
                        definitions=part.definitions, references=part.references, fill=part.padding)
                    candidates.append(part)
            else:
                candidates.append(u)
        owners, duplicates, conflicts, aliases, missing = resolve(candidates)
        if duplicates:
            raise ValueError("Duplicate partial data definitions")
        selected = select_group(candidates, owners, conflicts, aliases, missing)
    if not selected or layout_overlaps(selected):
        raise ValueError("No unambiguous closed group")
    status, expected = link(directory, selected, aliases, "closed")
    if status:
        raise ValueError(f"Closed link failed: {directory / 'closed.log'}")
    audit["closed_sections"] = check_link(directory / "closed.elf", expected, images, base, support, overlay_bss)
    audit["closed_objects"] = [u.name for u in selected if u.name in measured]
    if not audit["closed_objects"]:
        raise ValueError(f"No linked {target} objects")
    if reverse and target == "MOVIE":
        audit["playback_calls"] = playback_calls((reverse, main_images, main_base), audit,
                                                 read_elf(directory / "closed.elf"))
    if reverse:
        audit["reverse_main"] = [u.name for u in reverse if u.name in {x.name for x in selected}]
    audit["support_objects"] = [u.name for u in selected if u.name not in measured]
    report.write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
    print(target, "all-object link exit:", audit["all_link_exit"], "closed subset:",
          len(audit["closed_objects"]), "objects verified on both discs", audit["closed_sections"])
    local = [u for u in candidates if not support or u.name not in support[0]]
    return audit, (selected, images, base), local, measured


def joint_group(main, init):
    units = main + init
    owners, duplicates, conflicts, aliases, missing = resolve(units)
    if duplicates or len(set(u.name for u in units)) != len(units):
        raise ValueError("Duplicate MAIN/INIT definitions")
    # A shared load address is not evidence that heap or loader markers
    # refer to INIT data. Only import actual INIT function entries.
    functions = {u.name for u in init if ".text" in u.parts}
    local = {u.name for u in init}
    for u in main:
        for symbol, address in u.references.items():
            dest = aliases.get(symbol, symbol)
            if local.intersection(owners.get(dest, ())) and dest not in functions:
                missing[symbol] = address
                aliases.pop(symbol, None)
    selected = select_group(units, owners, conflicts, aliases, missing)
    if not selected or layout_overlaps(selected):
        raise ValueError("Invalid joint MAIN/INIT closure")
    return selected, aliases


def joint_link(main_run, init_run):
    directory = BUILD / "combined" / "MAIN_INIT"
    directory.mkdir(parents=True, exist_ok=True)
    (directory / "closed.elf").unlink(missing_ok=True)
    main, init = main_run[2], init_run[2]
    selected, aliases = joint_group(main, init)
    copies = []
    for i, u in enumerate(selected):
        path = directory / f"j{i}.o"
        path.write_bytes(u.path.read_bytes())
        copies.append(replace(u, path=path))
    status, expected = link(directory, copies, aliases, "closed")
    if status:
        raise ValueError(f"Joint link failed: {directory / 'closed.log'}")
    linked = {u.name for u in selected}
    providers = []
    for (audit, (_, images, base), candidates, measured), other in ((main_run, init_run), (init_run, main_run)):
        local = linked.intersection(u.name for u in candidates)
        providers.append(([u for u in selected if u.name in local], images, base))
        if not set(audit["closed_objects"]) <= local:
            raise ValueError("Joint link lost previously verified objects")
        support = (linked - local, other[1][1], other[1][2])
        sections = check_link(directory / "closed.elf", expected, images, base, support, init_run[0]["bss"])
        audit["standalone_objects"] = audit["closed_objects"]
        audit["standalone_sections"] = audit["closed_sections"]
        audit["standalone_support"] = audit["support_objects"]
        audit["closed_sections"] = sections
        audit["closed_objects"] = sorted(local & measured)
        audit["support_objects"] = sorted(local - measured)
        audit["joint_imports"] = sorted({aliases.get(s, s) for u in candidates if u.name in local
                                         for s in u.references} & {
            s for u in selected if u.name not in local for s in u.definitions})
        audit["joint_image"] = "MAIN_INIT/closed.elf"
        audit["joint_aliases"] = {s: aliases[s] for u in candidates for s in u.references if s in aliases}
        report = directory.parent / audit["target"] / "audit.json"
        report.write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
        print(audit["target"], "joint MAIN/INIT subset:", len(audit["closed_objects"]), sections)
    return providers


PLAYBACK_CALLS = {
    "iSysStartMovie": (0x8002C188, {"MovieSetStreamBufferNumSectors": 0x28,
                                    "MovieSetDoubleDecodeBuffers": 0x30, "MovieOpen": 0xEC}),
    "SysStopMovie": (0x8002BE68, {"MovieClose": 0x98}),
}
REVERSE_CALLS = {
    "MOVIE": {"EGSDeviceControllerInit": ("MemCardInit",),
              **{caller: tuple(sites) for caller, (_, sites) in PLAYBACK_CALLS.items()}},
    "TITLE": {"iAnimateTitle": ("AnimateTitleMode",)},
}


def playback_calls(main, movie, elf):
    """Verify MAIN call sites and final MOVIE functions even when a caller is still blocked."""
    if movie["target"] != "MOVIE":
        raise ValueError("Wrong playback bank")
    units, images, base = main
    verified = {}
    for caller, (start, sites) in PLAYBACK_CALLS.items():
        for callee, offset in sites.items():
            users = [u for u in units if callee in u.references]
            if (len(users) != 1 or users[0].name != caller or users[0].definitions.get(caller) != start
                    or users[0].parts[".text"][0] != start or callee not in movie["closed_objects"]):
                raise ValueError(f"Invalid MOVIE playback edge: {caller} -> {callee}")
            obj = read_elf(users[0].path)
            rels = [(s["name"], pos, info & 255) for s in obj["sections"] if s["type"] == 9
                    for pos, info in struct.iter_unpack("<II", s["data"])
                    if obj["symbols"][info >> 8]["name"] == callee]
            target = users[0].references[callee]
            provider = movie["objects_by_name"][callee]
            symbols = [s for s in elf["symbols"] if s["name"] == callee and s["binding"]]
            if (rels != [(".rel.text", offset, 4)] or len(images) != 2
                    or any(struct.unpack_from("<I", img, start + offset - base)[0]
                           != 0x0C000000 | ((target >> 2) & 0x03FFFFFF) for img in images)
                    or provider["definitions"].get(callee) != target or len(symbols) != 1
                    or symbols[0]["type"] != 2 or symbols[0]["value"] != target
                    or not 0 < symbols[0]["section"] < len(elf["sections"])
                    or elf["sections"][symbols[0]["section"]]["name"] != ".text." + Path(provider["object"]).stem
                    or (target, symbols[0]["size"]) != tuple(provider["parts"][".text"][:2])):
                raise ValueError(f"Invalid MOVIE playback target: {callee}")
            verified[callee] = dict(caller=caller, offset=offset, target=target)
    return verified


def include_overlay_callers(main, overlay):
    """Credit MAIN callers only in the image that verifies all actual callees."""
    target = overlay["target"]
    for name in overlay["reverse_main"]:
        unit = main["objects_by_name"][name]
        callees = REVERSE_CALLS[target].get(name)
        if (not callees or name not in overlay["support_objects"] or name in main["closed_objects"]
                or unit["parts"] != overlay["objects_by_name"][name]["parts"]
                or any(callee not in overlay["closed_objects"]
                       or unit["references"][callee] != overlay["objects_by_name"][callee]["definitions"][callee]
                       for callee in callees)):
            raise ValueError(f"Invalid {target} reverse dependency: {name}")
        main["closed_objects"].append(name)
        for key, (_, size, _) in unit["parts"].items():
            main["closed_sections"][key] += size
    main[target.lower() + "_callers"] = overlay["reverse_main"]
    (BUILD / "combined/MAIN/audit.json").write_text(json.dumps(main, indent=2, sort_keys=True) + "\n")


def check_status(results, modules=()):
    """Require the public status labels and evidence to agree with fresh local links."""
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    evidence = (ROOT / "docs/LINKING.md").read_text(encoding="utf-8")
    main, *overlays = results
    for label, rows in [("Main link", [main]), ("Overlay links", overlays + [r for r, _ in modules])]:
        count = sum(len(r["closed_objects"]) for r in rows)
        total = sum(r["objects"] for r in rows)
        percent = f"{100 * count / total:.1f}"
        badge = f"{label.replace(' ', '%20')}-{count}%2F{total}%20objects%20%28{percent}%25%29-blue"
        if (f"/badge/{badge}" not in readme or f"{count}/{total} objects ({percent}%)" not in readme
                or f"{count:,}/{total:,} objects ({percent}%)" not in evidence):
            raise ValueError(f"Stale link badge: {label}")
    for r in results:
        fields = [r["target"], r["objects"], len(r["closed_objects"]), sum(r["closed_sections"].values()),
                  len(r["unresolved"]), len(r["conflicts"]), len(r["overlaps"])]
        line = "| " + " | ".join(map(str, fields)) + " |"
        if not r["all_link_exit"] or line not in evidence.splitlines():
            raise ValueError(f"Update docs/LINKING.md: {line}")
    for kind in ("MISSION", "BNR"):
        rows = [r for r, _ in modules if r["file"].startswith(kind + "/")]
        active = sum(bool(r["closed_objects"]) for r in rows)
        placements = sum(r["placements"] for r in rows)
        linked = sum(len(r["closed_objects"]) for r in rows)
        total = sum(r["objects"] for r in rows)
        code = sum(r["closed_sections"].get(".text", 0) for r in rows)
        data = sum(sum(r["closed_sections"].values()) for r in rows) - code
        line = f"| {kind} | {active}/{len(rows)} | {placements} | {linked}/{total} | {code} | {data} |"
        if not rows or line not in evidence.splitlines():
            raise ValueError(f"Update docs/LINKING.md: {line}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=(*TARGETS, "ALL"))
    parser.add_argument("--partial", action="store_true",
                        help="require the verified closed subset, not a successful all-object link")
    parser.add_argument("--check-status", action="store_true", help="compare ALL results with published labels")
    parser.add_argument("--stage-report", action="store_true", help="refresh US objdiff linked measures from ALL")
    parser.add_argument("--incremental", action="store_true", help="reuse identical SDK assembler inputs for exploration")
    parser.add_argument("--disc1-archive", type=Path)
    parser.add_argument("--disc2-archive", type=Path)
    args = parser.parse_args()
    if args.incremental:
        if args.stage_report or args.check_status:
            parser.error("publication checks require uncached assembly")
        compiler = Path(shutil.which(CC[0]) or CC[0])
        assembler_key = hashlib.sha256(compiler.read_bytes()).digest() + json.dumps(ASSEMBLER).encode()
    if (args.check_status or args.stage_report) and args.target != "ALL":
        parser.error("reporting requires ALL")
    if bool(args.disc1_archive) != bool(args.disc2_archive) or (args.disc1_archive and args.target != "ALL"):
        parser.error("embedded linking requires ALL and both retail archive paths")
    if args.stage_report or args.check_status:
        args.disc1_archive = args.disc1_archive or ROOT / "local/inputs/Syphon Filter 2 (USA) (Disc 1).zip"
        args.disc2_archive = args.disc2_archive or ROOT / "local/inputs/Syphon Filter 2 (USA) (Disc 2).zip"
        if not args.disc1_archive.is_file() or not args.disc2_archive.is_file():
            parser.error("reporting requires --disc1-archive and --disc2-archive or the default US archives")
    start = perf_counter()
    originals = {}
    main_run = run("MAIN", originals=originals)
    shared_runs = {"MAIN": main_run}
    print(f"MAIN: {perf_counter() - start:.1f}s", flush=True)
    main_result, main_link = main_run[:2]
    results = [main_result] if args.target in ("MAIN", "ALL") else []
    images = {"MAIN": main_link[1][0]}
    for target in TARGETS[1:]:
        if args.target in ("ALL", target):
            phase = perf_counter()
            reverse = []
            if target in REVERSE_CALLS and args.target == "ALL":
                reverse = [u for u in main_run[2] if u.name in REVERSE_CALLS[target]]
            overlay_run = run(target, main_link, reverse, originals)
            if target in ("INIT", "TITLE", "MOVIE", "MENU"):
                shared_runs[target] = overlay_run
            print(f"{target}: {perf_counter() - phase:.1f}s", flush=True)
            result, linked = overlay_run[:2]
            if reverse:
                include_overlay_callers(main_result, result)
            if target == "INIT":
                phase = perf_counter()
                shared = joint_link(main_run, overlay_run)
                print(f"MAIN_INIT: {perf_counter() - phase:.1f}s", flush=True)
            results.append(result)
            images[target] = linked[1][0]
    modules = []
    if args.disc1_archive:
        phase = perf_counter()
        import embedded
        import shared_title
        missions, witnesses, bnrs = {}, [], {}
        modules = embedded.run(args.disc1_archive, args.disc2_archive, shared=shared,
                               missions=missions, witnesses=witnesses, bnrs=bnrs)
        import bnr_files
        audit = shared_title.run(shared_runs, originals, missions, witnesses, bnrs)
        bnr_files.build(modules, witnesses, audit)
        import level_files
        import disc_replay
        archives = args.disc1_archive, args.disc2_archive
        level_files.run(archives, witnesses)
        disc_replay.run(archives, BUILD / "combined/SHARED")
        print(f"Embedded: {perf_counter() - phase:.1f}s", flush=True)
    if args.check_status:
        check_status(results, modules)
    if not args.partial and any(r["all_link_exit"] for r in results):
        raise SystemExit("All-object link failed; see all.log and audit.json. No complete rebuild.")
    if args.stage_report:
        phase = perf_counter()
        import completion
        config_data = config("bytematch")
        names = set()
        for result, image in [(r, images[r["target"]]) for r in results] + modules:
            additions = completion.linked_units(result, image, config_data)
            if additions & names:
                raise ValueError(f"Duplicate link credit: {additions & names}")
            names.update(additions)
        completion.stage(names)
        print(f"Report: {perf_counter() - phase:.1f}s", flush=True)
    print(f"Total: {perf_counter() - start:.1f}s")
