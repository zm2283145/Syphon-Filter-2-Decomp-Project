"""Stage and verify the retail code/data objdiff report for ByteMatch."""

import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
from pathlib import Path, PurePosixPath

import particle_storage


ROOT = Path(__file__).resolve().parents[1]
CONFIG_PATH = ROOT / "config/bytematch.json"
CALL_TARGETS_PATH = ROOT / "config/retail_call_targets.json"
SDK_RANGES_PATH = ROOT / "config/sdk_ranges.json"
MAIN_CODE_EXCLUSIONS_PATH = ROOT / "config/main_code_exclusions.json"


def sdk_ranges(config):
    """Sony library code ranges inside retail .text (a view of main_code)."""
    document = json.loads(SDK_RANGES_PATH.read_text(encoding="utf-8"))
    start, end, _ = scope(config)
    if (document.get("version") != config["version"]
            or document.get("target_executable_sha256") != config["target_executable_sha256"]):
        raise ValueError("SDK ranges do not target the configured retail executable")
    ranges, cursor = [], start
    for row in document["ranges"]:
        low, high = int(row["start"], 16), int(row["end"], 16)
        if low < cursor or high <= low or high > end or (low | high) & 3:
            raise ValueError("SDK ranges must be sorted, disjoint and inside retail .text")
        ranges.append((low, high))
        cursor = high
    return ranges


def main_code_exclusions(config):
    """Non-code ranges inside retail .text left out of the main_code denominator."""
    document = json.loads(MAIN_CODE_EXCLUSIONS_PATH.read_text(encoding="utf-8"))
    start, end, _ = scope(config)
    if document.get("version") != config["version"]:
        raise ValueError("Main-code exclusions do not target the configured retail executable")
    ranges, cursor = [], start
    for row in document["ranges"]:
        low, high = int(row["start"], 16), int(row["end"], 16)
        if (low < cursor or high <= low or high > end or (low | high) & 3
                or row["size"] != high - low or len(row["sha256"]) != 64):
            raise ValueError("Main-code exclusions must be sorted, disjoint and inside retail .text")
        ranges.append((low, high, row["sha256"]))
        cursor = high
    return ranges


def main_code_total(config):
    start, end, _ = scope(config)
    return end - start - sum(high - low for low, high, _ in main_code_exclusions(config))


def in_sdk(address, size, ranges):
    inside = [low <= address and address + size <= high for low, high in ranges]
    if not any(inside) and any(max(low, address) < min(high, address + size)
                               for low, high in ranges):
        raise ValueError(f"Unit at 0x{address:08X} straddles an SDK range boundary")
    return any(inside)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def source_digest():
    digest = hashlib.sha256()
    tracked = subprocess.check_output(
        ["git", "ls-files", "-z", "--", "src", "include", "config", "tools"],
        cwd=ROOT).split(b"\0")
    paths = [ROOT / os.fsdecode(path) for path in tracked if path]
    # Case-sensitive POSIX order, identical on Windows and Linux checkouts.
    for path in sorted(paths, key=lambda item: item.relative_to(ROOT).as_posix()):
        relative = path.relative_to(ROOT).as_posix()
        if "progress" in path.relative_to(ROOT).parts or path.suffix == ".pyc":
            continue
        data = path.read_bytes().replace(b"\r\n", b"\n")
        digest.update(relative.encode() + b"\0" + bytes.fromhex(sha256(data)))
    return digest.hexdigest()


def scope(config):
    start, end, expected_hash = (
        config.get("code_start"), config.get("code_end_exclusive"),
        config.get("code_sha256")
    )
    if not (start and end and expected_hash):
        raise ValueError("Retail main-code range and hash are not established yet")
    start, end = int(start, 16), int(end, 16)
    if start < 0x80010000 or end <= start or (start | end) & 3:
        raise ValueError("Invalid four-byte-aligned code range")
    return start, end, expected_hash


