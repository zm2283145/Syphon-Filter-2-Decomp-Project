"""Pinned retail overlay partitions for the ByteMatch report.

Offsets in this module are file offsets, never asserted overlay RAM addresses.
Only source rebuilt against retail bytes receives matched credit.
"""

import json
from functools import lru_cache
from pathlib import Path
import re

import bnr_storage
from overlay_code_scope import alignment_fill, sdk_entries
from bytematch import CONFIG_PATH, ROOT, sha256
from main_data_progress import main_data_categories, main_data_membership
from level_script_progress import level_script_categories, level_script_membership


CODE_SCOPE = ROOT / "config/overlay_code_scope.json"
DATA_SCOPE = ROOT / "config/overlay_data_scope.json"
DATA_OBJECTS = ROOT / "config/overlay_data_objects.json"
MISSION_SCOPE = ROOT / "config/mission_overlay_scope.json"
MISSION_FUNCTIONS = ROOT / "config/mission_overlay_functions.json"
BNR_SCOPE = ROOT / "config/bnr_module_scope.json"
OVERLAY_NAMES = ("INIT", "MENU", "MOVIE", "TITLE")


@lru_cache(maxsize=1)
def mission_scopes():
    data = json.loads(MISSION_SCOPE.read_text(encoding="utf-8"))
    if data.get("schema_version") != 1:
        raise ValueError("Unsupported mission overlay scope")
    overlays = data["overlays"]
    if any(row["file"] != f"MISSION/{row['id']}.OVL" for row in overlays):
        raise ValueError("Invalid mission overlay identity")
    # DLF.RFF object-behaviour modules (OBJ_*.BNR) follow the mission module rules:
    # one reviewed code interval per unique module and no data credit.
    if BNR_SCOPE.exists():
        bnr = json.loads(BNR_SCOPE.read_text(encoding="utf-8"))
        if bnr.get("schema_version") != 1:
            raise ValueError("Unsupported BNR module scope")
        if any(row["file"] != f"BNR/{row['id']}.BNR" for row in bnr["modules"]):
            raise ValueError("Invalid BNR module identity")
        overlays = overlays + [dict(row, data=None) for row in bnr["modules"]]
    ids = {row["id"] for row in overlays}
    if (len(ids) != len(overlays)
            or any(row["category_id"] != f"overlay_{row['id'].lower()}"
                   or row["id"] in OVERLAY_NAMES for row in overlays)):
        raise ValueError("Invalid mission overlay identity")
    return tuple(overlays)


def mission_code_intervals(overlay):
    additional = overlay.get("additional_code", [])
    if not isinstance(additional, list) or (additional and not overlay["file"].startswith("MISSION/")):
        raise ValueError(f"Invalid additional mission code intervals: {overlay['id']}")
    end = int(overlay["data"]["end"], 16) if overlay.get("data") else 0
    result = []
    for interval in [overlay["code"], *additional]:
        start, stop = (int(interval[key], 16) for key in ("start", "end"))
        if not 0 <= end <= start < stop <= overlay["file_size"] or (start | stop) & 3:
            raise ValueError(f"Invalid mission code interval: {overlay['id']}")
        result.append((interval, start, stop))
        end = stop
    return result


def mission_function_scope(function):
    """Bind a C target to one reviewed code interval in its complete module."""
    overlays = [row for row in mission_scopes()
                if row["file"] == function.get("target_file")]
    if len(overlays) != 1 or function.get("scope") != "mission_overlay":
        raise ValueError("Unknown mission function module or scope")
    overlay = overlays[0]
    offset = int(function["target_file_offset"], 16)
    size = function["size"]
    if (function["target_file_sha256"] != overlay["file_sha256"]
            or type(size) is not int or size <= 0 or (offset | size) & 3
            or not any(start <= offset < offset + size <= end
                       for _, start, end in mission_code_intervals(overlay))
            or not re.fullmatch(r"[0-9a-f]{64}", function["target_sha256"])
            or not function.get("address_role", "").startswith((
                "nominal_link_anchor_only",
                "inferred_runtime_address_from_static_evidence"))):
        raise ValueError("Mission function differs from its reviewed module scope")
    bnr_storage.function_storage(overlay, function)
    return overlay


