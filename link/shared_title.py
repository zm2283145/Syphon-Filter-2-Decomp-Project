"""Joint retail TITLE, MOVIE and MENU proof. INIT is a separate lifetime at the decode boundary."""
from dataclasses import replace
import json
import os
import subprocess
from collections import Counter
import struct

import combined as c
import overlay_link
import dispatch_banks
import mission_calls
import menu_bank
import bnr_banks


def verify_states(images):
    # The state-4 jump table, push branch, TITLE load and MOVIE cache path.
    words = {
        0x1C228: (0x3C018011, 0x00220821, 0x8C2290B0, 0, 0x00400008),
        0xF98C0: (0x8002BB50,), 0x1C350: (0x10A00035,),
        0x1C394: (0x3C048011, 0x248490A0, 0x3C058015, 0x24A5B950, 0x0C00AD31, 0x24060004,
                  0x3C048011, 0x2484904C, 0x0C00ACD5, 0x00002821),
        0x1BB90: (0x0C03E092, 0x02402821, 0x10400008, 0x02002021, 0x3C058014,
                  0x24A52150, 0x0C00AD31, 0x322600FF, 0x02402021, 0x0C03E096),
        0x1BCD4: (0x00A09821,), 0x1BD08: (0x02602821,),
        0x1BD90: (0x324300FF, 0x10600003, 0x24020004, 0x14620003, 0, 0x0800AD6D,
                  0x02602821, 0x3C058014, 0x24A52150, 0x8FA40048, 0x8FA6004C, 0x0C009905),
        0x1A108: (0x3C018011, 0x00220821, 0x8C228AB8, 0, 0x00400008),
        0xF92C8: (0x80029A48,), 0x1A250: (0x10400012,), 0x1A29C: (0x0C054F89,),
        # INIT loads during startup and level change. Streaming may recycle its address.
        0x1AEEC: (0x3C048011, 0x24849030, 0x3C058016, 0x24A58878, 0x0C00AD31, 0x00003021),
        0x1AC1C: (0x3C048011, 0x24849030, 0x3C058016, 0x24A58878, 0x0C00AD31),
        0x1AFB4: (0x0C00AF11, 0x24040004),
        0x1C990: (0x3C108016, 0x26108878), 0x1CA54: (0xAFB00018,),
        0x1C8F4: (0x3C048016, 0x24848878, 0x0C005544),
    }
    names = {0xF98A0: b"TITLE.OVL\0", 0xF984C: b"MOVIE.OVL\0", 0xF9830: b"INIT.OVL\0"}
    expected = names | {p: struct.pack(f"<{len(v)}I", *v) for p, v in words.items()}
    if len(images) != 2 or any(img[p:p+len(v)] != v for img in images for p, v in expected.items()):
        raise ValueError("Unverified state-4 load sequence")