def scan_direct_call_targets(raw, config):
    """Collect in-scope MIPS JAL destinations; a lower-bound entry inventory."""
    start, end, _ = scope(config)
    load = struct.unpack_from("<I", raw, 0x18)[0]
    code = raw[2048 + start - load:2048 + end - load]
    targets = set()
    for offset in range(0, len(code), 4):
        instruction = struct.unpack_from("<I", code, offset)[0]
        if instruction >> 26 != 3:  # JAL
            continue
        pc = start + offset
        target = ((pc + 4) & 0xF0000000) | ((instruction & 0x03FFFFFF) << 2)
        if start <= target < end:
            targets.add(target)
    return sorted(targets)


def call_targets(config):
    inventory = json.loads(CALL_TARGETS_PATH.read_text(encoding="utf-8"))
    start, end, code_hash = scope(config)
    if (inventory.get("version") != config["version"]
            or inventory.get("code_sha256") != code_hash
            or inventory.get("method") != "unique_in_scope_mips_jal_destinations"):
        raise ValueError("Call-target inventory is not for this retail code scope")
    addresses = [int(value, 16) for value in inventory["addresses"]]
    if (addresses != sorted(set(addresses))
            or not all(start <= address < end and address % 4 == 0
                       for address in addresses)):
        raise ValueError("Call-target inventory is unsorted or outside retail .text")
    return addresses


def expected_units(config):
    """Partition retail .text into exact functions and call-target subdivisions."""
    start, end, _ = scope(config)
    targets = call_targets(config)
    functions = []
    names = set()
    for manifest_name in ("shared_functions", "sf2_functions", "sdk_functions"):
        manifest = json.loads((ROOT / "config" / f"{manifest_name}.json").read_text())
        if (manifest["version"] != config["version"]
                or manifest["target_executable_sha256"] != config["target_executable_sha256"]):
            raise ValueError(f"{manifest_name} does not target the configured retail EXE")
        for function in manifest["functions"]:
            if function.get("scope", "main_core") != "main_core":
                continue
            name = function["name"]
            if name in names:
                raise ValueError(f"Duplicate recovered function: {name}")
            names.add(name)
            functions.append({
                "name": name, "address": int(function["address"], 16),
                "size": function["size"],
                "source_path": function.get("source_path", f"config/{manifest_name}.json"),
                "target_sha256": function["target_sha256"],
                "manifest": manifest_name, "recovered": True,
                "symbols": [{"name": name, "offset": 0, "size": function["size"]}],
            })
    functions.sort(key=lambda item: item["address"])
    units = []
    cursor = start

    sdk = sdk_ranges(config)
    excluded = [(low, high) for low, high, _ in main_code_exclusions(config)]
    cuts = sorted({point for low, high in sdk + excluded for point in (low, high)})

    def add_gap(gap_start, gap_end):
        if any(low <= gap_start and gap_end <= high for low, high in excluded):
            return
        inner = [point for point in cuts if gap_start < point < gap_end]
        if inner:
            for low, high in zip([gap_start] + inner, inner + [gap_end]):
                add_gap(low, high)
            return
        entries = [gap_start] + [address for address in targets
                                 if gap_start < address < gap_end]
        symbols = [{"name": f"Unknown_{address:08X}",
                    "offset": address - gap_start, "size": next_address - address}
                   for address, next_address in zip(entries, entries[1:] + [gap_end])]
        units.append({
            "name": f"Unrecovered_{gap_start:08X}_{gap_end:08X}",
            "address": gap_start, "size": gap_end - gap_start,
            "recovered": False, "symbols": symbols,
            "sdk": in_sdk(gap_start, gap_end - gap_start, sdk),
        })

    for function in functions:
        address, size = function["address"], function["size"]
        overlaps = [(low, high) for low, high in excluded
                    if max(low, address) < min(high, address + size)]
        if function["name"] == particle_storage.OWNER:
            particle_storage.project(function, overlaps)
        elif overlaps:
            raise ValueError(f"Function inside an excluded non-code range: {function['name']}")
        function["sdk"] = in_sdk(address, size, sdk)
        if (address < cursor or address + size > end or (address | size) & 3):
            raise ValueError(f"Overlapping or out-of-scope function: {function['name']}")
        if cursor < address:
            add_gap(cursor, address)
        units.append(function)
        cursor = address + size
    if cursor < end:
        add_gap(cursor, end)
    if sum(unit["size"] for unit in units) != main_code_total(config):
        raise ValueError("Code units do not cover the configured retail .text")
    return units