def validate_mission_functions(functions):
    names, intervals = set(), {}
    for function in functions:
        overlay = mission_function_scope(function)
        name = function["name"]
        if name in names:
            raise ValueError(f"Duplicate mission function: {name}")
        names.add(name)
        offset, size = int(function["target_file_offset"], 16), function["size"]
        previous = intervals.setdefault(overlay["file"], [])
        if any(max(offset, start) < min(offset + size, end) for start, end in previous):
            raise ValueError(f"Overlapping mission functions: {overlay['id']}")
        previous.append((offset, offset + size))


def mission_functions():
    manifest = json.loads(MISSION_FUNCTIONS.read_text(encoding="utf-8"))
    config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))
    if any(manifest[key] != config[key]
           for key in ("version", "target_executable_sha256")):
        raise ValueError("Mission manifest does not target the configured retail EXE")
    validate_mission_functions(manifest["functions"])
    return manifest["functions"]


def mission_code_units(overlay, functions):
    result, assigned = [], 0
    storage = bnr_storage.storage(overlay)
    if storage:
        owners = [row for row in functions if bnr_storage.function_storage(overlay, row)]
        if len(owners) != 1:
            raise ValueError("Missing OBJ_RAIN storage owner")
    for index, (interval, start, end) in enumerate(mission_code_intervals(overlay)):
        contained = [row for row in functions
                     if start <= int(row["target_file_offset"], 16) < end]
        result.extend(mission_interval_units(overlay, interval, start, end, contained, index != 0))
        assigned += len(contained)
    if assigned != len(functions):
        raise ValueError(f"Mission function lies outside scoped intervals: {overlay['id']}")
    if storage:
        unit = next(row for row in result if row["name"] == storage["function"])
        unit["allocation_size"] = unit["size"]
        unit["storage"] = storage
        unit["size"] -= bnr_storage.END - bnr_storage.START
        unit["symbols"][0]["size"] = unit["size"]
    return result


def mission_interval_units(overlay, interval, start, end, functions, suffix):
    functions = sorted(functions, key=lambda row: int(row["target_file_offset"], 16))
    result, cursor = [], start
    for function in functions + [None]:
        next_offset = int(function["target_file_offset"], 16) if function else end
        if cursor < next_offset:
            name = f"UnrecoveredMission_{overlay['id']}_Code"
            if functions or suffix:
                name += f"_{cursor:05X}_{next_offset:05X}"
            result.append({
                "name": name, "file": overlay["file"], "file_offset": cursor,
                "size": next_offset - cursor, "category": "overlay_code",
                "kind": "code", "recovered": False,
                "symbols": [{"name": name, "offset": 0, "size": next_offset - cursor}],
                **({"target_sha256": interval["sha256"]} if not functions else {}),
            })
        if function:
            result.append({
                "name": function["name"], "file": overlay["file"],
                "file_offset": next_offset, "size": function["size"],
                "target_sha256": function["target_sha256"],
                "source_path": function["source_path"], "manifest": MISSION_FUNCTIONS.stem,
                "category": "overlay_code", "kind": "code", "recovered": True,
                "symbols": [{"name": function["name"], "offset": 0, "size": function["size"]}],
            })
            cursor = next_offset + function["size"]
        else:
            cursor = next_offset
    if cursor != end or sum(unit["size"] for unit in result) != end - start:
        raise ValueError("Mission code partition is incomplete")
    return result


def progress_categories():
    """Keep aggregate and per-file ByteMatch views over the same units."""
    return ([{"id": "main_code", "name": "Main executable code"},
             {"id": "overlays", "name": "Supported overlays"}]
            + [{"id": f"overlay_{name.lower()}", "name": f"{name}.OVL"}
               for name in OVERLAY_NAMES]
            + [{"id": row["category_id"], "name": row["name"]}
               for row in mission_scopes()]
            + [{"id": "overlay_code", "name": "Overlay code"},
               {"id": "movie_sdk", "name": "MOVIE overlay SDK library code (Sony PsyQ)"},
               {"id": "movie_sdk_asm", "name": "MOVIE SDK hand-written assembly (src/asm)"},
               {"id": "overlay_data", "name": "Overlay data"}]
            + main_data_categories()
            + [{"id": "main_sdk", "name": "Main executable SDK library code (Sony PsyQ)"},
               {"id": "main_asm",
                "name": "Main executable code matched as hand-written assembly (src/asm)"}]
            + level_script_categories())