def qualified_units(directory, runs):
    if runs.keys() != {"MAIN", "INIT", *overlay_link.WINDOWS}:
        raise ValueError("Unexpected shared bank inventory")
    verify_states(runs["MAIN"][1][1])
    menu_bank.verify_state(runs["MAIN"][2], *runs["MAIN"][1][1:])
    menu_bank.verify_storage(runs)
    import loading_screen
    loading_screen.validate(runs)
    regions = {}
    for tag, (audit, (_, images, base), _, _) in runs.items():
        if tag in overlay_link.BANKS[1:]:
            if (audit["file"] != f"MISSION/{tag}.OVL" or base != 0x8014B950
                    or not images or len(images) != audit["placements"]
                    or any(c.digest(img) != audit["retail_sha256"] for img in images)):
                raise ValueError(f"{tag}: inconsistent mission inputs")
            continue
        if (audit["target"] != tag or len(images) != 2 or
                any(c.digest(img) != audit["retail_sha256"] for img in images)):
            raise ValueError(f"{tag}: inconsistent joint inputs")
        regions[tag] = base, base + len(images[0])
    start, end = regions["MOVIE"]
    title, boundary = regions["TITLE"]
    if (start != 0x80142150 or end > title or title != 0x8014B950 or boundary != 0x80158878
            or regions["INIT"][0] != boundary
            or regions["MENU"][0] != start or regions["MENU"][1] > title
            or int(c.config("overlay_data_objects")["files"]["BIN/MENU.OVL"]["load_address"], 16) != start):
        raise ValueError("Incompatible shared banks")
    out, tags = [], {}
    for tag, (_, _, candidates, _) in runs.items():
        for unit in candidates:
            if (tag == "MAIN" and unit.name == "MainDataCASLists.gCASAnimSeqList" or
                    tag == "INIT" and unit.name.startswith("InitData_0FEF8.") or
                    tag == "MENU" and unit.name.startswith("MenuData_08AE0.")):
                continue
            path = directory / f"j{len(out)}.o"
            path.write_bytes(unit.path.read_bytes())
            u = replace(unit, path=path)
            if tag == "INIT" and u.name == "SetupTerrain":
                # The two labels on this MAIN word are disambiguated by
                # the INIT store and TerrainUpdateActivation accesses.
                c.rename_symbols(path, {"terrainLoadMode": "D_8011F634"})
                u.references = {("D_8011F634" if k == "terrainLoadMode" else k): v
                                for k, v in u.references.items()}
            if tag == "MAIN" and u.name == "MemCardCallback":
                # As in main_dependencies, MAIN's symbol is the DSCB import, not LIBMCRD.
                if (u.definitions != {"MemCardCallback": 0x801065CC} or
                        any("MemCardCallback" in v.references for v in candidates) or
                        [v.name for v in candidates if v.references.get("DsReadyCallback") == 0x801065CC]
                        != ["StUnSetRing"]):
                    raise ValueError("Unexpected MAIN DSCB references")
                c.rename_symbols(path, {"MemCardCallback": "DsReadyCallback"}, defined=True)
                u = replace(u, name="DsReadyCallback", definitions={"DsReadyCallback": 0x801065CC})
            if u.name in tags:
                raise ValueError(f"Duplicate joint object {u.name}")
            out.append(u)
            tags[u.name] = tag
    # Resolve local storage and function names before combining overlapping banks.
    for tag in overlay_link.WINDOWS:
        local = [u for u in out if tags[u.name] == tag]
        _, duplicates, conflicts, aliases, _ = c.resolve(local)
        if duplicates or conflicts:
            raise ValueError(f"{tag}: ambiguous local bindings")
        for u in local:
            changes = {s: aliases[s] for s in u.references if s in aliases}
            if changes:
                c.rename_symbols(u.path, changes)
                u.references = {changes.get(k, k): v for k, v in u.references.items()}
    menu_bank.previous_row(next(u for u in out if u.name == "menu_0645C"))
    menu_bank.qualify_menu(out, tags)
    # These are load destinations only in this proof. The animation
    # archive length, both bounds and all 166 entries were checked above.
    runtime = next(u for u in out if u.name == "runtime")
    runtime.definitions = dict(runtime.definitions)
    runtime.definitions["D_8014A150"] = runtime.definitions["_SN_OVL_tcache_org"] + 0x8000
    cas = next(u for u in out if u.name == "gCASDat")
    runtime.definitions["D_800C33F0"] = cas.definitions["gCASDat"] - 169580
    qualify_level_storage(out, tags, runs)
    qualify_missions(out, tags)
    return out, tags


DISPATCH = {
    "D_8014B980": ("SLUMS", "DOORSLUMSObjDispatch"),
    "D_8014B998": ("AIRBASEX", "AirBaseLeafObjDispatch"),
    "D_8014BA5C": ("DISCO", "FLOORDISCOObjDispatch"),
    "D_8014BB70": ("SLUMS2", "iSlums2Empty_220"),
    "D_8014BB78": ("SLUMS2", "iSlums2DoorObjDispatch_228"),
    "D_8014BC54": ("COLO", "SF2Mission_ColoFireDispatch"),
    "D_8014C140": ("COLO", "SF2Mission_ColoScheduleDispatch"),
    "D_8014C16C": ("DISCO", "TGTDISCOObjDispatch"),
    "D_8014C2A4": ("TRAIN", "SF2Mission_TrainHeliDispatch"),
    "D_8014C654": ("DISCO", "SPEAKERObjDispatch"),
}
MISSION_CALLS = {
    "MainDataDispatchFunctions": DISPATCH,
    "WeaponFlameThrower": {"FlamethrowerActivate": ("HWAY", "iHwaySetAlarm_560")},
    "DamageExplosion": {"MultiPlayerDamageRadius": ("ARENA1", "MultiPlayerDamageRadius")},
    "PLAYERObjDispatch": {"func_8014BA1C": ("ARENA1", "MultiPlayerTrashTalk"),
                          "func_8014C49C": ("ARENA1", "MultiPlayerHandleDeath")},
    "ParticleUpdate": {"func_8014C64C": ("GARAGE", "SF2Mission_GarageNearAction")},
    "PickupObjectTake": {"pickupNotifyNetwork": ("ARENA1", "MultiPlayerTrashTalk")},
    "iPlayerShoot": {"func_8014BA1C": ("ARENA1", "MultiPlayerTrashTalk")},
    "sf_func_800644AC": {"func_8014C8A4": ("ARENA1", "MultiPlayerWpnSnd")},
}