def verify_target(path, config):
    raw = path.read_bytes()
    if not raw.startswith(b"PS-X EXE") or sha256(raw) != config["target_executable_sha256"]:
        raise ValueError("Target is not the configured NTSC-U retail executable")
    load, payload_size = struct.unpack_from("<II", raw, 0x18)
    start, end, expected_hash = scope(config)
    if start < load or end > load + payload_size or len(raw) < 2048 + payload_size:
        raise ValueError("Configured code range lies outside the PS-X payload")
    code = raw[2048 + start - load:2048 + end - load]
    if sha256(code) != expected_hash:
        raise ValueError("Configured main-code hash does not match retail target")
    for low, high, digest in main_code_exclusions(config):
        if sha256(raw[2048 + low - load:2048 + high - load]) != digest:
            raise ValueError(f"Excluded range 0x{low:08X} does not match retail target")
    return main_code_total(config)


# These US views partition existing units by identity, never by their current
# link result. The module's 32-byte local function and data keep their proofs.
LEGACY_SCENERY = {
    "OBJ_SCEN_0000": 912, "OBJ_SCEN_0390": 464,
    "OBJ_SCEN_0560": 64, "OBJ_SCEN_05C0": 1560,
}
US_VIEWS = {
    "us_code_nonlegacy": "US code excluding four legacy scenery functions",
    "legacy_scenery": "Legacy TRAIN scenery code (four functions)",
    "native_data": "US native data (excludes interpreted level scripts)",
}


def us_view(name, size, categories):
    if name in LEGACY_SCENERY:
        if (size != LEGACY_SCENERY[name] or "overlay_obj_scen" not in categories
                or "overlay_code" not in categories):
            raise ValueError(f"Unexpected legacy scenery unit: {name}")
        return "legacy_scenery"
    if "main_code" in categories or "overlay_code" in categories:
        return "us_code_nonlegacy"
    if "main_data" in categories or "overlay_data" in categories:
        return "native_data"
    if "level_scripts" not in categories:
        raise ValueError(f"Unclassified US unit: {name}")
    return None


def add_us_views(report):
    """Tag the original US objdiff units without changing their byte or link credit."""
    groups = {key: [] for key in US_VIEWS}
    for unit in report["units"]:
        categories = unit["metadata"]["progress_categories"]
        view = us_view(unit["name"], int(unit["measures"].get("total_code", 0)), categories)
        if view:
            categories.append(view)
            groups[view].append(unit["measures"])
    for key, members in groups.items():
        def total(field):
            return sum(int(m.get(field, 0)) for m in members)

        kind = "data" if key == "native_data" else "code"
        size = total("total_" + kind)
        if not size:
            raise ValueError(f"Empty US view: {key}")
        weighted = sum(int(m["total_" + kind]) * m["fuzzy_match_percent"] for m in members)
        measures = {"total_units": len(members), "fuzzy_match_percent": weighted / size}
        for field in ("code", "data", "functions"):
            count, matched = total("total_" + field), total("matched_" + field)
            if count:
                value = int if field == "functions" else str
                measures["total_" + field] = value(count)
                measures["matched_" + field] = value(matched)
            measures["matched_" + field + "_percent"] = 100 * matched / count if count else 100.0
        report["categories"].append(dict(id=key, name=US_VIEWS[key], measures=measures))


