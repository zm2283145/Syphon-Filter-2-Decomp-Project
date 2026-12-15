"""Link closed English PAL object groups and check them against both discs."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

import bnr_banks
import combined as c
import completion
import efx_banks
import embedded
import menu_bank
import mission_storage
import module_link
import overlay_files
import overlay_link
import shared_title
import startup

sys.path.insert(0, str(c.ROOT / "regional"))
import english
import english_data
import english_main
import english_overlays
import english_sdk
import mission_matches
import regional
import verify
from data_carryover import read_pair
from match_overlay_data import assemble_object, parts_of
from overlay_inventory import Disc, image_path


LEGACY = {"OBJ_SCEN_0000", "OBJ_SCEN_0390", "OBJ_SCEN_0560", "OBJ_SCEN_05C0"}
MAIN = "MAIN"
INIT = "BIN/INIT.OVL"
TITLE = "BIN/TITLE.OVL"
LOAD_EXPRESSIONS = c.LOAD_EXPRESSIONS | {
    "_SN_OVL_tcache_org": "D_8011FA4C + 0x2286c",
    "_SN_OVL_title_org": "_SN_OVL_tcache_org + 0x97fc",
    "_SN_OVL_tcache_size": "ALIGN(_SN_OVL_title_org - _SN_OVL_tcache_org, 0x800)",
    "sf2_static_chunk_start": "_SN_OVL_title_org + 0xcf38",
}

# Only whole declarations can supply imports from blocked parent objects.
# In English TITLE the empty suffix is inside the tally string range.
FRAGMENTS = {
    "MainData_8011BD98": [("D_8011BD98", "__heapbase"), ("D_8011CE58", "D_8011CE98"),
                          ("D_8011CE98", "D_8011CEB8"), ("D_8011CEB8", "D_8011CF9C"), ("D_8011CFBC", None)],
    "MainRdata_8010A4A0": [("D_8010A4A0", "D_8010A4D0"), ("D_8010A4D0", None)],
    "MainRdata_8010BD78": [("D_8010BD78", "jtbl_8010BD7C")],
    "MainRdata_8010C060": [("D_8010C060", "jtbl_8010C064")],
    "MainDataCASLists": [("gCASAnimSeqList", "gCASFuncList")],
    "InitRdata_00000": [("D_80158878", "D_80158954"), ("D_80158A00", None)],
    "InitData_0FEF8": [("gLevelOverlays", "LoadLevFileBlock"), ("LoadLevFileBlock", "mBorderPaletteColors"),
                       ("mBorderPaletteColors", None)],
    "MovieRdata_00008": [("D_80142158", "D_80142200"), ("D_801422CC", None)],
    "MenuRdata_00008": [("D_80142158", "D_80142284"), ("D_80142284", "D_801423F0"),
                        ("D_801423F0", "D_80142400"), ("D_80142460", "D_80142468"),
                        ("D_801424E4", "D_80142510"), ("D_8014255C", "D_80142588")],
    "MenuData_08AE0": [("mMenuWindow", "mMainMenuEntries"), ("mOptionMenuEntries", "mControllerMenuEntries"),
                       ("mControllerMenuEntries", "mMenuModes"), ("D_8014AFFC", "D_8014B03C"),
                       ("mMenuCheatKeys", "strbufPtr"), ("strbufPtr", None)],
    "TitleRdata_00008": [("D_8014B958", "D_8014BD98"), ("D_8014BF80", "D_8014BFC0"),
                         ("D_8014BF04", "D_8014BF20"), ("D_8014BFD4", "D_8014C078"),
                         ("D_8014C09C", "D_8014C0C4"), ("D_8014C0C4", "D_8014C0D0")],
}


def bank(row):
    return row.get("target_file", MAIN)


def code_size(row):
    if row["name"] == english.PARTICLE:
        return row["size"] - (english.SLOT[1] - english.SLOT[0])
    if bank(row).startswith("BNR/"):
        return sum(hi - lo for lo, hi in mission_matches.allocation(row))
    return row["size"]


def layout(build, inventory):
    manifest = regional.load_json(regional.manifest_path(build))
    if (manifest["version"] != build["version"]
            or manifest["target_executable_sha256"] != build["executable_sha256"]):
        raise ValueError("Wrong English PAL manifest")
    main, _, tracked = english_main.layout(build)
    tracked = [r for r in tracked if r["section"] != "script"]
    pins = {r["name"]: r["target_sha256"] for r in tracked}
    data = []
    for obj in main:
        parts = [dict(p, target_sha256=pins[p["unit"]]) for p in parts_of(obj)]
        data.append(dict(obj, parts=parts) if "parts" in obj else
                    dict(obj, target_sha256=parts[0]["target_sha256"]))
    extra, gaps = english_overlays.layout(build, inventory)
    rows = manifest["functions"] + mission_matches.full_rows(build, inventory) + extra
    code = [r for r in rows if "section" not in r]
    movie, frames, tail = english_data.layout(build, inventory)
    for row in rows:
        if "section" not in row:
            continue
        tracked.append(dict(row, address=int(row["address"], 16) if isinstance(row["address"], str)
                            else row["address"]))
        if row["name"] == "movieFrameLimits":
            if row["target_sha256"] != frames["sha256"]:
                raise ValueError("Wrong MOVIE frame limits")
            data.append(dict(movie, target_file=english_data.FILE))
            tracked.append(dict(tail, address=int(movie["address"], 16) + frames["size"]))
        elif "owner" not in row:
            data.append(row)
    names = [r["name"] for r in code + data]
    if len(names) != len(set(names)) or not LEGACY <= set(names):
        raise ValueError("Duplicate owner or missing legacy scenery")
    return code, data, gaps, tracked


def origins(code):
    bases = {MAIN: 0x80010000 - 0x800}
    for row in code:
        if bank(row) != MAIN:
            base = int(row["address"], 16) - int(row["target_file_offset"], 16)
            if bases.setdefault(bank(row), base) != base:
                raise ValueError(f"Inconsistent load base: {bank(row)}")
    return bases


def code_parts(row, obj, image, base, tables):
    parts = {".text": row}
    if "rdata_address" in row:
        sections = c.read_elf(obj)["sections"]
        section, = [s for s in sections if s["name"] == ".rodata"]
        offset = int(row["rdata_address"], 16) - base
        # Only the manifest hash can distinguish the table from assembler fill.
        sizes = [n for n in range(section["size"], max(0, section["size"] - 16), -4)
                 if offset >= 0 and len(image) >= offset + n
                 and c.digest(image[offset:offset + n]) == row["rdata_sha256"]]
        if len(sizes) != 1 or sizes[0] != row.get("rdata_size", sizes[0]):
            raise ValueError(f"Unverified compiler table: {row['name']}")
        parts[".rodata"] = dict(address=row["rdata_address"], size=sizes[0],
                                target_sha256=row["rdata_sha256"])
        # An individual match can include zero fill belonging to the next
        # declaration. Use the shorter pin only for a complete pointer table.
        table = tables.get((bank(row), base + offset))
        if table and table["size"] < sizes[0]:
            size = table["size"]
            entries = [(pos, info & 255) for s in sections if s["name"] == ".rel.rodata"
                       for pos, info in struct.iter_unpack("<II", s["data"])]
            if (sorted(entries) == [(pos, 2) for pos in range(0, size, 4)]
                    and c.digest(image[offset:offset + size]) == table["target_sha256"]):
                c.text_overrun(section["data"], size)
                parts[".rodata"].update(size=size, target_sha256=table["target_sha256"])
    return parts


def select(local, support, targets):
    candidates = local + support
    owners, duplicates, conflicts, aliases, missing = c.resolve(candidates)
    if duplicates:
        raise ValueError(f"Duplicate definitions: {duplicates}")
    movie = {u.name: u for u in support if targets.get(u.name) == english_data.FILE}
    if movie:
        for u in local:
            for symbol in u.references:
                dest = aliases.get(symbol, symbol)
                if dest in owners and owners[dest][0] in movie:
                    owner = movie[owners[dest][0]]
                    if targets[u.name] != TITLE or not shared_title.allowed("TITLE", "MOVIE", u.name, dest, owner):
                        raise ValueError(f"Unverified MOVIE import: {u.name} -> {dest}")
    if any(targets[u.name] == INIT for u in local):
        selected, aliases = c.joint_group([u for u in local if targets[u.name] == MAIN],
                                          [u for u in local if targets[u.name] == INIT])
    else:
        selected = c.select_group(candidates, owners, conflicts, aliases, missing)
    names = {u.name for u in local}
    roots = [u for u in selected if u.name in names]
    group = embedded.support_closure(roots, selected, owners, aliases)
    if c.layout_overlaps(group):
        raise ValueError("Overlapping English PAL allocations")
    return roots, group, aliases, conflicts, missing


def driver_storage(uses, archives):
    light, = uses["GsLIGHTWSMATRIX"]
    draw, = uses["GsDRAWENV"]
    scratch = light + 32
    gpu = archives["LIBGPU.LIB"]["SYS"]
    if (scratch + 336 + 6144 + 32 + 36 != draw or gpu.sections[0xF006].bss != 336
            or gpu.sections[0xF006].data):
        raise ValueError("Unexpected PAL GPU storage")
    uses["gpuScratch"].add(scratch)
    uses["_que"].add(scratch + 336)
    first, = uses["syncResult"]
    if uses["readyResult"] != {first + 8} or uses["endResult"] != {first + 16}:
        raise ValueError("Unexpected PAL CD result buffers")
    for i, name in enumerate(("cdWaitStart", "cdWaitLimit", "cdWaitCount")):
        uses[name].add(first + 24 + 4 * i)


def graphics_storage(uses, lib, archives):
    world, = uses["D_8013CC50"]
    draw, = uses["GsDRAWENV"]
    packet, = uses["GsOUT_PACKET_P"]
    common = c.graphics_commons((lib / "LIBGS.LIB").read_bytes(), archives["LIBGS.LIB"], world, draw, packet)
    common["gsClearState"] = common["GsORGOFSX"] - 32
    common["isoDirectoryCache"] = common["GsCLIP3near"] + 4
    if (uses["GsLIGHTWSMATRIX"] != {world + 64} or uses["cameraDefaultParameters"] != {world - 32}
            or uses["gAMEGroups"] != {common["isoDirectoryCache"] + 9216}):
        raise ValueError("Unexpected PAL graphics or ISO storage")
    for name, address in common.items():
        if uses[name] and uses[name] != {address}:
            raise ValueError(f"Conflicting PAL library storage: {name}")
        uses[name].add(address)


def peripheral_storage(uses, lib, archives, end):
    channels, = uses["gChannelStatus"]
    first = channels + 0x6D0
    if uses["gAutoFreeState"] != {first + 0xC8} or uses["syncResult"] != {first + 128}:
        raise ValueError("Unexpected PAL streaming pool")
    cd = (lib / "LIBCD.LIB").read_bytes()
    names = ("StFunc1", "StFunc2", "StEmu_Addr", "StCdIntrFlag", "CChannel", "StCHANNEL",
             "Stframe_no", "StRgb24", "StEndFrame", "StSTART_FLAG", "StEmu_Idx", "Stsector_offset",
             "StFinalSector", "StRingBase", "StRingAddr", "StRingIdx1", "StRingIdx2", "StRingIdx3",
             "StRingSize", "StStartFrame")
    for module, indices in (("C_005", range(2)), ("CDROM", range(2, 20))):
        layout = {names[i]: (first + 4 * i, 2 if names[i] == "Stsector_offset" else 4) for i in indices}
        for name, address in c.common_bindings(cd, archives["LIBCD.LIB"][module].xdefs, layout).items():
            uses[name].add(address)
    stack, = uses["DSTACK"]
    pool, = uses["gSRAMFreeNodeStorage"]
    if stack + 128 + 624 not in uses["HWD0"] or pool + 17 * 24 + 152 != end:
        raise ValueError("Unexpected PAL controller or sound pool")
    request = end - 68
    for archive, module, layout in (
            ("LIBCD.LIB", "BIOS", {"StMode": (first + 176, 4)}),
            ("LIBSPU.LIB", "SPU", {"_spu_RQ": (request, 20)}),
            ("LIBPAD.LIB", "WAITRC2", {"_waitTime": (request - 24, 4), "_startTime": (request - 20, 4)})):
        for name, address in c.common_bindings((lib / archive).read_bytes(), archives[archive][module].xdefs,
                                               layout).items():
            uses[name].add(address)
    for name, address in (("streamInterruptState", first - 16), ("streamReadyState", first + 180),
                          ("padInterrupts", first + 80), ("padCommandState", first + 112),
                          ("padPortState", stack + 128), ("gtePatchState", request + 20),
                          ("firstFileState", request - 84), ("GlobalCallback", request - 36)):
        uses[name].add(address)


def title_strings(uses):
    strings, = uses["mStrings"]
    player, = uses["mMpMainHStrings"]
    player -= 44 * 4
    if (player + (44 + 20) * 4 != strings
            or uses["mMpPlayerHStrings"] != {player, strings + 0x108}):
        raise ValueError("Unexpected TITLE help and player name strings")
    uses["mMpPlayerHStrings"].remove(strings + 0x108)
    uses["playerNameString"].add(strings + 0x108)


def movie_storage(uses, expected=english_sdk.MOVIE_BASE + english_sdk.BIAS):
    sections = c.movie_sdk.SECTIONS
    state, = uses["mcState"]
    base = state - 48 - sections["LIBMCRD"][".bss"]
    if (base != expected or uses["mcRetries"] != {state - 48}
            or uses["mcChannel"] != {state + 16}
            or uses["cardPatchReturn"] != {base + sections["PATCH"][".bss"]}):
        raise ValueError("Unexpected PAL MOVIE card storage")
    uses["mcSyncCommand"].add(state - 16)
    uses["mcSyncResult"].add(state - 12)
    uses["cardEvents"].add(base + sections["BIOS"][".bss"])
    uses["cardUserState"].add(base + sections["USERFUNC"][".bss"])


def loader_symbols(resident, bases, bounds, exe):
    by_name = {u.name: u for u in resident}
    cache, title, init = bounds[MAIN][1], bases[TITLE], bases[INIT]
    if (cache != bases[english_data.FILE] or cache != bases["BIN/MENU.OVL"]
            or bounds[TITLE][1] != init or not cache < title < init):
        raise ValueError("Unexpected PAL loader boundaries")
    # The transfer rounds up to a CD sector; TITLE starts four bytes before its end.
    values = {"_SN_OVL_tcache_org": cache, "sf2_texture_cache_base": cache,
              "_SN_OVL_title_org": title, "_SN_OVL_tcache_size": (title - cache + 2047) & ~2047,
              "D_8014A150": cache + 0x8000, "sf2_static_chunk_start": init,
              "sf2_change_overlay_destination": init}
    values.update(c.archive_origins(exe, bases[MAIN], bounds[INIT][1]))
    text, length, _ = by_name["UpdateScenery"].parts[".text"]
    start, end = text + length, by_name["gCASDat"].definitions["gCASDat"]
    archive, = [r for r in c.config("main_code_exclusions")["ranges"] if r["size"] == 169580]
    if (end - start != archive["size"]
            or c.digest(exe[start - bases[MAIN]:end - bases[MAIN]]) != archive["sha256"]):
        raise ValueError("Unexpected PAL animation archive")
    size = bounds[INIT][1] - init
    values["D_800C33F0"] = start
    init_values = {"D_00011B90": size}
    for symbol, address in (values | init_values).items():
        if {u.references[symbol] for u in resident if symbol in u.references} != {address}:
            raise ValueError(f"Unexpected PAL loader reference: {symbol}")
    by_name["runtime"].definitions.update(values)
    by_name["init_runtime"].definitions.update(init_values)
    by_name["runtime"].references["gCASDat"] = end


def bind_reference(user, old, name, address):
    if user.references.get(old) != address or name in user.references:
        raise ValueError(f"Unexpected PAL reference: {user.name} -> {old}")
    c.rename_symbols(user.path, {old: name})
    user.references[name] = user.references.pop(old)


ASSEMBLY_ENTRIES = {
    "DecDCTvlc3": {"ref_800C1EAC": "\tbltz\t$t0, .LDecDCTvlc3_1EE8"},
    "EGSDisplaySortSector": {"ref_8001DA84": "\tbgez\t$t7, .LEGSDisplaySortSector_F150",
                             "ref_8001E6AC": "\tbltz\t$t7, .LEGSDisplaySortSector_F150"},
    # The two bone queries pass the seven zero words after the return to GsSetFlatLight.
    "EGSDisplayPointColor": {"ref_8001BDEC": "\tnop\n" * 7 + "\t.end\tEGSDisplayPointColor"},
}


def assembly_entries(row, out):
    from match_shared import ASM_FLAGS
    source = (c.ROOT / row["source_path"]).read_text(encoding="utf-8")
    if row.get("localized_asm"):
        import localized
        source, _ = localized.symbolic_assembly(source, row["localized_asm"])
    elif row.get("english_asm"):
        source, _ = english.symbolic_assembly(source)
    entries = ASSEMBLY_ENTRIES[row["name"]]
    for label, anchor in entries.items():
        if source.count(anchor) != 1:
            raise ValueError(f"Unexpected assembly entry: {label}")
        source = source.replace(anchor, f".globl {label}\n{label}:\n{anchor}")
    obj = out / (row["name"] + ".o")
    subprocess.run(["mipsel-linux-gnu-as", *ASM_FLAGS, "-o", obj, "-"], input=source.encode(), check=True)
    offsets = {s["name"]: s["value"] for s in c.read_elf(obj)["symbols"] if s["name"] in entries}
    if offsets != {label: int(label[4:], 16) - int(row["us_address"], 16) for label in entries}:
        raise ValueError(f"Assembly entry moved: {row['name']}")
    return obj


def storage(out, file, bounds, users, lib, archives, startup_fields, movie_origin):
    """Retain only compiled storage with a unique PAL relocation witness."""
    stem = "runtime" if file == MAIN else Path(file).stem.lower() + "_runtime"
    obj = out / (stem + ".o")
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-ffreestanding",
                    "-g0", "-fno-common", "-fdata-sections", "-Iinclude", "-DSF_ENGLISH_PAL", "-c",
                    f"link/{stem}.c", "-o", verify.rel(obj)], cwd=c.ROOT, check=True)
    uses = defaultdict(set)
    for unit in users:
        for name, address in unit.references.items():
            uses[name].add(address)
    if file == MAIN:
        uses["snSavedReturn"].add(startup_fields["snSavedReturn"])
        driver_storage(uses, archives)
        graphics_storage(uses, lib, archives)
        peripheral_storage(uses, lib, archives, bounds[1])
        queue, = uses["mMovementTeleportRequestList"]
        if uses["gWeaponInfo"] != {queue - 0x4C8, queue - 0x4B8}:
            raise ValueError("Unexpected PAL item table views")
        uses["npcItemView"].add(queue - 0x4B8)
        uses["gWeaponInfo"].remove(queue - 0x4B8)
    if file == "BIN/TITLE.OVL":
        title_strings(uses)
    if file == english_data.FILE:
        movie_storage(uses, movie_origin)
    elf = c.read_elf(obj)
    parts, definitions, remove = {}, {}, []
    for i, section in enumerate(elf["sections"]):
        key, size = section["name"], section["size"]
        if not size or key in (".reginfo", ".MIPS.abiflags"):
            continue
        if section["type"] in (4, 9):
            raise ValueError(f"{stem}: unexpected storage relocation")
        if not section["flags"] & 2:
            continue
        if not key.startswith(".bss.") or section["type"] != 8:
            raise ValueError(f"{stem}: not uninitialized storage: {key}")
        owner = key.removeprefix(".bss.")
        symbols = [s for s in elf["symbols"] if s["section"] == i and s["binding"]]
        if not any(s["name"] == owner and s["value"] == 0 and s["size"] == size for s in symbols):
            raise ValueError(f"Missing storage owner: {owner}")
        if len(uses[owner]) != 1 or None in uses[owner]:
            remove.append(key)
            continue
        address, = uses[owner]
        if (not bounds[0] <= address < address + size <= bounds[1]
                or any(s["value"] + s["size"] > size or uses[s["name"]] != {address + s["value"]}
                       for s in symbols)):
            remove.append(key)
            continue
        parts[key] = (address, size, None)
        definitions.update({s["name"]: address + s["value"] for s in symbols})
    unit = c.Unit(stem, obj, parts, definitions, {}, 0)
    if not parts or c.layout_overlaps([unit]):
        raise ValueError(f"{stem}: empty or overlapping storage")
    if remove:
        subprocess.run(["mipsel-linux-gnu-objcopy", *["-R" + key for key in remove],
                        verify.rel(obj)], cwd=c.ROOT, check=True)
    return unit


def sdk_objects(build, out, resident, movie, base, lib, archives):
    sdk = regional.sdk_manifest(build)
    routines = c.library_routines(lib)
    tags = {}
    for _, row, _, prefix, routine in c.sdk_tags.tagged_modules(c.load_manifest()["functions"]):
        key = row["library"], row["module"], row["symbol"]
        if routines[key] != routine:
            raise ValueError(f"Different tagged SDK routine: {key}")
        tags[row["name"]] = prefix
    offset = c.normal_table_offset(lib, resident)
    definitions = {name: address for u in resident for name, address in u.definitions.items()}
    definitions.update(GsWSMATRIX=definitions["D_8013CC50"], GsIDMATRIX2=definitions["cameraDefaultParameters"])
    definitions.update({r["name"]: int(r["address"], 16) for r in sdk["functions"]})
    fields = defaultdict(dict)
    for archive, name, symbol, displacement, length in (
            ("LIBGTE.LIB", "MTX_006", "D_801178A8", 0, 784),
            ("LIBGTE.LIB", "MSC00", "gPanTable", 736, 16),
            ("LIBC.LIB", "SPRINTF", "D_80117898", 0, 16),
            ("LIBETC.LIB", "VSYNC", "D_80117D70", 16, 24),
            ("LIBETC.LIB", "INTR_VB", "gRevRamUse", 40, 48),
            ("LIBETC.LIB", "INTR_DMA", "gRevRamUse", 88, 48),
            ("LIBETC.LIB", "VMODE", "sf_video_mode_word", 0, 16),
            ("LIBGPU.LIB", "SYS", "GEnv", 0, 296),
            ("LIBGPU.LIB", "BREAK", "D_8011CFBC", 0, 32),
            ("LIBCD.LIB", "CDREAD", "D_8011CF48", 0, 64),
            ("LIBCD.LIB", "EVENT", "CD_cbread", 0, 16),
            ("LIBCD.LIB", "ISO9660", "D_8011CF88", 0, 16),
            ("LIBCD.LIB", "C_011", "D_8011CFEC", 0, 80),
            ("LIBCD.LIB", "C_003", "debug_cause", 24, 16),
            ("LIBAPI.LIB", "COUNTER", "palCounterRegisters", 0, 32),
            ("LIBPAD.LIB", "PADMAIN", "_padFuncNextPort", 0, 120),
            ("LIBPAD.LIB", "PADPORTD", "D_8011CE98", 0, 16),
            ("LIBSPU.LIB", "SPU", "_spu_RXX", 0, 96),
            ("LIBSPU.LIB", "S_M", "D_8011EC54", 0, 16),
            ("LIBSPU.LIB", "S_INI", "_spu_EVdma", 0, 52),
            ("LIBSPU.LIB", "S_INI", "_spu_voice_centerNote", 0, 52),
            ("LIBSPU.LIB", "S_INI", "_spu_isCalled", 0, 16),
            ("LIBCD.LIB", "SYS", "D_8011CEB8", 0, 128),
            ("LIBCD.LIB", "BIOS", "CD_intstr", 32, 540),
            ("LIBCD.LIB", "BIOS", "CD_intstr", 596, 32)):
        module = archives[archive][name]
        owner, = [u for u in resident if symbol in u.definitions]
        fields[archive, name].update(c.sdk_data_refs(module, owner, symbol, displacement, length))
    etc = archives["LIBETC.LIB"]
    for archive, name, ranges in (
            ("LIBETC.LIB", "VSYNC", [("D_8010BA6C", 16)]),
            ("LIBETC.LIB", "INTR", [("D_8010BA7C", 52), ("D_8010BAB0", 56), ("D_8010BAE8", 4)]),
            ("LIBETC.LIB", "INTR_DMA", [("D_8010BE84", 44), ("D_8010BEB0", 4)]),
            ("LIBGS.LIB", "GS_108", [("D_8010BA1C", 32)]),
            ("LIBGS.LIB", "2D_COM1", [("D_8010BE54", 44), ("D_8010BE80", 4)]),
            ("LIBCD.LIB", "CDREAD", [("D_8010BB3C", 68), ("D_8010BB80", 12)]),
            ("LIBCD.LIB", "EVENT", [("D_8010BB0C", 24), ("D_8010BB24", 8)]),
            ("LIBCD.LIB", "C_011", [("D_8010BE34", 24), ("D_8010BE4C", 8)]),
            ("LIBSPU.LIB", "SPU", [("D_8010C194", 72), ("D_8010C1DC", 8)]),
            ("LIBCD.LIB", "ISO9660", [("D_8010BB8C", 492), ("D_8010BD78", 4)])):
        fields[archive, name].update(c.diagnostic_refs(name, archives[archive][name].sections, resident, ranges))
    intr, = [r for r in sdk["functions"] if r["name"] == "SetIntrMask"]
    intr_labels = c.interrupt_refs(etc, resident, intr, fields["LIBETC.LIB", "INTR"], regional=True)
    gpu = archives["LIBGPU.LIB"]["SYS"]
    gpu_refs = fields["LIBGPU.LIB", "SYS"]
    gpu_labels = c.gpu_refs(gpu, resident, sdk["functions"], definitions, gpu_refs, regional=True)
    c.common_bindings((lib / "LIBGPU.LIB").read_bytes(), gpu.xdefs, {"_que": (definitions["_que"], 6144)})
    for archive, name, symbol, size, offsets in (
            ("LIBGPU.LIB", "SYS", "gpuScratch", 336, (0, 40, 72)),
            ("LIBGS.LIB", "GS_001", "gsClearState", 32, (0,)),
            ("LIBCD.LIB", "C_011", "streamInterruptState", 16, (0,)),
            ("LIBCD.LIB", "C_004", "streamReadyState", 16, (0, 4)),
            ("LIBPAD.LIB", "PADMAIN", "padInterrupts", 32, (0, 4, 16, 20)),
            ("LIBPAD.LIB", "PADCMD", "padCommandState", 16, (0,)),
            ("LIBPAD.LIB", "PADPORTD", "padPortState", 624, (0, 72, 144)),
            ("LIBGTE.LIB", "PATCHGTE", "gtePatchState", 16, (0,)),
            ("LIBAPI.LIB", "FIRST", "firstFileState", 48, (0, 8)),
            ("LIBCD.LIB", "ISO9660", "isoDirectoryCache", 9216,
             (0, 1, 2, 4, 8, 1500, 1536, 1540, 1544, 1548, 7168, 9216))):
        sections = archives[archive][name].sections
        if sections[0xF006].bss != size or sections[0xF006].data:
            raise ValueError(f"Unexpected {name} BSS")
        original = sum(len(sections[k].data) for k in (0xF001, 0xF002, 0xF003))
        for pos in offsets:
            expr = ("secbase", 0xF006)
            if pos:
                expr = (("op", 44), ("const", pos), expr)
            fields[archive, name][expr] = (symbol, pos, original + pos)
    fields["LIBGS.LIB", "GS_001"][(("op", 44), ("const", 504), ("secbase", 0xF002))] = (
        "GsInitGraph2", 104, 504)
    cd = archives["LIBCD.LIB"]
    cdread = c.cdread_prefix(cd["CDREAD"], cd["EVENT"], definitions, fields["LIBCD.LIB", "CDREAD"])
    if definitions["D_8010BD38"] != definitions["D_8010BB8C"] + 428:
        raise ValueError("Unexpected ISO directory string")
    fields["LIBCD.LIB", "ISO9660"][(("op", 44), ("const", 430), ("secbase", 0xF001))] = (
        "D_8010BD38", 2, len(cd["ISO9660"].sections[0xF002].data) + 430)
    fields["LIBCD.LIB", "BIOS"].update(c.bios_refs(archives["LIBCD.LIB"]["BIOS"], resident, definitions))
    ds_ready = c.peripheral_refs(lib, archives, definitions, fields, routines, regional=True)
    switch_owner, = [u for u in resident if u.name == "MainRdata_8010C108"]
    exports, pending = [], []
    # StUnSetRing uses the DSCB name for MAIN's identical card callback.
    main_rows = sorted(sdk["functions"], key=lambda r: r["name"] == "StUnSetRing")
    for i, row in enumerate(main_rows):
        name = row["name"]
        routine = routines.get((row["library"], row["module"], name))
        if name == "LIBPAD_PADIF_text":
            asm = c.padif_assembly(row, archives["LIBPAD.LIB"]["PADIF"], resident, definitions, regional=True)
            if not asm:
                raise ValueError("Unsupported PAL PADIF relocations")
            exports.append((i, row, None, asm))
            continue
        if name == "LIBCD_CDREAD_private" and row["symbol"] == ".text.prefix":
            routine = cdread
            row = dict(row, symbol=name)
        elif row["module"] == "CDREAD" and routine:
            if routine[3] != cd["CDREAD"].xdefs:
                raise ValueError("Inconsistent CDREAD exports")
            routine = (*routine[:3], cdread[3])
        if name != row["symbol"] or not routine or len(routine[0]) != row["size"]:
            pending.append(name)
            continue
        key = row["library"], row["module"]
        refs, labels = fields.get(key, {}), {}
        if name == "sprintf":
            refs, labels = c.sdk_switch(row, archives[key[0]][key[1]], resident, definitions, refs,
                                        ("jtbl_8010B744", 40, 180, 224), regional=True)
        if name == "Gssub_make_matrix":
            refs, labels = c.sdk_switch(row, archives[key[0]][key[1]], resident, definitions, refs,
                                        ("jtbl_8010B68C", 0, 140, 144), regional=True)
        if name == "PadInfoAct":
            refs, labels = c.sdk_switch(row, archives[key[0]][key[1]], resident, definitions, refs,
                                        ("jtbl_8010BAEC", 0, 20, 32), regional=True)
        if name in ("_spu_note2pitch", "SpuSetCommonAttr", "SpuSetVoiceAttr"):
            refs, labels = c.spu_relocations(row, archives[key[0]][key[1]], None, regional_owner=switch_owner)
        if name == "SetIntrMask":
            labels = intr_labels
        if name == "SetDrawEnv":
            labels = gpu_labels
        if name in ("SetDrawEnv", "GsSetFlatLight", "Gssub_make_matrix", "GsInitGraph", "GsInitGraph2", "GsInit3D",
                    "StSetStream", "StSetRing", "setRC2wait", "chkRC2wait", "_spu_init"):
            code, patches, imports, symbols = routine
            common = {i: n for i, (n, sec, off) in symbols.items() if sec == 0xF006 and off is None and n in definitions}
            if imports.keys() & common.keys():
                raise ValueError("Conflicting SDK common and external symbols")
            routine = code, patches, imports | common, symbols
        end = None
        if key in (("LIBGPU.LIB", "SYS"), ("LIBPAD.LIB", "PADCMD")):
            end = len(archives[key[0]][key[1]].sections[0xF002].data)
        translate = routine[1] or name in tags
        asm = c.sdk_assembly(name, routine, definitions, offset, refs, labels, end) if translate else None
        if name == "MemCardCallback" and asm:
            code, patches, imports, symbols = ds_ready
            index, = [i for i, (n, _, _) in symbols.items() if n == "GlobalCallback"]
            if ("DsReadyCallback", 0xF002, 20) not in symbols.values() or index in imports:
                raise ValueError("Unexpected DSCB callback binding")
            ds = c.sdk_assembly("DsReadyCallback", (code, patches, imports | {index: "GlobalCallback"}, symbols),
                                definitions)
            if not ds or (ds[0].replace("DsReadyCallback", name), ds[1]) != asm:
                raise ValueError("Inconsistent PAL ready callback")
            definitions["DsReadyCallback"] = definitions[name]
        if translate and not asm:
            pending.append(name)
            continue
        exports.append((i, row, routine[0], asm))

    def assemble(export):
        i, row, code, asm = export
        if asm:
            return row, c.translated_export(out, i, row, asm, tags.get(row["name"]))
        return row, c.plain_export(out, i, row, code)

    with ThreadPoolExecutor(verify.JOBS) as pool:
        units = list(pool.map(assemble, exports))
    pins = [dict(r, address=hex(base + int(r["target_file_offset"], 16)),
                 target_file=english_data.FILE) for r in sdk["movie"]]
    shift = base + english_sdk.shifts(build)[4] - c.movie_sdk.BASE
    providers = resident + [u for _, u in units] + movie
    linked, blocked = c.movie_exports(out, lib, routines, providers, regional_rows=pins,
                                      shift=shift, first_index=len(main_rows))
    movie_rows = {r["symbol"]: r for r in pins}
    pending.extend("MovieSDK_" + n for n in blocked)
    # MAIN has its own MemCardCallback, shared with DsReadyCallback. Keep the
    # MOVIE definition and every reference to it local to this bank.
    old, new = "MemCardCallback", "MovieSDK_MemCardCallback"
    for unit in movie + linked:
        if old in unit.references:
            if unit.references[old] != int(movie_rows[old]["address"], 16):
                raise ValueError("Wrong MOVIE card callback")
            c.rename_symbols(unit.path, {old: new})
            unit.references[new] = unit.references.pop(old)
    for unit in linked:
        row = movie_rows[unit.name]
        if unit.name == old:
            c.rename_symbols(unit.path, {old: new}, defined=True)
            unit.definitions[new] = unit.definitions.pop(old)
            unit.name = new
        units.append((dict(row, name=unit.name), unit))
    return units, pending


def covered_data(tracked, linked, targets, files, bases):
    spans = defaultdict(list)
    for unit in linked:
        for key, (start, size, digest) in unit.parts.items():
            if digest and key != ".text":
                spans[targets[unit.name]].append((start, start + size, "data"))
    names = set()
    for file, ranges in spans.items():
        plan = [dict(name=r["name"], address=r["address"], size=r["size"], kind="data",
                     target_sha256=r["target_sha256"], recovered=True) for r in tracked if bank(r) == file]
        if plan:
            names.update(completion.covered(plan, ranges, files[file], bases[file]))
    return {r["name"]: r["size"] for r in tracked if r["name"] in names}


def level_witnesses(paths, placements, files):
    dispatch = shared_title.dispatch_banks
    missions = {(disc, fog): file for (disc, fog, _), (file, _, _) in placements.items()
                if file.startswith("MISSION/")}
    levels = {}
    for number, path in enumerate(paths, 1):
        disc = Disc(path)
        try:
            for row in disc.inventory():
                fog = row["path"].upper()
                file = missions.get((number, fog))
                if not file:
                    continue
                dlf = dispatch._member(disc.read(row["lba"], row["size"]), "DLF.RFF")
                end, = struct.unpack_from("<I", dlf)
                world, ovl, size = struct.unpack_from("<I4xII", dlf, 12)
                if (not 0xB8 <= ovl < ovl + size <= world < end <= len(dlf)
                        or dlf[ovl:ovl + size] != files[file][:size] or fog in levels):
                    raise ValueError(f"Unexpected PAL level image: {fog}")
                _, placed, _ = dispatch._world(dlf[world:end])
                levels[fog] = dict(disc=number, fog=fog, bank=Path(file).stem, players=placed.count(0),
                                   class79=placed.count(79))
        finally:
            disc.f.close()
    if len(levels) != 43 or len(missions) != len(levels):
        raise ValueError("Incomplete PAL level inventory")
    return levels


def level_callbacks(original, units, tags, image, base, main, witnesses):
    init = [u for u in units if tags[u.name] == "INIT"]
    table, = [u.definitions["gLevelOverlays"] for u in init if "gLevelOverlays" in u.definitions]
    names, = [u.definitions["gLevelNames"] for u in units if "gLevelNames" in u.definitions]
    missions = {tag: (None, None, [u for u in units if tags[u.name] == tag]) for tag in overlay_link.BANKS[1:]}
    levels = []
    for i in range(43):
        tag = shared_title.dispatch_banks._name((init, [image], base), table, i)
        address, = struct.unpack_from("<I", image, 220 + i * 4)
        owner, = [u.name for u in missions[tag][2] if u.parts.get(".text", (None,))[0] == address]
        fog = "FOG/" + shared_title.dispatch_banks._name(main, names, i) + ".FOG"
        witness = witnesses.pop(fog)
        if witness["bank"] != tag or witness["players"] != (1 if i < 23 else 2):
            raise ValueError(f"Invalid PAL level selection: {fog}")
        levels.append(dict(witness, level=i, init=owner))
    return shared_title.level_table(original, levels, missions, base=base), levels


def efx_inputs(out, shared, levels, banks, inputs, shift):
    report, retail, (source,) = banks[efx_banks.MODULE]
    sites = {(s["disc"], s["fog"]) for s in report["bnr_placements"]}
    main = shared[MAIN]
    init = shared["INIT"]
    dispatch = main["MainDataDispatchFunctions"].definitions["gDispatchFunctions"]
    descriptor = main["MainRdata_80108AF0"].definitions["OBJ_EFX_descriptor"]
    images, base, _, _ = inputs("MainDataDispatchFunctions")
    runtime = main["runtime"]
    counter = shift(0x8011F7D8)
    if (len(sites) != report["placements"] or len(sites) != 12
            or not sites <= {(r["disc"], r["fog"]) for r in levels}
            or retail.base != bnr_banks.BASE or c.digest(retail.images[0]) != report["retail_sha256"]
            or struct.unpack_from("<I", images[0], dispatch - base + 79 * 4)[0] != descriptor
            or runtime.parts.get(".bss.D_8011F70C") != (counter, 4, None)
            or runtime.definitions["gSysInfo"] != shift(0x8012B260)):
        raise ValueError("Invalid PAL EFX dispatch or storage")
    module_link.fnpc.check_dispatch(shared, "OBJ_EFX")
    bnr_banks.verify_call(source, "EFFECTSObjInit", init["EFFECTSObjInit"], retail, extra=(0x234, "EFFECTSObjInit"))
    low = counter & 0xffff
    accesses = [mission_storage.Access(source.name, efx_banks.COUNTER, offset, (hi, op | low))
                for hi, op, offsets in ((0x3C028012, 0x8C420000, (0x108, 0x128, 0x180)),
                                        (0x3C018012, 0xAC220000, (0x138, 0x190)),
                                        (0x3C018012, 0xAC200000, (0x1A8, 0x22C))) for offset in offsets]
    mission_storage.verify_accesses(efx_banks.MODULE, retail.images, retail.base, [source],
                                    {efx_banks.COUNTER: (counter - retail.base, 4)}, accesses)
    for bank in efx_banks.BANKS:
        row = levels[bank.level]
        if ((row["disc"], row["fog"]) != (2, bank.fog) or row["bank"] != bank.name
                or not row["class79"] or (2, bank.fog) not in sites):
            raise ValueError(f"Invalid PAL EFX placement: {bank.name}")
        directory = out / ("OBJ_EFX_" + bank.name)
        directory.mkdir(exist_ok=True)
        obj = directory / "efx.o"
        obj.write_bytes(source.path.read_bytes())
        images, base, _, _ = inputs(bank.export)
        support = {bank.export: (shared[bank.name][bank.export], embedded.Retail(images, base))}
        unit = efx_banks.qualify(replace(source, path=obj), retail.images[0], bank, support, pal_shift=shift)
        bind_reference(unit, "sf2_level_index", "gSysInfo", runtime.definitions["gSysInfo"])
        yield directory, unit, bank


def module_replays(out, path, parts, selected, tags, banks, levels, gp, windows, inputs, shift):
    shared = defaultdict(dict)
    for u in selected:
        shared[tags[u.name]][u.name] = u
    module_link.require_gp(path, gp)
    proofs = {}

    def replay(directory, file, local, domain):
        _, retail, _ = banks[file]
        module_link.pack_resident(path, directory / "fixed.o")
        expected = module_link.link(directory, file, parts, tags, local, domain, windows=windows)
        output = directory / "module.elf"
        module_link.require_gp(output, gp, domain)
        names = {u.name for u in local}
        owners = tags | dict.fromkeys(names, file)
        overlay_files.collect(overlay_files.segments(output.read_bytes()), expected, owners, windows=windows)
        c.verify_sections(output, expected, lambda n: (retail.images, retail.base, None, True)
                          if n in names else inputs(n))
        module_link.verify_symbols(output, selected, local)
        if output.read_bytes()[24:28] != path.read_bytes()[24:28]:
            raise ValueError("Changed PAL entry during module replay")
        return output

    for directory, unit, bank in efx_inputs(out, shared, levels, banks, inputs, shift):
        replay(directory, efx_banks.MODULE, [unit], gp)
        proofs[directory.name] = dict(linked=[unit.name], blocked=[], dependencies=["SHARED"],
                                      gp=gp, level=bank.level, export=bank.export)
    if set(proofs) != {"OBJ_EFX_LABS1", "OBJ_EFX_SLUMS2"}:
        raise ValueError("Incomplete PAL EFX callback proofs")

    for file, (qualify, roots) in module_link.MODULES.items():
        report, retail, units = banks[file]
        directory = out / Path(file).stem
        directory.mkdir(exist_ok=True)
        module_link.fnpc.check_dispatch(shared, Path(file).stem)
        if (retail.base != bnr_banks.BASE or not report["placements"]
                or c.digest(retail.images[0]) != report["retail_sha256"]):
            raise ValueError(f"Invalid PAL module: {file}")
        local = qualify(directory, units, retail.images, retail.base, shared,
                        witnesses=dict(levels=levels, pal_shift=shift), report=report)
        known = {u.name: u for u in units}
        linked = {u.name: u for u in local}
        if (len(linked) != len(local) or not roots <= linked.keys()
                or c.layout_overlaps(local + list(shared[file].values()))
                or any(u.parts != known[n].parts for n, u in linked.items() if ".text" in u.parts)):
            raise ValueError(f"Incorrect PAL module allocations: {file}")
        output = replay(directory, file, local, retail.base)
        if file == module_link.bnr_storage.RAIN:
            owner = linked[module_link.bnr_storage.OWNER]
            start, size, _ = owner.parts[".text"]
            offset = start - retail.base
            embedded.verify_object(c.read_elf(output), retail.images[0][offset:offset + size],
                                   section_name=f".text.{owner.path.stem}")
        proofs[Path(file).stem + "_replay"] = dict(
            linked=sorted(linked.keys() & known.keys()), blocked=[],
            dependencies=["SHARED"], gp=retail.base)
    return proofs


def shared_link(out, groups, targets, parents, files, bases, bounds, gp, executables, witnesses, banks,
                shift, expressions):
    directory = out / "shared"
    directory.mkdir(exist_ok=True)
    full = {"MainDataCASLists", "InitData_0FEF8", "MenuData_08AE0", "MainData_8011BD98"}
    sources = [u for (file, domain), local in groups.items() if not file.startswith("BNR/") and domain == gp
               for u in local if u.name.partition(".")[0] not in full]
    sources.extend(parents[name] for name in sorted(full))
    tags = {u.name: Path(targets[u.name]).stem for u in sources}
    if set(tags.values()) != {"MAIN", "INIT", *overlay_link.WINDOWS}:
        raise ValueError("Unexpected PAL bank inventory")
    table, levels = level_callbacks(parents["InitRdata_00000"], sources, tags, files[INIT], bases[INIT],
                                    (sources, executables, bases[MAIN]), witnesses)
    targets[table.name] = INIT
    tags[table.name] = "INIT"
    sources.append(table)
    units = []
    for i, u in enumerate(sources):
        path = directory / f"j{i}.o"
        path.write_bytes(u.path.read_bytes())
        units.append(replace(u, path=path, references=u.references.copy(), definitions=u.definitions.copy()))
    resident = [u for u in units if tags[u.name] == MAIN]
    c.disambiguate(resident, c.resolve(resident)[2])
    # A label in one overlay can have the same address as code in a different bank.
    for tag in overlay_link.WINDOWS:
        local = [u for u in units if tags[u.name] == tag]
        _, duplicates, conflicts, aliases, _ = c.resolve(local)
        if duplicates or conflicts:
            raise ValueError(f"Ambiguous PAL bank: {tag}")
        for u in local:
            changes = {s: aliases[s] for s in u.references if s in aliases}
            if changes:
                c.rename_symbols(u.path, changes)
                u.references = {changes.get(k, k): v for k, v in u.references.items()}
    menu_bank.qualify_collisions(units, tags)
    shared_title.qualify_wind_fog(units, tags)
    shared_title.qualify_missions(units, tags)
    selected, aliases, rejected = shared_title.select(units, tags)
    imports = bnr_banks.qualify(directory, {k: banks[k] for k in bnr_banks.MODULES},
                                selected, tags, levels, pal_shift=shift)
    names = {u.name for u in selected}
    required = {"SysPostMessage", "SysStopMovie", "MainLoop", "LevelSpecificInit", table.name,
                "MainDataDispatchFunctions", "MainDataSysTables", "__SN_ENTRY_POINT", *shared_title.MISSION_CALLS}
    if rejected or not required <= names:
        raise ValueError(f"Blocked PAL bank cycle: {required - names}; rejected: {rejected[:10]}")
    windows = bases[english_data.FILE], bases[TITLE], bases[INIT]
    status, expected = overlay_link.link(directory, selected, aliases, "closed", tags, windows=windows,
                                         gp=gp, expressions=expressions)
    if status:
        raise ValueError(f"Shared PAL link failed: {directory / 'closed.log'}")

    def inputs(name):
        file = targets[name]
        return (files[file],), bases[file], bounds.get(file), True

    path = directory / "closed.elf"
    c.verify_sections(path, expected, inputs)
    overlay_files.collect(overlay_files.segments(path.read_bytes()), expected, tags, windows=windows)
    startup.verify_entry(path, selected, tags, executables)
    edges = shared_title.verify_exports(path, selected, tags, aliases, gp=gp, expressions=expressions)
    if not imports <= {(e["caller"], e["image"], e["export"]) for e in edges}:
        raise ValueError("Missing PAL module import")
    proofs = module_replays(out, path, expected, selected, tags, banks, levels, gp, windows, inputs, shift)
    proofs["SHARED"] = dict(linked=sorted(names), blocked=sorted(tags.keys() - names),
                            dependencies=[], rejected=rejected)
    return selected, proofs


def run(build, images):
    if build["id"] not in english.BUILDS:
        raise ValueError("Expected an English PAL release")
    link_release(build, images, lambda address: address, "english-link")


def link_release(build, images, shift, destination, validate=None):
    version = build["version"]
    out = Path(os.path.relpath(c.BUILD / destination / version))
    out.mkdir(parents=True, exist_ok=True)
    audit = out / "audit.json"
    audit.unlink(missing_ok=True)
    inventory = regional.overlay_inventory(build)
    paths = [image_path(images, build, d) for d in (1, 2)]
    exe, files, _ = read_pair(paths, build, inventory)
    # read_pair verifies equality but retains only disc one. Startup checks both headers.
    disc = Disc(paths[1])
    try:
        second, = [r for r in disc.inventory() if r["path"].upper() == build["executable"].replace("_0", "_1")]
        executables = exe, disc.read(second["lba"], second["size"])
    finally:
        disc.f.close()
    if executables[1] != exe:
        raise ValueError("Changed executable on disc two")
    code, data, gaps, tracked = layout(build, inventory)
    english_overlays.check_zeros(gaps, files)
    files[MAIN] = exe
    bases = origins(code)
    gp = int(build["startup_gp"], 16)
    bss_start = shift(0x8011F558)
    if validate:
        validate(build, bases, gp, bss_start)
    expressions = LOAD_EXPRESSIONS
    if build["id"] == "pal-g":
        expressions = expressions | {"_SN_OVL_title_org": "_SN_OVL_tcache_org + 0x9800"}
    _, _, _, movie_base, bias = english_sdk.shifts(build)
    for compiler in {r.get("compiler", "gcc-2.7.2-cdk") for r in code}:
        if c.digest((c.ROOT / "local/toolchain" / compiler / "cc1").read_bytes()) != mission_matches.COMPILERS[compiler]:
            raise ValueError(f"Compiler differs: {compiler}")
    rows = {r["name"]: r for r in data + code}
    tables = {(bank(r), r["address"]): r for r in tracked if r["name"].startswith("MainRdataJtbl_")}
    targets = {name: bank(row) for name, row in rows.items()}
    deferred = set(LEGACY)

    def prepare(item):
        i, row = item
        file = bank(row)
        base = bases[file]
        if "section" in row or "parts" in row:
            view = c.DATA_VIEWS.get(row["name"])
            if row["source_path"] == "regional/src/pal_accents.c":
                view = "localized_text_view"
            if build["id"] == "pal-g" and row["name"] == "MainDataPeekXA":
                view = "german_peek_view"
            if row["name"] == "MainData_80116BF0":
                view = "english_vlc_view"
            if row["name"] == "GarageBossPath":
                view = "garage_view"
            title = c.TITLE_VIEWS.get(row["name"])
            if title:
                view = f"title_{title}_view"
            if row["name"] == embedded.SCEN_DATA:
                obj, row = embedded.data_view(out, dict(row, file_offset=row["target_file_offset"]),
                                              base, "scen", 0x11CC, 60, embedded.SCEN_FIELDS)
            elif view:
                obj = out / (view + ".o")
                includes = [] if view == "localized_text_view" else ["-include", row["source_path"]]
                subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                                "-ffreestanding", "-fno-zero-initialized-in-bss", "-DSF_ENGLISH_PAL",
                                "-Iinclude", *includes, "-c", f"link/{view}.c", "-o", obj], check=True)
                if title:
                    _, original = assemble_object(row, out.resolve() / "data")
                    c.verify_title_data(c.read_elf(original), c.read_elf(obj), row["size"])
            else:
                _, obj = assemble_object(row, out.resolve() / "data")
                if row["name"] == "MainRdata_80108AF0":
                    section, = [s["data"] for s in c.read_elf(obj)["sections"] if s["name"] == ".rodata"]
                    fields = c.dispatch_views(section, [m["id"] for m in c.config("bnr_module_scope")["modules"]])
                    obj = out / "dispatch_views.o"
                    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                                    "-include", row["source_path"], "-include", "link/field_view.h",
                                    "-x", "c", "-c", "-", "-o", obj], input=fields.encode(), check=True)
            parts = {".rodata" if p["section"] == "rdata" else "." + p["section"]: p
                     for p in parts_of(row)}
        else:
            obj = verify.compile_object(row)
            if row["name"] in ASSEMBLY_ENTRIES:
                obj = assembly_entries(row, out)
            parts = code_parts(row, obj, files[file], base, tables)
        domain = int(row.get("linker_symbols", {}).get("_gp", hex(gp)), 16)
        module = file.startswith("BNR/")
        if domain != gp and not (module and domain == base == embedded.BNR_BASE):
            raise ValueError(f"Unexpected GP: {row['name']}")
        unit = c.prepare(row, obj, parts, out / f"u{i}.o", base, gp=domain,
                         particle_allocation=(english.PARTICLE_ADDRESS, english.PARTICLE_SHA),
                         pic_size=len(files[file]) if module else 0)
        return file, domain, unit, module and 7 in embedded.relocation_kinds(unit.path)

    groups = defaultdict(list)
    independent = defaultdict(list)
    with ThreadPoolExecutor(verify.JOBS) as pool:
        for file, domain, unit, uses_gp in pool.map(prepare, enumerate(
                r for r in rows.values() if r["name"] not in deferred)):
            file = MAIN if file == INIT else file
            groups[file, domain if uses_gp else gp].append(unit)
            if file.startswith("BNR/") and not uses_gp:
                independent[file].append(unit)

    bounds = {MAIN: (bss_start, bases["BIN/MENU.OVL"])}
    if any(exe[bounds[MAIN][0] - bases[MAIN]:bounds[MAIN][1] - bases[MAIN]]):
        raise ValueError("Nonzero MAIN BSS")
    for file in (INIT, "BIN/MENU.OVL", "BIN/MOVIE.OVL", "BIN/TITLE.OVL"):
        start, stop = gaps[file][-1]
        if stop != len(files[file]):
            raise ValueError(f"Unverified zero suffix: {file}")
        bounds[file] = bases[file] + start, bases[file] + stop
    users = [u for units in groups.values() for u in units]
    scen = "BNR/OBJ_SCEN.BNR"
    mission_storage.verify_accesses(scen, [files[scen]], bases[scen], groups[scen, bases[scen]],
                                    embedded.SCEN_FIELDS, [a for a in embedded.SCEN_ACCESSES if a.owner not in LEGACY])
    by_name = {u.name: u for u in users}
    entry = [r for r in regional.sdk_manifest(build)["functions"] if r["module"] == "SNMAIN"]
    startup_fields = startup.declarations(groups[MAIN, gp], executables, bases[MAIN],
                                          int(entry[0]["address"], 16), pal_shift=shift)
    bind_reference(by_name["iMoscow3DamageDestroyedCallback"], "npcCluelessVisibilityOverride",
                   "npcCombatVisibilityOverride", by_name["NPCGetVisibilityDistance"].references["npcCombatVisibilityOverride"])
    bind_reference(by_name["SetupTerrain"], "terrainLoadMode", "D_8011F634",
                   by_name["TerrainUpdateActivation"].references["D_8011F634"])
    lib = Path(os.environ.get("SF_PSYQ_LIB", c.ROOT / "local/inputs/psyq44/LIB"))
    archives = {name: {m.name: m.obj for m in c.psyq_lib.parse_lib((lib / name).read_bytes())}
                for name in ("LIBGTE.LIB", "LIBC.LIB", "LIBGPU.LIB", "LIBETC.LIB", "LIBCD.LIB", "LIBGS.LIB",
                             "LIBAPI.LIB", "LIBPAD.LIB", "LIBMCRD.LIB", "LIBSPU.LIB")}
    for file, span in bounds.items():
        runtime = storage(out, file, span, users, lib, archives, startup_fields, movie_base + bias)
        targets[runtime.name] = file
        groups[MAIN if file == INIT else file, gp].append(runtime)
    for file in mission_storage.LAYOUTS:
        domain = bases[file] if file.startswith("BNR/") else gp
        local = groups[file, domain]
        runtime, span = mission_storage.build(file, [files[file]], bases[file], local, out, pal_shift=shift)
        start, stop = gaps[file][-1]
        if not bases[file] + start <= span[0] < span[1] <= bases[file] + stop:
            raise ValueError(f"Mission storage outside the verified suffix: {file}")
        bounds[file] = span
        targets[runtime.name] = file
        local.append(runtime)
    resident = groups[MAIN, gp]
    loader_symbols(resident, bases, bounds, exe)
    runtime, = [u for u in resident if u.name == "runtime"]
    runtime.definitions["snConstructorCount"] = startup_fields["snConstructorCount"]
    c.normalize_pickup_queue(resident)
    patch = c.patch_storage(out, resident)
    targets[patch.name] = MAIN
    resident.append(patch)
    c.spu_data(out, resident, archives["LIBSPU.LIB"], regional_row=rows["MainData_8011E444"])
    sdk, pending = sdk_objects(build, out, resident, groups[english_data.FILE, gp], bases[english_data.FILE],
                               lib, archives)
    if pending != [r["name"] for r in entry]:
        raise ValueError(f"Unexpected deferred PAL SDK exports: {pending}")
    definitions = {n: v for u in resident + [u for row, u in sdk if bank(row) == MAIN]
                   for n, v in u.definitions.items()}
    translated = []
    startup.translate(lib, c.library_routines(lib), entry, translated, definitions, resident, executables,
                      bases[MAIN], out, pal_shift=shift, first_index=len(sdk) + len(entry))
    sdk.extend(zip(entry, translated, strict=True))
    for row, unit in sdk:
        targets[unit.name] = bank(row)
        groups[bank(row), gp].append(unit)
        code.append(row)
    menu, = [u for u in groups["BIN/MENU.OVL", gp] if u.name == "menu_runtime"]
    menu_bank.previous_row(by_name["menu_0645C"], items=menu.definitions["menuItems_8014B1F8"])
    cosine, = [u for u in resident if u.name == "rcos"]
    bind_reference(by_name["iFlashMapMarkers"], "rsin", "rcos", cosine.definitions["rcos"])
    results = {}
    covered = {}
    support = []
    movie_support = []
    for file, domain in sorted(groups, key=lambda key: (key[0] != MAIN, key[0] != english_data.FILE)):
        local = groups[file, domain]
        for parent in list(local):
            if parent.name not in FRAGMENTS:
                continue
            local.remove(parent)
            if parent.name == "MenuRdata_00008":
                for tail in c.menu_switch_ends(out, parent, local):
                    local.append(tail)
                    targets[tail.name] = file
            for first, stop in FRAGMENTS[parent.name]:
                fragment = c.independent_data(out, parent, rows[parent.name], first, stop)
                local.append(fragment)
                targets[fragment.name] = targets[parent.name]
            deferred.add(parent.name)
        c.share_constants(local)
        c.disambiguate(local, c.resolve(local)[2])
        imports = support if domain == gp else independent[file] + independent[MAIN]
        if file == TITLE:
            imports = imports + movie_support
        roots, group, aliases, conflicts, missing = select(local, imports, targets)
        label = f"{Path(file).stem}_{domain:x}"
        measured = {u.name for u in roots}

        def inputs(name):
            target = targets[name]
            return (files[target],), bases[target], bounds.get(target), name in measured

        if roots:
            status, expected = c.link(out, group, aliases, label, gp=domain, pack_runs=True,
                                      load_expressions=expressions)
            if status:
                raise ValueError(f"Joint link failed: {out / (label + '.log')}")
            c.verify_sections(out / (label + ".elf"), expected, inputs)
            covered.update(covered_data(tracked, roots, targets, files, bases))
        if file == MAIN:
            support = roots
            independent[MAIN] = [u for u in roots if 7 not in embedded.relocation_kinds(u.path)]
        if file == english_data.FILE:
            movie_support = roots
        results[label] = dict(linked=sorted(measured), dependencies=sorted(
            u.name for u in group if u.name not in measured), conflicts=conflicts, missing=missing,
            blocked=sorted(u.name for u in local if u.name not in measured))
    placements = mission_matches.placements(inventory, version)
    witnesses = level_witnesses(paths, placements, files)
    banks = {}
    for file in (*bnr_banks.IMAGES, efx_banks.MODULE):
        sites = [dict(disc=d, fog=f) for (d, f, _), (target, _, _) in placements.items() if target == file]
        digest, = {whole for target, _, whole in placements.values() if target == file}
        closed = [n for domain in (gp, bases[file]) if (file, domain) in groups
                  for n in results[f"{Path(file).stem}_{domain:x}"]["linked"]]
        report = dict(file=file, bnr_placements=sites, placements=len(sites), retail_sha256=digest,
                      closed_objects=closed)
        units = groups.get((file, gp), []) + groups.get((file, bases[file]), [])
        banks[file] = report, embedded.Retail((files[file],), bases[file]), [u for u in units if u.name in rows]
    selected, proofs = shared_link(out, groups, targets, by_name, files, bases, bounds, gp,
                                   executables, witnesses, banks, shift, expressions)
    results.update(proofs)
    covered.update(covered_data(tracked, selected, targets, files, bases))
    linked = {name for group in results.values() for name in group["linked"]}
    deferred -= linked
    remaining = {r["name"] for r in code} - linked
    if remaining != LEGACY or linked & LEGACY or set(covered) != {r["name"] for r in tracked}:
        raise ValueError(f"Incomplete PAL linkage: functions {remaining ^ LEGACY}, "
                         f"data {set(covered) ^ {r['name'] for r in tracked}}")
    totals = {}
    for scope in (MAIN, "overlays"):
        functions = [r for r in code if r["name"] in linked and (bank(r) == MAIN) == (scope == MAIN)]
        size = sum(code_size(r) for r in functions)
        initialized = sum(covered[r["name"]] for r in tracked if r["name"] in covered
                          and (bank(r) == MAIN) == (scope == MAIN))
        totals[scope] = dict(functions=len(functions), code=size, data=initialized)
    report = dict(version=version, executable_sha256=c.digest(exe), totals=totals,
                  deferred=sorted(deferred), groups=results, linked_data=covered)
    audit.write_text(json.dumps(report, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(version, totals, flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", choices=sorted(english.BUILDS))
    parser.add_argument("--images", type=Path, default=c.BUILD / "pal-overlay-images")
    args = parser.parse_args()
    for release in [args.build] if args.build else sorted(english.BUILDS):
        run(regional.build_entry(release), args.images)