def qualify_level_storage(units, tags, runs):
    """Keep each level's wind and fog data in its own copied object."""
    from mission_storage import Access, verify_accesses
    qualify_wind_fog(units, tags)
    runtime, = [u for u in units if u.name == "runtime"]
    user, = [u for u in units if tags[u.name] == "MOSCOW3" and u.name == "iMoscow3DamageDestroyedCallback"]
    old, new = "npcCluelessVisibilityOverride", "npcCombatVisibilityOverride"
    _, images, base = runs["MOSCOW3"][1]
    verify_accesses("MOSCOW3", images, base, [user], {old: (runtime.definitions[new] - base, 4)},
                    [Access(user.name, old, 0xA4, (0x3C018012, 0xAC22F88C))])
    c.rename_symbols(user.path, {old: new})
    user.references = {new if k == old else k: a for k, a in user.references.items()}


def qualify_wind_fog(units, tags):
    for tag, keys in (("TRAIN2", {"windForParticles"}),
                      ("MOSCOW3", {"fogVertices", "fogColors", "fogIrColors", "fogFaces", "fogScrim"})):
        local = [u for u in units if tags[u.name] == tag]
        owners = {s: a for u in local for s, a in u.definitions.items() if s in keys}
        if owners.keys() != keys:
            raise ValueError("Missing level storage owner")
        for u in local:
            for defined, values in ((True, u.definitions), (False, u.references)):
                changes = {s: tag + "_" + s for s in values if s in keys}
                if not changes:
                    continue
                if any(values[s] != owners[s] for s in changes):
                    raise ValueError("Wrong level storage reference")
                c.rename_symbols(u.path, changes, defined=defined)
                renamed = {changes.get(k, k): a for k, a in values.items()}
                if defined:
                    u.definitions = renamed
                else:
                    u.references = renamed


def qualify_missions(units, tags):
    by_name = {u.name: u for u in units}
    for caller, imports in MISSION_CALLS.items():
        u = by_name[caller]
        changes = {}
        for symbol, (bank, name) in imports.items():
            owner = by_name[name]
            if (tags[caller] != "MAIN" or tags[name] != bank or name not in owner.definitions
                    or owner.definitions[name] != u.references.get(symbol)
                    or owner.parts[".text"][0] != owner.definitions[name]):
                raise ValueError(f"Invalid mission dependency {caller} -> {symbol}")
            if name != symbol:
                changes[symbol] = name
        if changes:
            c.rename_symbols(u.path, changes)
            u.references = {changes.get(k, k): x for k, x in u.references.items()}


CALLS = {"MAIN": {"MENU": {"MainLoop": {"menu_08980"}},
                  "MOVIE": {"EGSDeviceControllerInit": {"MemCardInit"},
                              "EGSDisplayDraw": {"MoviePlayNextFrame"},
                              "SysStopMovie": {"MovieClose"},
                              "iSysStartMovie": {"MovieOpen", "MovieSetDoubleDecodeBuffers",
                                                 "MovieSetStreamBufferNumSectors"}},
                  "TITLE": {"SysSaveScreen": {"TitleSaveScreen"}, "iAnimateTitle": {"AnimateTitleMode"},
                            "MainLoop": {"sf_func_80153E24"}}},
         "TITLE": {"MOVIE": {"iCardFileExist": {"MemCardGetDirentry"}, "iCardFormat": {"MemCardFormat"},
                              "iCardWaitForCompletion": {"MemCardSync"}, "iTitleStart": {"MemCardStart"},
                              "iTitleStop": {"MemCardStop"}, "sf_func_8014F5EC": {"MemCardGetDirentry"},
                              "title_0369C": {"MemCardCreateFile", "MemCardWriteFile"},
                              "title_03AB0": {"MemCardExist", "MemCardAccept", "MemCardWriteFile",
                                              "MemCardReadFile"},
                              "title_03E84": {"MemCardSync", "MovieResync"}}}}
DATA = {"iInitializeTitle", "iUpdateDemo", "iUpdateIntro", "iUpdateNewGame",
        "iUpdateTitle", "title_048A0"}


LEVEL_TABLE = "InitRdata_00000.D_80158954"