def validate_report(report, expected_total, config):
    from overlay_progress import (category_membership, expected_overlay_units,
                                  progress_categories)
    from main_data_progress import expected_main_data_units
    from level_script_progress import expected_level_script_units

    if not isinstance(report, dict) or not isinstance(report.get("version"), int):
        raise ValueError("Expected a versioned objdiff JSON report")
    measures = report.get("measures", {})
    total = int(measures.get("total_code", -1))
    matched = int(measures.get("matched_code", -1))
    overlay = (expected_overlay_units() + expected_main_data_units()
               + expected_level_script_units())
    overlay_code = [unit for unit in overlay if unit["kind"] == "code"]
    overlay_data = [unit for unit in overlay if unit["kind"] == "data"]
    expected_code = expected_total + sum(unit["size"] for unit in overlay_code)
    expected_data = sum(unit["size"] for unit in overlay_data)
    expected_matched_data = sum(unit["size"] for unit in overlay_data if unit["recovered"])
    if total != expected_code or not 0 <= matched <= total:
        raise ValueError("Objdiff code totals do not match the configured retail scope")
    if (int(measures.get("total_data", -1)) != expected_data
            or int(measures.get("matched_data", -1)) != expected_matched_data
            or abs(float(measures.get("matched_data_percent", -1)) -
                   100 * expected_matched_data / expected_data) > 0.01):
        raise ValueError("Objdiff data totals do not match the main and overlay data scope")
    units = report.get("units")
    expected = [{**unit, "kind": "code", "category": "main_code"}
                for unit in expected_units(config)] + overlay
    if not isinstance(units, list) or len(units) != len(expected):
        raise ValueError("Objdiff report does not cover every retail code/data unit")
    if not LEGACY_SCENERY.keys() <= {u["name"] for u in expected}:
        raise ValueError("Missing legacy scenery code")

    def memberships(unit):
        categories = category_membership(unit)
        view = us_view(unit["name"], unit["size"], categories)
        return categories + ([view] if view else [])

    planned_categories = [memberships(unit) for unit in expected]
    expected_function_count = sum(len(unit["symbols"]) for unit in expected)
    expected_matched_functions = sum(unit["recovered"] and unit["kind"] == "code"
                                     for unit in expected)
    if (int(measures.get("total_functions", -1)) != expected_function_count
            or int(measures.get("matched_functions", -1)) != expected_matched_functions):
        raise ValueError("Report function inventory differs from retail call targets")
    for unit, planned, views in zip(units, expected, planned_categories, strict=True):
        if not isinstance(unit, dict) or unit.get("name") != planned["name"]:
            raise ValueError("Objdiff unit names or order differ from the retail partition")
        measures = unit.get("measures", {})
        if (int(measures.get("total_code" if planned["kind"] == "code"
                             else "total_data", -1)) != planned["size"]
                or int(measures.get("matched_code", 0)) !=
                (planned["size"] if planned["recovered"] and planned["kind"] == "code" else 0)
                or int(measures.get("matched_data", -1 if planned["kind"] == "data" else 0)) !=
                (planned["size"] if planned["recovered"] and planned["kind"] == "data" else 0)
                or (planned["kind"] == "data" and
                    float(measures.get("matched_data_percent", -1)) !=
                    (100.0 if planned["recovered"] else 0.0))
                or int(measures.get("total_functions", 0)) != len(planned["symbols"])
                or int(measures.get("matched_functions", 0)) !=
                (1 if planned["recovered"] and planned["kind"] == "code" else 0)):
            raise ValueError(f"Incorrect matched bytes for {planned['name']}")
        actual_symbols = unit.get("functions", [])
        if (len(actual_symbols) != len(planned["symbols"])
                or [(symbol.get("name"), int(symbol.get("size", -1)))
                    for symbol in actual_symbols] !=
                [(symbol["name"], symbol["size"]) for symbol in planned["symbols"]]):
            raise ValueError(f"Incorrect function entries for {planned['name']}")
        metadata = unit.get("metadata", {})
        if metadata.get("progress_categories") != views:
            raise ValueError(f"Incorrect progress category for {planned['name']}")
        if planned["recovered"]:
            source = metadata.get("source_path")
            if source != planned["source_path"]:
                raise ValueError(f"Incorrect source path for {planned['name']}")
            relative = PurePosixPath(source.replace("\\", "/"))
            candidate = ROOT.joinpath(*relative.parts)
            if (relative.is_absolute() or ".." in relative.parts
                    or not candidate.resolve().is_relative_to(ROOT.resolve())
                    or not candidate.exists()):
                raise ValueError("Unit source_path must exist inside this repository")
        elif metadata.get("source_path") or not metadata.get("auto_generated"):
            raise ValueError("Unrecovered region must not claim an authored source")
    if matched != sum(unit["size"] for unit in expected
                      if unit["recovered"] and unit["kind"] == "code"):
        raise ValueError("Report matched-code total differs from exact recovered functions")

    categories = report.get("categories")
    identities = progress_categories() + [dict(id=k, name=v) for k, v in US_VIEWS.items()]
    if not isinstance(categories, list) or len(categories) != len(identities):
        raise ValueError("Objdiff report lacks the supported progress categories")
    for category, identity in zip(categories, identities):
        category_id = identity["id"]
        selected = [unit for unit, views in zip(expected, planned_categories, strict=True)
                    if category_id in views]
        code_bytes = sum(unit["size"] for unit in selected if unit["kind"] == "code")
        matched_bytes = sum(unit["size"] for unit in selected
                            if unit["kind"] == "code" and unit["recovered"])
        data_bytes = sum(unit["size"] for unit in selected if unit["kind"] == "data")
        matched_data = sum(unit["size"] for unit in selected
                           if unit["kind"] == "data" and unit["recovered"])
        values = category.get("measures", {})
        if category_id in US_VIEWS:
            total_functions = sum(len(u["symbols"]) for u in selected)
            matched_functions = sum(u["kind"] == "code" and u["recovered"] for u in selected)
            if (int(values.get("total_functions", 0)) != total_functions
                    or int(values.get("matched_functions", 0)) != matched_functions):
                raise ValueError(f"Incorrect {category_id} function inventory")
        if (category.get("id") != category_id or category.get("name") != identity["name"]
                or int(values.get("total_code", 0)) != code_bytes
                or int(values.get("matched_code", 0)) != matched_bytes
                or int(values.get("total_data", 0)) != data_bytes
                or int(values.get("matched_data", -1 if data_bytes else 0)) != matched_data
                or int(values.get("total_units", -1)) != len(selected)
                or (data_bytes and abs(float(values.get("matched_data_percent", -1)) -
                                    100 * matched_data / data_bytes) > 0.01)):
            raise ValueError(f"Incorrect {category_id} category totals")

    def metadata_only(value):
        if isinstance(value, dict):
            for key, child in value.items():
                if key.lower() in {"instructions", "raw_bytes", "binary", "source_code", "base64"}:
                    raise ValueError("Report must contain metadata, not game code or binaries")
                metadata_only(child)
        elif isinstance(value, list):
            for child in value:
                metadata_only(child)

    metadata_only(report)