def category_membership(unit):
    if unit["category"] == "main_code":
        # Hand-written assembly (src/asm/*.s) is also shown on its own, so the C-matched
        # share of main_code is main_code minus main_asm.
        return (["main_code"] + (["main_sdk"] if unit.get("sdk") else [])
                + (["main_asm"] if str(unit.get("source_path", "")).endswith(".s") else []))
    if unit["category"] == "main_data":
        return main_data_membership(unit)
    if unit["category"] == "level_script":
        return level_script_membership(unit)
    name = Path(unit["file"]).stem.upper()
    supported = name in OVERLAY_NAMES if unit["file"].startswith("BIN/") else any(
        row["id"] == name for row in mission_scopes())
    if not supported or unit["category"] not in {"overlay_code", "overlay_data"}:
        raise ValueError("Unknown overlay category membership")
    categories = ["overlays", f"overlay_{name.lower()}", unit["category"]]
    if name == "MOVIE" and unit["category"] == "overlay_code" and unit["file_offset"] >= 0x13F0:
        categories.append("movie_sdk")
        if unit.get("manifest") == "movie_sdk_asm":
            categories.append("movie_sdk_asm")
    return categories


def scopes():
    return (json.loads(CODE_SCOPE.read_text(encoding="utf-8")),
            json.loads(DATA_SCOPE.read_text(encoding="utf-8")))