def verify_level_consumer(shared):
    """Check the callback store and the indexed dispatch against both INIT images."""
    from mission_storage import Access, verify_accesses
    _, images, base = shared["INIT"][1]
    units = shared["INIT"][2]
    runtime, = [u for u in shared["MAIN"][2] if u.name == "runtime"]
    fields = {s: (runtime.definitions[s] - base, width)
              for s, width in (("D_8011F65C", 1), ("D_8011F55C", 4), ("gSysInfo", 2))}
    fields["D_80158954"] = (0xDC, 172)
    target, = [u for u in shared["MAIN"][2] if u.name == "LevelTimerEndCallback"]
    fields[target.name] = (target.parts[".text"][0] - base, 4)
    caller = "LevelSpecificInit"
    verify_accesses("INIT", images, base, units, fields, (
        Access(caller, "D_8011F65C", 0x588C, (0x3C018012, 0xA022F65C)),
        Access(caller, "D_8011F55C", 0x58B0, (0x3C018012, 0xAC20F55C)),
        Access(caller, target.name, 0x5918, (0x3C078003, 0x24E7DCF4)),
        Access(caller, "D_8011F55C", 0x5924, (0x3C018012, 0xAC27F55C)),
        Access(caller, "gSysInfo", 0x59A8, (0x3C028013, 0x8442B02C)),
        Access(caller, "D_80158954", 0x59B8, (0x3C018016, 0x8C228954), 8)))
    if len(images) != 2 or any(struct.unpack_from("<9I", img, 0x59B4) != (
            0x00021080, 0x3C018016, 0x00220821, 0x8C228954, 0, 0x10400003,
            0, 0x0040F809, 0x02002021) for img in images):
        raise ValueError("Invalid indexed INIT call")


def level_table(original, levels, missions, *, base=0x80158878):
    """Relink the middle 43 slots by name. Several banks share code addresses."""
    if ([r["level"] for r in levels] != list(range(43))
            or {r["bank"] for r in levels} != set(overlay_link.BANKS[1:])
            or original.parts[".rodata"][:2] != (base, 1376)
            or original.definitions.get("D_80158954") != base + 220
            or original.definitions.get("D_80158A00") != base + 392):
        raise ValueError("Invalid INIT level table extent")
    pointers = c.switch_entries(original)
    order = {4 * r["level"]: r["init"] for r in levels}
    refs, names = {}, {}
    for r in levels:
        owner, = [u for u in missions[r["bank"]][2] if u.name == r["init"]]
        address = owner.parts[".text"][0]
        offset = 220 + r["level"] * 4
        if (owner.definitions.get(owner.name) != address or original.references.get(pointers.get(offset)) != address
                or names.setdefault(owner.name, r["bank"]) != r["bank"]):
            raise ValueError("Unverified INIT level provider")
        refs[owner.name] = address
    if (len(names) != 22 or set(names.values()) != set(overlay_link.BANKS[1:])
            or set(pointers) != set(range(220, 392, 4))):
        raise ValueError("Unexpected INIT callback inventory")
    path = original.path.parent / "level_dispatch.o"
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0", "-ffreestanding",
                    "-c", os.path.relpath(c.ROOT / "link/level_dispatch.c"), "-o", path], check=True)
    values = struct.pack("<43I", *(refs[r["init"]] for r in levels))
    part = dict(address=hex(base + 220), size=172, target_sha256=c.digest(values))
    table = c.prepare(dict(name=LEVEL_TABLE, linker_symbols={k: hex(v) for k, v in refs.items()}),
                      path, {".rodata": part}, path, 0)
    elf = c.read_elf(table.path)
    relocs = [s for s in elf["sections"] if s["name"] == ".rel.rodata"]
    if (len(relocs) != 1 or len(relocs[0]["data"]) != 43 * 8
            or table.definitions != {"D_80158954": base + 220} or table.references != refs
            or c.switch_entries(table) != order):
        raise ValueError("Incorrect named INIT slots")
    return table


def allowed(src, dst, user, export, owner):
    if src == dst or dst == "MAIN":
        return True
    if src == "BNR/OBJ_INTR.BNR" and dst == "ARENA1":
        return user == "OBJ_INTR_0000" and owner.name == export == "MultiPlayerWpnSnd"
    if src in bnr_banks.MODULES:
        return dst == "INIT" and owner.name == export and bnr_banks.INIT_CALLS.get(user, (None, None))[1] == export
    if src == "INIT" and dst in overlay_link.BANKS[1:]:
        return user == LEVEL_TABLE and owner.name == export and ".text" in owner.parts
    if src == "MAIN" and dst in overlay_link.BANKS[1:]:
        return (dst, export) in MISSION_CALLS.get(user, {}).values() and owner.name == export
    if src in overlay_link.BANKS[1:] and dst == "INIT":
        return export in ("PathSetupEX", "LevelCreateGOBJ", "HELICOPTERObjInit") and owner.name == export
    if src == "MAIN" and dst == "INIT":
        if user == "MainLoop" and (owner.name, export) in {
                ("InitData_0FEF8", "gLoadingString"), ("init_runtime", "D_80169BC0")}:
            return True
        return owner.name == export and ".text" in owner.parts
    if dst == "MOVIE" and owner.name == "movieGlobals":
        return ((src == "TITLE" and user in DATA or src == "MAIN" and user == "MainLoop")
                and export in {"gMovieOpenFlag", "gMovieFrameNumber"})
    return (owner.name == export and ".text" in owner.parts and
            export in CALLS.get(src, {}).get(dst, {}).get(user, ()))