def native_report(report):
    """Keep every native unit, including unlinked ones, after full report validation."""
    from level_script_progress import expected_level_script_units

    scripts = {row["name"]: row["size"] for row in expected_level_script_units()}
    units = []
    for unit in report["units"]:
        tags = unit["metadata"]["progress_categories"]
        if "level_scripts" not in tags:
            units.append(unit)
            continue
        if (tags != ["level_scripts"] or unit["metadata"].get("complete")
                or int(unit["measures"].get("total_code", 0))
                or scripts.pop(unit["name"], None) != int(unit["measures"]["total_data"])):
            raise ValueError(f"Invalid interpreted unit: {unit['name']}")
    if scripts:
        raise ValueError("Incomplete script inventory")

    def data_bytes(field):
        return sum(int(u["measures"].get(field, 0)) for u in units)

    measures = dict(report["measures"])
    total = data_bytes("total_data")
    matched = data_bytes("matched_data")
    linked = sum(int(u["measures"].get("total_data", 0))
                 for u in units if u["metadata"].get("complete"))
    if (not total or linked != int(measures["complete_data"])
            or data_bytes("total_code") != int(measures["total_code"])
            or sum(bool(u["metadata"].get("complete")) for u in units) != measures["complete_units"]):
        raise ValueError("Native report would change link credit or code scope")
    measures.update(total_units=len(units), total_data=str(total), matched_data=str(matched),
                    matched_data_percent=100 * matched / total, complete_data_percent=100 * linked / total)
    categories = [c for c in report["categories"] if c["id"] != "level_scripts"]
    return dict(report, measures=measures, units=units, categories=categories)


def module_measures(units):
    """Sum objdiff v2 measures without rounding partially linked modules."""
    result = {"total_units": len(units),
              "complete_units": sum(bool(u["metadata"].get("complete")) for u in units)}
    for kind in ("code", "data", "functions"):
        for field in ("total", "matched", "complete"):
            if kind == "functions" and field == "complete":
                continue
            key = f"{field}_{kind}"
            value = sum(int(u["measures"].get(key, 0)) for u in units)
            result[key] = value if kind == "functions" else str(value)
            total = int(result[f"total_{kind}"])
            if field != "total":
                result[key + "_percent"] = 100 * value / total if total else 100
    code = int(result["total_code"])
    weighted = sum(int(u["measures"].get("total_code", 0)) *
                   u["measures"].get("fuzzy_match_percent", 0) for u in units)
    result["fuzzy_match_percent"] = weighted / code if code else 100
    return result