def expected_overlay_units():
    code, data = scopes()
    credited = code["credited_exact_c"]
    manifests = {}
    for function in credited:
        path = ROOT / function["manifest"]
        if path not in manifests:
            manifests[path] = json.loads(path.read_text(encoding="utf-8"))
    result = []
    names = set()
    for overlay in code["overlays"]:
        name, filename = overlay["name"], overlay["file"]
        if name in names or filename != f"BIN/{name}.OVL":
            raise ValueError("Duplicate or invalid overlay identity")
        names.add(name)
        start, end = int(overlay["code_start"], 16), int(overlay["code_end"], 16)
        if start < 0 or end <= start or (start | end) & 3:
            raise ValueError(f"Invalid {name} overlay code interval")
        functions = sorted((row for row in credited if row["file"] == filename),
                           key=lambda row: int(row["offset"], 16))
        if name == "MOVIE":
            if any(int(row["offset"], 16) + row["size"] > 0x13F0 for row in functions):
                raise ValueError("MOVIE game code overlaps the SDK allocation")
            functions.extend(sdk_entries(overlay))
            functions.sort(key=lambda row: int(row["offset"], 16))
        fill = dict(alignment_fill(overlay))
        cursor = start
        for function in functions + [None]:
            next_offset = int(function["offset"], 16) if function else end
            if cursor in fill and fill[cursor] == next_offset:
                cursor = fill.pop(cursor)
            if next_offset < cursor or next_offset > end:
                raise ValueError("Overlay exact function lies outside code scope")
            if next_offset > cursor:
                unit_name = f"UnrecoveredOverlay_{name}_{cursor:05X}_{next_offset:05X}"
                result.append({"name": unit_name, "file": filename,
                               "file_offset": cursor, "size": next_offset - cursor,
                               "category": "overlay_code", "kind": "code",
                               "recovered": False,
                               "symbols": [{"name": unit_name, "offset": 0,
                                            "size": next_offset - cursor}]})
                cursor = next_offset
            if function and function.get("sdk"):
                result.append({"name": function["name"], "file": filename,
                               "file_offset": cursor, "size": function["size"],
                               "target_sha256": function["sha256"],
                               "category": "overlay_code", "kind": "code",
                               "recovered": True, "source_path": function["source_path"],
                               "manifest": Path(function["manifest"]).stem, "sdk": True,
                               "symbols": [{"name": function["name"], "offset": 0,
                                            "size": function["size"]}]})
                cursor += function["size"]
            elif function:
                manifest_path = ROOT / function["manifest"]
                source = next((row for row in manifests[manifest_path]["functions"]
                               if row["name"] == function["name"]), None)
                if (source is None or source.get("scope") !=
                        f"{Path(filename).stem.lower()}_overlay"
                        or source["target_file"] != filename
                        or int(source["target_file_offset"], 16) != next_offset
                        or source["size"] != function["size"]
                        or source["target_sha256"] != function["sha256"]
                        or source["source_path"] != function["source_path"]
                        or source["target_file_sha256"] != overlay["sha256"]):
                    raise ValueError("Credited overlay C differs from the exact manifest")
                if (manifest_path.name == "overlay_functions.json"
                        and not source.get("address_role", "").startswith((
                            "nominal_link_anchor_only",
                            "inferred_runtime_address_from_static_evidence"))):
                    raise ValueError("Overlay link address must not claim a retail load address")
                result.append({"name": function["name"], "file": filename,
                               "file_offset": next_offset, "size": function["size"],
                               "target_sha256": function["sha256"],
                               "category": "overlay_code", "kind": "code",
                               "recovered": True, "source_path": function["source_path"],
                               "manifest": Path(function["manifest"]).stem,
                               "symbols": [{"name": function["name"], "offset": 0,
                                            "size": function["size"]}]})
                cursor = next_offset + function["size"]
        if fill:
            raise ValueError(f"{name} alignment is not an exact gap between owners or at section end")
        if cursor != end:
            raise ValueError("Overlay code partition is incomplete")
    if names != {"INIT", "MENU", "MOVIE", "TITLE"}:
        raise ValueError("Expected all four retail overlays")
    data_rebuilders = {
        "movieGlobals": ("src/overlays/movie/data/movie_data_globals.c", "movie_data_globals"),
        "mModes": ("src/overlays/title/data/title_modes.c", "title_modes_data"),
        "mTitleModeMovies": ("src/overlays/title/data/title_movies.c", "title_movies_data"),
        "mFilenameArray": ("src/overlays/title/data/title_filename_array.c", "title_filename_array_data"),
        "mTitleMpMode_mMpPositions": ("src/overlays/title/data/title_mp_mode_data.c", "title_mp_mode_data"),
        "mTitleCheatKeys": ("src/overlays/title/data/title_cheat_keys.c", "title_cheat_keys_data"),
        "mMpModes": ("src/overlays/title/data/title_mp_modes.c", "title_mp_modes_data"),
        "mMpMainEntries": ("src/overlays/title/data/title_mp_main_entries.c", "title_mp_main_entries_data"),
        "mMpOptionsEntries": ("src/overlays/title/data/title_mp_options_entries.c", "title_mp_options_entries_data"),
        "mMpPlayerEntries": ("src/overlays/title/data/title_mp_player_entries.c", "title_mp_player_entries_data"),
        "mMpControllerEntries": ("src/overlays/title/data/title_mp_controller_entries.c", "title_mp_controller_entries_data"),
        "controllerAssignments": ("src/overlays/title/data/title_controller_assignments.c", "title_controller_assignments_data"),
        "mMpScorePtr_mMpTimePtr": ("src/overlays/title/data/title_mp_score_time_ptrs.c", "title_mp_score_time_ptrs_data"),
        "mMpVolumePtrs": ("src/overlays/title/data/title_mp_volume_ptrs.c", "title_mp_volume_ptrs_data"),
        "mMpPlayerHandicapPtr": ("src/overlays/title/data/title_mp_handicap_ptrs.c", "title_mp_handicap_ptrs_data"),
        "mMpModelFilenames": ("src/overlays/title/data/title_mp_model_filenames.c", "title_mp_model_filenames_data"),
        "mCardErrors": ("src/overlays/title/data/title_card_errors_pointer.c", "title_card_errors_pointer_data"),
        "mMpSetupGlobals": ("src/overlays/title/data/title_mp_setup_globals.c", "title_mp_setup_globals_data"),
        "mFilenameLettersPointers": ("src/overlays/title/data/title_filename_letter_pointers.c", "title_filename_letter_pointers_data"),
        "titleQueryNamerState": ("src/overlays/title/data/title_query_namer_state.c", "title_query_namer_state_data"),
    }
    objects = json.loads(DATA_OBJECTS.read_text(encoding="utf-8"))
    result.extend(overlay_data_units(code, data, data_rebuilders, objects))
    mission_c = mission_functions()
    for overlay in mission_scopes():
        result.extend(mission_code_units(overlay, [
            row for row in mission_c if row["target_file"] == overlay["file"]]))
        if overlay["data"]:
            result.extend(mission_data_units(overlay, objects))
            if "compiler_rdata" in overlay:
                result.append(mission_switch_unit(overlay, mission_c))
    return result