def select(units, tags):
    owners, duplicates, conflicts, aliases, missing = c.resolve(units)
    if duplicates or conflicts:
        raise ValueError(f"Inconsistent joint definitions {duplicates} {conflicts}")
    by_name = {u.name: u for u in units}
    rejected = []
    for u in units:
        for symbol, addr in u.references.items():
            dest = aliases.get(symbol, symbol)
            if dest not in owners:
                continue
            owner, = owners[dest]
            if not allowed(tags[u.name], tags[owner], u.name, dest, by_name[owner]):
                rejected.append((u.name, symbol, owner))
    group = c.closed_group(units, owners, missing, aliases, {name for name, _, _ in rejected})
    data = {u.name for u in group if ".text" not in u.parts}
    def overlaps(candidates):
        return [pair for tag in set(tags.values())
                for pair in c.layout_overlaps([u for u in candidates if tags[u.name] == tag])]
    excluded = {span[2] for pair in overlaps(group) for span in pair if span[2] in data}
    selected = c.closed_group(group, owners, missing, aliases, excluded)
    if not selected or overlaps(selected):
        raise ValueError("Invalid shared section layout")
    return selected, aliases, rejected


def verify_exports(path, selected, tags, aliases, *, gp=c.GP, expressions=c.LOAD_EXPRESSIONS):
    """Every relocation must still name a provider inside a verified section."""
    elf = c.read_elf(path)
    globals_ = {s["name"]: s for s in elf["symbols"] if s["binding"]}
    owners = {s: u for u in selected for s in u.definitions}
    if [s["value"] for s in elf["symbols"] if s["name"] == "_gp"] != [gp]:
        raise ValueError("Missing game GP")
    edges = []
    for u in selected:
        for symbol, address in u.references.items():
            name = aliases.get(symbol, symbol)
            provider = owners.get(name)
            if not provider or provider.definitions[name] != address:
                raise ValueError(f"{u.name}: unowned reference {symbol}")
            if name == "_gp" and address == gp:
                continue
            entry = globals_.get(name)
            if not entry or entry["value"] != address:
                raise ValueError(f"{u.name}: wrong export {symbol}")
            if name in expressions:
                if provider.name != ("init_runtime" if name == "D_00011B90" else "runtime") or entry["section"] != 0xFFF1:
                    raise ValueError(f"Invalid loader expression: {name}")
                continue
            index = entry["section"]
            if not 0 < index < len(elf["sections"]):
                raise ValueError(f"Absolute or external provider {name}")
            section = elf["sections"][index]
            if (not section["flags"] & 2 or section["name"] not in
                    {f"{k}.{provider.path.stem}" for k in provider.parts}):
                raise ValueError(f"Wrong export section for {name}")
            src, dst = tags[u.name], tags[provider.name]
            if src != dst and dst != "MAIN":
                if not allowed(src, dst, u.name, name, provider):
                    raise ValueError(f"Wrong bank selected for {u.name} -> {name}")
                if (".text" in provider.parts and
                        (entry["type"] != 2 or (entry["value"], entry["size"]) !=
                         tuple(provider.parts[".text"][:2]))):
                    raise ValueError(f"Incorrect function bound for {name}")
                edges.append(dict(caller=u.name, export=name, image=dst))
    return edges


# Compiler tables share a few words with independently verified MAIN declarations.
SHARED_WORDS = {
    frozenset(("MainRdataStrings_80108AA0", "MainLoop")): (0x80108AA0, 20),
    frozenset(("MainRdata_80108AB4", "MainLoop")): (0x80108AB4, 4),
    frozenset(("MainRdataStrings_8010B470", "ssModelOp")): (0x8010B470, 16),
    frozenset(("MainRdata_8010A8A4", "sf_func_8007DC80")): (0x8010A8A4, 4),
}


def physical_sections(tag, units, images, base):
    """Union byte-identical verified sections within one image, never between banks."""
    counts = Counter()
    for u in units:
        for key, (address, size, digest) in u.parts.items():
            if digest is None:
                continue
            start = address - base
            if (start < 0 or not images or any(
                    start + size > len(img) or c.digest(img[start:start + size]) != digest
                    for img in images)):
                raise ValueError(f"{tag}: unverified section of {u.name}")
            counts[key] += size
    for (a, b, left, kind), (p, q, right, other) in c.layout_overlaps(units):
        width = min(b, q) - p
        if (tag != "MAIN" or kind != ".rodata" or other != kind or
                SHARED_WORDS.get(frozenset((left, right))) != (p, width)):
            raise ValueError(f"Unexpected overlap: {left} with {right}")
        counts[kind] -= width
    return dict(counts)