def module_report(native):
    """Project validated native allocations onto their game source files."""
    groups = {}
    for unit in native["units"]:
        path = unit["metadata"].get("source_path", "")
        # SDK inventories and tool paths are evidence, not game modules.
        key = path if path.startswith("src/") else unit["name"]
        groups.setdefault(key, []).append(unit)

    # A category can only select whole tiles. Keep split filters in MAIN.
    split = set()
    for members in groups.values():
        tags = [set(u["metadata"]["progress_categories"]) for u in members]
        split.update(set.union(*tags) - set.intersection(*tags))

    units = []
    for name, members in groups.items():
        meta = dict(members[0]["metadata"])
        if len(members) > 1 and any(u["metadata"].get("source_path") != name for u in members):
            raise ValueError(f"Ambiguous module identity: {name}")
        meta["progress_categories"] = [t for t in meta["progress_categories"] if t not in split]
        meta["complete"] = all(u["metadata"].get("complete") for u in members)
        measures = module_measures(members)
        measures.update(total_units=1, complete_units=int(meta["complete"]))
        units.append({"name": name, "metadata": meta, "measures": measures,
                      "sections": [s for u in members for s in u.get("sections", [])],
                      "functions": [f for u in members for f in u.get("functions", [])]})

    def recount(original, selected):
        summed = module_measures(selected)
        for key, value in summed.items():
            if not key.endswith(("_units", "_percent")) and int(value) != int(original.get(key, 0)):
                raise ValueError(f"Module projection changed {key}")
        return dict(original, total_units=summed["total_units"], complete_units=summed["complete_units"])

    categories = []
    for category in native["categories"]:
        if category["id"] not in split:
            selected = [u for u in units if category["id"] in u["metadata"]["progress_categories"]]
            categories.append(dict(category, measures=recount(category["measures"], selected)))
    return dict(native, units=units, categories=categories, measures=recount(native["measures"], units))