def mission_switch_unit(overlay, functions):
    """Credit a reviewed switch table separately from its owner's instructions."""
    table = overlay["compiler_rdata"]
    start, end = int(table["start"], 16), int(table["end"], 16)
    occupied = [(lo, hi) for _, lo, hi in mission_code_intervals(overlay)]
    occupied.extend((int(r["start"], 16), int(r["end"], 16))
                    for r in [overlay["data"], *overlay.get("additional_data", [])])
    owners = [r for r in functions if r["name"] == table["owner"]
              and r["target_file"] == overlay["file"]]
    if (len(owners) != 1 or not 0 <= start < end <= overlay["file_size"] or (start | end) & 3
            or any(start < hi and lo < end for lo, hi in occupied)):
        raise ValueError(f"Invalid mission switch table range or owner: {overlay['id']}")
    owner = owners[0]
    code = int(owner["address"], 16)
    address = code - int(owner["target_file_offset"], 16) + start
    if (owner["target_file_sha256"] != overlay["file_sha256"]
            or not owner["source_path"].endswith(".c")
            or int(owner.get("rdata_address", "0"), 16) != address
            or owner.get("rdata_sha256") != table["sha256"]):
        raise ValueError(f"Mission switch table differs from owner: {owner['name']}")
    return {"name": owner["name"] + "_rdata", "file": overlay["file"],
            "file_offset": start, "size": end - start, "target_sha256": table["sha256"],
            "category": "overlay_data", "kind": "data", "recovered": True, "symbols": [],
            "source_path": owner["source_path"], "manifest": MISSION_FUNCTIONS.stem,
            "owner": owner["name"], "owner_address": code, "owner_size": owner["size"],
            "owner_sha256": owner["target_sha256"], "address": address}


def mission_id_unit(overlay, objects):
    """One identity word per distinct mission, regardless of archive placements."""
    return mission_data_units(overlay, objects)[0]


def mission_data_units(overlay, objects):
    """Bind each reviewed mission data range to its own complete source object."""
    filename = overlay["file"]
    ranges = [overlay["data"], *overlay.get("additional_data", [])]
    info = objects["files"].get(filename)
    rows = [obj for obj in objects["objects"] if obj["file"] == filename]
    if info is not None or rows:
        if (not info or info["input"] != overlay["input"]
                or info["sha256"] != overlay["file_sha256"]
                or len(info["sections"]) != len(ranges) or len(rows) != len(ranges)):
            raise ValueError(f"Invalid mission data ownership: {filename}")
        rows.sort(key=lambda row: int(row["file_offset"], 16))
    units = []
    previous = 0
    code = mission_code_intervals(overlay)
    first = min(lo for _, lo, _ in code)
    last = max(hi for _, _, hi in code)
    for index, interval in enumerate(ranges):
        start, end = int(interval["start"], 16), int(interval["end"], 16)
        kind = interval.get("section", "data")
        if ((index == 0 and (start, end, kind) != (0, 4, "data"))
                or kind not in ("rdata", "data")
                or (kind == "rdata" and end > first)
                or (index and kind == "data" and start < last)
                or not previous <= start < end <= overlay["file_size"]):
            raise ValueError(f"Invalid mission data interval: {filename}")
        previous = end
        suffix = f"_{start:05X}" if index else ""
        unit = {"name": f"UnrecoveredMission_{overlay['id']}_Data{suffix}", "file": filename,
                "file_offset": start, "size": end - start, "target_sha256": interval["sha256"],
                "category": "overlay_data", "kind": "data", "recovered": False, "symbols": []}
        if info:
            section, row = info["sections"][index], rows[index]
            source = Path(row["source_path"])
            address = int(info["load_address"], 16) + start
            labels = [int(value, 16) for value in row["symbols"].values()]
            if (section["section"] != kind or int(section["start"], 16) != start
                    or int(section["end"], 16) != end or row["section"] != kind or "parts" in row
                    or int(row["file_offset"], 16) != start or row["size"] != end - start
                    or row["target_sha256"] != interval["sha256"]
                    or int(row["address"], 16) != address or address not in labels
                    or len(labels) != len(set(labels)) or (index == 0 and len(labels) != 1)
                    or any(not address <= label < address + end - start for label in labels)
                    or source.parent != Path("src/data/overlay") or source.suffix != ".c"
                    or not (ROOT / source).is_file()):
                raise ValueError(f"Invalid mission data object: {filename}")
            unit.update(name=row["name"], source_path=row["source_path"],
                        manifest="overlay_data", recovered=True)
        units.append(unit)
    return units