def verify_init_table(owner, fragments):
    """All 23 reader slots must remain between the two separately verified declarations."""
    if (owner.parts[".data"][:2] != (0x80168770, 818)
            or owner.definitions.get("LoadLevFileBlock") != 0x8016881C
            or owner.definitions.get("mBorderPaletteColors") != 0x80168878
            or {u.name: u.parts[".data"][:2] for u in fragments} != {
                "InitData_0FEF8.gLevelOverlays": (0x80168770, 172),
                "InitData_0FEF8.mBorderPaletteColors": (0x80168878, 554)}):
        raise ValueError("Unexpected INIT reader table bounds")
    elf = c.read_elf(owner.path)
    section, = [s["data"] for s in elf["sections"] if s["name"] == ".data"]
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.data"]
    slots = sorted((p, info & 255) for p, info in struct.iter_unpack("<II", rel) if 172 <= p < 264)
    if section[172:264] != bytes(92) or slots != [(p, 2) for p in range(176, 264, 4)]:
        raise ValueError("Incomplete INIT reader pointers")


def verify_cas_lookups(owner, original, images, base):
    from mission_storage import Access, verify_accesses
    field = "D_80113230"
    callers = ("iCASApplyAction_80042DC8", "sf_func_80041DE4")
    sites = []
    for name, offset, load in zip(callers, (0x560, 0xBC), (0x8C233230, 0x8C353230)):
        pos = original[name].parts[".text"][0] - base + offset
        sites.append(Access(name, field, pos, (0x3C018011, load), 8))
        if any(struct.unpack_from("<3I", image, pos - 4) != (0x00031080, 0x3C018011, 0x00220821)
               for image in images):
            raise ValueError("Incorrect CAS callback index")
    verify_accesses("MAIN", images, base, [original[n] for n in callers],
                    {field: (owner.definitions[field] - base, 152)}, sites)


def project(tag, run, selected, tags):
    audit, (_, images, base), candidates, measured = run
    original = {u.name: u for u in candidates}
    before = set(audit["closed_objects"])
    support = set(audit["support_objects"]) & original.keys() if tag in {"MAIN", "INIT", "TITLE", "MOVIE", "MENU"} else set()
    local = {"MemCardCallback" if u.name == "DsReadyCallback" else u.name
             for u in selected if tags[u.name] == tag}
    if not local <= original.keys():
        raise ValueError(f"{tag}: unrecognized joint objects")
    primary = before | support
    if physical_sections(tag, [original[n] for n in primary], images, base) != audit["closed_sections"]:
        raise ValueError(f"{tag}: inconsistent primary totals")
    combined = primary | local
    if tag == "MAIN":
        fragment = "MainDataCASLists.gCASAnimSeqList"
        owner = original["MainDataCASLists"]
        if ("MainDataCASLists" not in local or fragment not in support
                or tuple(original[fragment].parts[".data"][:2]) != (0x80113050, 388)
                or tuple(owner.parts[".data"][:2]) != (0x80113050, 632)
                or owner.definitions != {"gCASAnimSeqList": 0x80113050, "gCASFuncList": 0x801131D4,
                                         "gCASAnimCBList": 0x8011322C, "D_80113230": 0x80113230}):
            raise ValueError("Incorrect CAS table or partial allocation")
        edges = dispatch_banks._relocations(owner, ".data")
        if (sorted(edges) != list(range(0, 632, 4)) or any(t != 2 for t, _ in edges.values())
                or edges[0x1A4] != (2, "PlayerUseCAS")
                or edges[0x1DC] != (2, "PostEventCAS") or edges[0x1E0] != (2, "iCallbackLAND")):
            raise ValueError("Incorrect CAS pointer list")
        verify_cas_lookups(owner, original, images, base)
        combined.remove(fragment)
    if tag == "INIT":
        if "InitData_0FEF8" not in local:
            raise ValueError("Missing complete INIT table")
        partial = {n for n in support if n.startswith("InitData_0FEF8.")}
        verify_init_table(original["InitData_0FEF8"], [original[n] for n in partial])
        combined -= partial
    if tag == "MENU":
        if "MenuData_08AE0" not in local:
            raise ValueError("Missing complete MENU table")
        combined -= {n for n in support if n.startswith("MenuData_08AE0.")}
    sections = physical_sections(tag, [original[n] for n in combined], images, base)
    standalone = set()
    if tag == "MAIN":
        standalone.update({"MainRdataStrings_8010B470", "MainRdata_8010A8A4"})
        standalone.update({"MainRdataStrings_80108AA0", "MainRdata_80108AB4"})
    if before - local != standalone:
        raise ValueError(f"{tag}: unexpected standalone-only objects: {(before - local) ^ standalone}")
    previous = {"closed_objects": sorted(before), "support_objects": sorted(support)}
    shared = {"closed_objects": sorted(local & measured), "support_objects": sorted(local - measured)}
    added = sorted((local & measured) - before)
    audit.update(bank_proofs_by_image=[previous, shared], bank_additions=added,
                 bank_image="SHARED/closed.elf", closed_sections=sections,
                 closed_objects=sorted(before | (local & measured)))
    print(tag, len(audit["closed_objects"]), len(added), sections, flush=True)
    return dict(objects=sorted(local), added=added)


