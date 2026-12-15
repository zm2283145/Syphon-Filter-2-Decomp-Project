"""Joint retail TITLE, MOVIE and MENU proof. INIT is a separate lifetime at the decode boundary."""
from dataclasses import replace
import json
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
            if (tag == "INIT" and unit.name.startswith("InitData_0FEF8.") or
                    tag == "MENU" and unit.name.startswith("MenuData_08AE0.")):
                continue
            path = directory / f"j{len(out)}.o"
            path.write_bytes(unit.path.read_bytes())
            u = replace(unit, path=path)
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
    "DamageExplosion": {"MultiPlayerDamageRadius": ("ARENA1", "MultiPlayerDamageRadius")},
    "PLAYERObjDispatch": {"func_8014BA1C": ("ARENA1", "MultiPlayerTrashTalk"),
                          "func_8014C49C": ("ARENA1", "MultiPlayerHandleDeath")},
    "ParticleUpdate": {"func_8014C64C": ("GARAGE", "SF2Mission_GarageNearAction")},
    "PickupObjectTake": {"pickupNotifyNetwork": ("ARENA1", "MultiPlayerTrashTalk")},
    "iPlayerShoot": {"func_8014BA1C": ("ARENA1", "MultiPlayerTrashTalk")},
    "sf_func_800644AC": {"func_8014C8A4": ("ARENA1", "MultiPlayerWpnSnd")},
}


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


def allowed(src, dst, user, export, owner):
    if src == dst or dst == "MAIN":
        return True
    if src in bnr_banks.MODULES:
        return dst == "INIT" and owner.name == export and bnr_banks.INIT_CALLS.get(user, (None, None))[1] == export
    if src == "MAIN" and dst in overlay_link.BANKS[1:]:
        return (dst, export) in MISSION_CALLS.get(user, {}).values() and owner.name == export
    if src in overlay_link.BANKS[1:] and dst == "INIT":
        return export in ("PathSetupEX", "LevelCreateGOBJ", "HELICOPTERObjInit") and owner.name == export
    if src == "MAIN" and dst == "INIT":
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


def verify_exports(path, selected, tags, aliases):
    """Every relocation must still name a provider inside a verified section."""
    elf = c.read_elf(path)
    globals_ = {s["name"]: s for s in elf["symbols"] if s["binding"]}
    owners = {s: u for u in selected for s in u.definitions}
    if [s["value"] for s in elf["symbols"] if s["name"] == "_gp"] != [c.GP]:
        raise ValueError("Missing game GP")
    edges = []
    for u in selected:
        for symbol, address in u.references.items():
            name = aliases.get(symbol, symbol)
            provider = owners.get(name)
            if not provider or provider.definitions[name] != address:
                raise ValueError(f"{u.name}: unowned reference {symbol}")
            if name == "_gp" and address == c.GP:
                continue
            entry = globals_.get(name)
            if not entry or entry["value"] != address:
                raise ValueError(f"{u.name}: wrong export {symbol}")
            if name in c.LOAD_EXPRESSIONS:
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
    frozenset(("MainRdata_801090EC", "iSysStartState")): (0x801090EC, 4),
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
    if before - local and (tag != "MAIN" or before - local != {
            "MainRdata_801090EC", "MainRdataStrings_8010B470", "MainRdata_8010A8A4",
            "GameSysProcessMoveRequests"}):
        raise ValueError(f"{tag}: unexpected standalone-only objects")
    previous = {"closed_objects": sorted(before), "support_objects": sorted(support)}
    shared = {"closed_objects": sorted(local & measured), "support_objects": sorted(local - measured)}
    added = sorted((local & measured) - before)
    audit.update(bank_proofs_by_image=[previous, shared], bank_additions=added,
                 bank_image="SHARED/closed.elf", closed_sections=sections,
                 closed_objects=sorted(before | (local & measured)))
    print(tag, len(audit["closed_objects"]), len(added), sections, flush=True)
    return dict(objects=sorted(local), added=added)


def joint_link(runs, witnesses, calls, bnrs):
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
    required.update(MISSION_CALLS)
    required.update(r["provider"] for r in witnesses["dispatch"] + calls)
    if not required <= names:
        raise ValueError(f"Incomplete shared dependency closure: {required - names}")
    init_edges = bnr_banks.qualify(directory, bnrs, selected, tags)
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
    menu, = [u for u in selected if u.name == "menu_08980"]
    entry, = [s for s in c.read_elf(path)["symbols"] if s["name"] == menu.name and s["binding"]]
    if (tags[menu.name] != "MENU" or entry["type"] != 2 or entry["value"] != 0x8014AAD0
            or not 0 < entry["section"] < 0xFF00
            or (entry["value"], entry["size"]) != menu.parts[".text"][:2]):
        raise ValueError("Wrong linked MENU update function")
    verified = {(e["caller"], e["image"], e["export"]) for e in edges}
    if not init_edges <= verified:
        raise ValueError("Missing linked BNR initialization provider")
    for row in witnesses["dispatch"] + calls:
        if (row.get("caller", "MainDataDispatchFunctions"), row["bank"], row["provider"]) not in verified:
            raise ValueError(f"Missing linked provider for {row['provider']}")
    audit = dict(witnesses, direct_calls=calls, rejected=rejected, images={}, imports=edges,
                 objects=len(selected), sections=len(expected))
    for tag, run in runs.items():
        audit["images"][tag] = project(tag, run, selected, tags)
    for bank, context in bnrs.items():
        audit["images"][bank] = bnr_banks.project(bank, context, selected, tags)
        folder = c.BUILD / "embedded" / bank
        (folder / "audit.json").write_text(json.dumps(context[0], indent=2, sort_keys=True) + "\n")
    (directory / "audit.json").write_text(json.dumps(audit, indent=2) + "\n")
    for tag, (result, _, _, _) in runs.items():
        folder = (directory.parent / tag if "target" in result
                  else c.BUILD / "embedded" / result["file"])
        (folder / "audit.json").write_text(json.dumps(result, indent=2, sort_keys=True) + "\n")
    return audit


def run(shared, originals, missions, worlds, bnrs):
    main, init = originals["MAIN"], originals["INIT"]
    modules = {file: result[1] for file, result in missions.items()}
    witnesses = dispatch_banks.verify(main, init, worlds, modules)
    calls = mission_calls.verify(main, init, witnesses, modules)
    additions = {tag: missions[f"MISSION/{tag}.OVL"] for tag in overlay_link.BANKS[1:]}
    audit, source, candidates, measured = shared["INIT"]
    parent, = [u for u in init[0] if u.name == "InitData_0FEF8"]
    if parent.name not in {u.name for u in candidates}:
        candidates = candidates + [parent]
    additions["INIT"] = (audit, source, candidates, measured)
    audit, source, candidates, measured = shared["MENU"]
    parent, = [u for u in originals["MENU"][0] if u.name == "MenuData_08AE0"]
    if parent.name not in {u.name for u in candidates}:
        candidates = candidates + [parent]
    additions["MENU"] = (audit, source, candidates, measured)
    return joint_link(shared | additions, witnesses, calls, bnrs)