def check_title_storage(data, info):
    """The directory buffer belongs to BSS, with one alignment word before it."""
    storage = [(r["start"], r["end"]) for r in data["confirmed_bss"] if r["file"] == "TITLE.OVL"]
    last = [r["end"] for r in data["confirmed_data"]
            if r["file"] == "TITLE.OVL" and r.get("name") == "mTitleCheatKeys"]
    bss = int(info["bss_start"], 16)
    if (storage != [(0xB7C8, 0xCF28)] or bss != storage[0][0]
            or int(info["load_address"], 16) + bss != 0x80157118
            or last != [0xB7C4] or max(int(s["end"], 16) for s in info["sections"]) != last[0]):
        raise ValueError("TITLE data must stop before alignment and mFileList BSS")


def overlay_data_units(code, data, data_rebuilders, objects):
    """Partition standalone and BNR data. Mission ID ownership is checked separately."""
    missions = {row["file"] for row in mission_scopes() if row["data"]}
    overlay_files = {row["file"]: row for row in code["overlays"]}
    if not set(overlay_files) <= set(objects["files"]):
        raise ValueError("Overlay data manifest must list every retail overlay")
    # OBJ_*.BNR modules may add data ranges after their reviewed code interval.
    for row in mission_scopes():
        if row["file"].startswith("BNR/") and row["file"] in objects["files"]:
            overlay_files[row["file"]] = {"sha256": row["file_sha256"],
                                          "code_start": row["code"]["start"],
                                          "code_end": row["code"]["end"]}
    if set(objects["files"]) - missions != set(overlay_files):
        raise ValueError("Overlay data manifest lists an unknown file")
    built = []
    for section in data["confirmed_data"]:
        filename, start, end = (f"BIN/{section['file']}", section["start"], section["end"])
        if filename not in overlay_files or section["section"] != "data" or end <= start:
            raise ValueError("Invalid confirmed overlay data scope")
        if section.get("name") in data_rebuilders:
            built.append({"name": section["name"], "file": filename, "file_offset": start,
                          "size": end - start, "target_sha256": section["sha256"],
                          "source_path": data_rebuilders[section["name"]][0],
                          "manifest": data_rebuilders[section["name"]][1]})
    if data["matched_data_bytes"] != sum(row["size"] for row in built):
        raise ValueError("Overlay matched data differs from source-backed ranges")
    if len({row["name"] for row in objects["objects"]}) != len(objects["objects"]):
        raise ValueError("Duplicate overlay data object name")
    for row in objects["objects"]:
        if row["file"] in missions:
            continue
        built.append({"name": row["name"], "file": row["file"],
                      "file_offset": int(row["file_offset"], 16), "size": row["size"],
                      "target_sha256": row["target_sha256"], "source_path": row["source_path"],
                      "manifest": "overlay_data"})
    result, seen = [], set()
    for filename in sorted(overlay_files, key=lambda name: list(overlay_files).index(name)):
        info = objects["files"][filename]
        if filename == "BIN/TITLE.OVL":
            check_title_storage(data, info)
        if info["sha256"] != overlay_files[filename]["sha256"]:
            raise ValueError(f"Overlay data manifest targets another {filename}")
        code_start = int(overlay_files[filename]["code_start"], 16)
        code_end = int(overlay_files[filename]["code_end"], 16)
        stem = Path(filename).stem
        inside = sorted((row for row in built if row["file"] == filename),
                        key=lambda row: row["file_offset"])
        for section in info["sections"]:
            start, end = int(section["start"], 16), int(section["end"], 16)
            if end <= start or max(start, code_start) < min(end, code_end):
                raise ValueError(f"Invalid {stem} data section range")
            cursor = start
            for row in [row for row in inside if start <= row["file_offset"] < end] + [None]:
                next_offset = row["file_offset"] if row else end
                if next_offset < cursor or (row and next_offset + row["size"] > end):
                    raise ValueError(f"Overlapping or out-of-section overlay data: {row and row['name']}")
                if next_offset > cursor:
                    result.append({"name": f"{stem}_{section['section'].title()}_{cursor:05X}_{next_offset:05X}",
                                   "file": filename, "file_offset": cursor,
                                   "size": next_offset - cursor, "category": "overlay_data",
                                   "kind": "data", "recovered": False, "symbols": []})
                    cursor = next_offset
                if row:
                    if row["name"] in seen:
                        raise ValueError(f"Duplicate overlay data object: {row['name']}")
                    seen.add(row["name"])
                    result.append({**row, "category": "overlay_data", "kind": "data",
                                   "recovered": True, "symbols": []})
                    cursor = next_offset + row["size"]
            if cursor != end:
                raise ValueError(f"{stem} data section partition is incomplete")
    if len(seen) != len(built):
        raise ValueError("A source-built overlay data object lies outside the scoped sections")
    return result