def joint_link(runs, witnesses, calls, bnrs, worlds):
    directory = c.BUILD / "combined" / "SHARED"
    directory.mkdir(parents=True, exist_ok=True)
    path = directory / "closed.elf"
    path.unlink(missing_ok=True)
    (directory / "audit.json").unlink(missing_ok=True)
    units, tags = qualified_units(directory, runs)
    selected, aliases, rejected = select(units, tags)
    names = {u.name for u in selected}
    required = {"SysPostMessage", "MainDataSysTables", "MainDataDispatchFunctions", "mModes",
                "TitleSaveScreen", "SysStopMovie", "iSysStartMovie", "InitFunction_0A790"}
    required.update({"menu_08980", "iFlashMapMarkers", "MenuData_08AE0", "rcos"})
    required.update({LEVEL_TABLE, "LevelSpecificInit"})
    required.update({"GameSysProcessMoveRequests", "SysExecute", "JoystickProcess", "iSysDisplayWindows"})
    required.update({"MainLoop", "SysInit", "InitFunction_04854", "ParticleInit", "ScriptInit",
                     "SetupTerrain", "iLevelLoadDatFile", "iLevelLoadStringDatFile", "SNEAKFAILObjInit"})
    required.update({"__SN_ENTRY_POINT", "__main", "main", "InitHeap"})
    required.update({"RELOC_OBJ_SCEN", "RegisterScenery", "UpdateScenery", "InitScenery",
                     "EGSDisplayQueueInterrupt", "EGSDisplayAddAnim", "EGSFileClose", "gCASDat", "runtime"})
    required.update(MISSION_CALLS)
    required.update(r["provider"] for r in witnesses["dispatch"] + calls)
    if not required <= names:
        raise ValueError(f"Incomplete shared dependency closure: {required - names}")
    import module_link
    primary = {k: v for k, v in bnrs.items() if k in bnr_banks.MODULES}
    if bnrs.keys() != set(bnr_banks.MODULES) | module_link.MODULES.keys():
        raise ValueError("Unexpected BNR inventories")
    init_edges = bnr_banks.qualify(directory, primary, selected, tags, witnesses["levels"])
    status, expected = overlay_link.link(directory, selected, aliases, "closed", tags)
    if status:
        raise ValueError(f"Shared link failed: {directory / 'closed.log'}")
    def source(name):
        tag = tags[name]
        if tag in bnrs:
            _, retail, _ = bnrs[tag]
            return retail.images, retail.base, None, False
        audit, (_, images, base), _, _ = runs[tag]
        return images, base, audit["bss"], False
    c.verify_sections(path, expected, source)
    edges = verify_exports(path, selected, tags, aliases)
    import startup
    startup.verify_entry(path, selected, tags, runs["MAIN"][1][1])
    menu, = [u for u in selected if u.name == "menu_08980"]
    entry, = [s for s in c.read_elf(path)["symbols"] if s["name"] == menu.name and s["binding"]]
    if (tags[menu.name] != "MENU" or entry["type"] != 2 or entry["value"] != 0x8014AAD0
            or not 0 < entry["section"] < 0xFF00
            or (entry["value"], entry["size"]) != menu.parts[".text"][:2]):
        raise ValueError("Wrong linked MENU update function")
    verified = {(e["caller"], e["image"], e["export"]) for e in edges}
    expected_levels = {(LEVEL_TABLE, r["bank"], r["init"]) for r in witnesses["levels"]}
    if {e for e in verified if e[0] == LEVEL_TABLE} != expected_levels:
        raise ValueError("Incorrect linked INIT level providers")
    if not init_edges <= verified:
        raise ValueError("Missing linked BNR initialization provider")
    for row in witnesses["dispatch"] + calls:
        if (row.get("caller", "MainDataDispatchFunctions"), row["bank"], row["provider"]) not in verified:
            raise ValueError(f"Missing linked provider for {row['provider']}")
    audit = dict(witnesses, direct_calls=calls, rejected=rejected, images={}, imports=edges,
                 objects=len(selected), sections=len(expected))
    for tag, run in runs.items():
        audit["images"][tag] = project(tag, run, selected, tags)
    for bank, context in primary.items():
        audit["images"][bank] = bnr_banks.project(bank, context, selected, tags)
    audit["modules"] = module_link.build(path, expected, selected, tags, source, bnrs, witnesses)
    import overlay_files
    import main_file
    audit["overlay_files"], parts = overlay_files.build(path, expected, tags, runs, worlds)
    audit["main_file"] = main_file.build(path, parts, runs["MAIN"][1])
    import script_dispatch
    audit["script_handlers"] = script_dispatch.verify(path, runs, selected, tags)
    for bank, context in bnrs.items():
        folder = c.BUILD / "embedded" / bank
        (folder / "audit.json").write_text(json.dumps(context[0], indent=2, sort_keys=True) + "\n")
    (directory / "audit.json").write_text(json.dumps(audit, indent=2) + "\n")
    for tag, (result, _, _, _) in runs.items():
        folder = (directory.parent / tag if "target" in result
                  else c.BUILD / "embedded" / result["file"])
        (folder / "audit.json").write_text(json.dumps(result, indent=2, sort_keys=True) + "\n")
    return audit