def prepare(config):
    from overlay_progress import BNR_SCOPE
    from overlay_progress import CODE_SCOPE, DATA_SCOPE, MISSION_SCOPE
    from main_data_progress import MAIN_DATA_OBJECTS, MAIN_DATA_SCOPE
    from level_script_progress import LEVEL_SCRIPT_SCOPE

    version = config["version"]
    folder = ROOT / config["report_directory"] / version
    report_path = folder / "report.json"
    if not report_path.exists():
        return None
    if not config["matching_build_ready"]:
        raise ValueError("A report exists but the matching build is marked unready")
    start, end, expected_code_hash = scope(config)
    raw = report_path.read_bytes()
    provenance = json.loads((folder / "provenance.json").read_text())
    if provenance != {
        "report_sha256": sha256(raw),
        "source_digest": source_digest(),
        "target_executable_sha256": config["target_executable_sha256"],
        "code_start": f"0x{start:08X}",
        "code_end_exclusive": f"0x{end:08X}",
        "code_sha256": expected_code_hash,
        "overlay_code_scope_sha256": sha256(CODE_SCOPE.read_bytes()),
        "overlay_data_scope_sha256": sha256(DATA_SCOPE.read_bytes()),
        "mission_overlay_scope_sha256": sha256(MISSION_SCOPE.read_bytes()),
        "bnr_module_scope_sha256": sha256(BNR_SCOPE.read_bytes()),
        "main_data_scope_sha256": sha256(MAIN_DATA_SCOPE.read_bytes()),
        "main_data_objects_sha256": sha256(MAIN_DATA_OBJECTS.read_bytes()),
        "level_script_scope_sha256": sha256(LEVEL_SCRIPT_SCOPE.read_bytes()),
    }:
        raise ValueError("Staged report provenance is stale or incomplete")
    validate_report(json.loads(raw), main_code_total(config), config)
    output = ROOT / "local/build/bytematch" / version
    output.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(report_path, output / "report.json")
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ci", action="store_true")
    parser.add_argument("--stage-report", type=Path)
    parser.add_argument("--target-exe", type=Path)
    parser.add_argument("--scan-calls", action="store_true",
                        help="Build the metadata-only retail JAL target inventory")
    args = parser.parse_args()
    config = json.loads(CONFIG_PATH.read_text())
    if args.scan_calls:
        if not args.target_exe:
            parser.error("--scan-calls requires --target-exe")
        verify_target(args.target_exe, config)
        addresses = scan_direct_call_targets(args.target_exe.read_bytes(), config)
        CALL_TARGETS_PATH.write_text(json.dumps({
            "version": config["version"],
            "code_sha256": scope(config)[2],
            "method": "unique_in_scope_mips_jal_destinations",
            "addresses": [f"0x{address:08X}" for address in addresses],
        }, indent=2) + "\n", encoding="utf-8")
        print(f"Recorded {len(addresses)} unique in-scope retail JAL destinations")
        return
    if args.stage_report:
        from overlay_progress import BNR_SCOPE
        from overlay_progress import (CODE_SCOPE, DATA_SCOPE, MISSION_SCOPE,
                                      verify_overlay_inputs)
        from main_data_progress import (MAIN_DATA_OBJECTS, MAIN_DATA_SCOPE,
                                        verify_main_data_inputs)
        from level_script_progress import LEVEL_SCRIPT_SCOPE, verify_level_script_inputs

        if not args.target_exe:
            parser.error("--stage-report requires --target-exe")
        if not config["matching_build_ready"]:
            raise ValueError("First establish the retail code scope and matching build")
        expected_total = verify_target(args.target_exe, config)
        verify_overlay_inputs(args.target_exe)
        verify_main_data_inputs(args.target_exe.read_bytes())
        verify_level_script_inputs()
        report = json.loads(args.stage_report.read_bytes())
        if not any(c["id"] in US_VIEWS for c in report["categories"]):
            add_us_views(report)
        validate_report(report, expected_total, config)
        raw = (json.dumps(report, indent=2, ensure_ascii=False) + "\n").encode()
        start, end, expected_code_hash = scope(config)
        folder = ROOT / config["report_directory"] / config["version"]
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "report.json").write_bytes(raw)
        provenance = {
            "report_sha256": sha256(raw),
            "source_digest": source_digest(),
            "target_executable_sha256": config["target_executable_sha256"],
            "code_start": f"0x{start:08X}",
            "code_end_exclusive": f"0x{end:08X}",
            "code_sha256": expected_code_hash,
            "overlay_code_scope_sha256": sha256(CODE_SCOPE.read_bytes()),
            "overlay_data_scope_sha256": sha256(DATA_SCOPE.read_bytes()),
            "mission_overlay_scope_sha256": sha256(MISSION_SCOPE.read_bytes()),
            "bnr_module_scope_sha256": sha256(BNR_SCOPE.read_bytes()),
            "main_data_scope_sha256": sha256(MAIN_DATA_SCOPE.read_bytes()),
            "main_data_objects_sha256": sha256(MAIN_DATA_OBJECTS.read_bytes()),
            "level_script_scope_sha256": sha256(LEVEL_SCRIPT_SCOPE.read_bytes()),
        }
        (folder / "provenance.json").write_bytes(
            (json.dumps(provenance, indent=2) + "\n").encode("utf-8")
        )
    output = prepare(config)
    ready = output is not None
    message = (f"ByteMatch artifact ready: {output}" if ready else
               "ByteMatch is registered; awaiting a genuine retail objdiff report.")
    print(message)
    if args.ci:
        if ready:
            # Keep the complete retail report intact for the second artifact.
            native = native_report(json.loads((output / "report.json").read_bytes()))
            for name, view in (("native", native), ("modules", module_report(native))):
                folder = output / name
                folder.mkdir(exist_ok=True)
                (folder / "report.json").write_text(
                    json.dumps(view, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        if os.environ.get("GITHUB_OUTPUT"):
            with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
                stream.write(f"ready={str(ready).lower()}\n")
        if os.environ.get("GITHUB_STEP_SUMMARY"):
            with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as stream:
                stream.write(message + "\n")


if __name__ == "__main__":
    main()