def verify_overlay_inputs(executable):
    """Check every overlay in the supplied retail disc before report staging."""
    code, data = scopes()
    if executable.name not in {"SCUS_944.51", "SCUS_944.92"}:
        raise ValueError("Expected a retail executable beside BIN/*.OVL")
    binaries = {}
    for overlay in code["overlays"]:
        path = executable.parent / overlay["file"]
        raw = path.read_bytes()
        if sha256(raw) != overlay["sha256"]:
            raise ValueError(f"Retail overlay fingerprint changed: {path}")
        start, end = int(overlay["code_start"], 16), int(overlay["code_end"], 16)
        if end > len(raw) or sha256(raw[start:end]) != overlay["code_sha256"]:
            raise ValueError(f"Retail overlay code fingerprint changed: {path}")
        alignment_fill(overlay, raw)
        metadata = data["retail_files"][path.name]
        if len(raw) != metadata["size"] or sha256(raw) != metadata["sha256"]:
            raise ValueError(f"Overlay data inventory differs: {path}")
        binaries[overlay["file"]] = raw
    for overlay in mission_scopes():
        path = ROOT / overlay["input"]
        raw = path.read_bytes()
        if len(raw) != overlay["file_size"] or sha256(raw) != overlay["file_sha256"]:
            raise ValueError(f"Mission overlay fingerprint changed: {path}")
        for interval, start, end in mission_code_intervals(overlay):
            if sha256(raw[start:end]) != interval["sha256"]:
                raise ValueError(f"Mission code scope fingerprint changed: {path} at {start:#x}")
        if interval := overlay["data"]:
            start, end = (int(interval[key], 16) for key in ("start", "end"))
            if sha256(raw[start:end]) != interval["sha256"]:
                raise ValueError(f"Mission data scope fingerprint changed: {path}")
        binaries[overlay["file"]] = raw
    for unit in expected_overlay_units():
        raw = binaries[unit["file"]]
        length = unit.get("allocation_size", unit["size"])
        payload = raw[unit["file_offset"]:unit["file_offset"] + length]
        if len(bnr_storage.code_view(unit, payload)) != unit["size"]:
            raise ValueError(f"Overlay unit exceeds file: {unit['name']}")
        if "target_sha256" in unit and sha256(payload) != unit["target_sha256"]:
            raise ValueError(f"Overlay unit fingerprint changed: {unit['name']}")
    return binaries