def run(shared, originals, missions, worlds, bnrs):
    import scenery
    main, init = originals["MAIN"], originals["INIT"]
    modules = {file: result[1] for file, result in missions.items()}
    witnesses = dispatch_banks.verify(main, init, worlds, modules)
    scenery.verify(main, bnrs[scenery.FILE], witnesses)
    bnrs = {k: v for k, v in bnrs.items() if k != scenery.FILE}
    calls = mission_calls.verify(main, init, witnesses, modules)
    calls.append(mission_calls.verify_hway(main, worlds, modules, bnrs))
    additions = {tag: missions[f"MISSION/{tag}.OVL"] for tag in overlay_link.BANKS[1:]}
    audit, source, candidates, measured = shared["MAIN"]
    parent, = [u for u in main[0] if u.name == "MainDataCASLists"]
    if parent.name not in {u.name for u in candidates}:
        candidates = candidates + [parent]
    # The state table has 15 live words. Its unreferenced alignment word
    # is the start of the following full source declaration.
    owner, = [u for u in candidates if u.name == "MainRdata_801090EC"]
    state, = [u for u in candidates if u.name == "iSysStartState"]
    # The original assembler supplies labels without sizes. Recompile both
    # source declarations independently to establish their exact extents.
    row, = [r for r in c.config("main_data_objects")["objects"] if r["name"] == owner.name]
    full = c.independent_data(owner.path.parent, owner, row, "D_801090EC", None)
    storage = {s["name"]: (s["value"], s["size"]) for s in c.read_elf(full.path)["symbols"]
               if s["name"] in owner.definitions and s["section"]}
    if (full.parts != owner.parts or full.definitions != owner.definitions
            or storage != {"D_801090EC": (0, 32), "D_8010910C": (32, 48)}
            or owner.parts[".rodata"][:2] != (0x801090EC, 80)
            or owner.definitions != {"D_801090EC": 0x801090EC, "D_8010910C": 0x8010910C}
            or state.parts[".rodata"][:2] != (0x801090B0, 60)
            or dispatch_banks._relocations(state, ".rodata") != {i: (2, "") for i in range(0, 60, 4)}):
        raise ValueError("Unexpected state table or movement declarations")
    additions["MAIN"] = (audit, source, candidates, measured)
    audit, source, candidates, measured = shared["INIT"]
    parent, = [u for u in init[0] if u.name == "InitData_0FEF8"]
    if parent.name not in {u.name for u in candidates}:
        candidates = candidates + [parent]
    rodata, = [u for u in init[0] if u.name == "InitRdata_00000"]
    verify_level_consumer(shared)
    table = level_table(rodata, witnesses["levels"], additions)
    audit["objects_by_name"][table.name] = dict(object=table.path.name, parts=table.parts,
                                                 definitions=table.definitions, references=table.references, fill=0)
    additions["INIT"] = (audit, source, candidates + [table], measured)
    audit, source, candidates, measured = shared["MENU"]
    parent, = [u for u in originals["MENU"][0] if u.name == "MenuData_08AE0"]
    if parent.name not in {u.name for u in candidates}:
        candidates = candidates + [parent]
    additions["MENU"] = (audit, source, candidates, measured)
    return joint_link(shared | additions, witnesses, calls, bnrs, worlds)
