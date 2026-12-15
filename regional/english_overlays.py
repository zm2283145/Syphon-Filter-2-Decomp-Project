"""Match the remaining English overlay data using the same source owners as US."""

from collections import defaultdict
from pathlib import Path
import json

from bootstrap_matching import ROOT
from match_shared import sha
import mission_data
import mission_matches as missions
import overlay_report
import english_sdk

HERE = Path(__file__).resolve().parent
OUTPUT = ROOT / "local/build/english-overlays"
PINS = HERE / "english_overlays.json"
# File offsets, logical section sizes, optional PAL definitions. Read-only MENU
# and MOVIE start four bytes earlier. TITLE's empty string moved into the tally
# formats. The last switch now ends exactly at the first instruction.
LAYOUT = {
    "InitRdata_00000": (0, 1376, None),
    "InitData_0FEF8": (0xFEF8, 818, None),
    "MenuRdata_00008": (4, 1104, None),
    "MenuData_08AE0": (0x8B2C, 1270, "english_menu_data.c"),
    "MovieRdata_00008": (4, 824, None),
    "TitleRdata_00008": (8, 1952, "english_title_rdata.c"),
    "TitleData_0ADA8": (0xAE3C, 1024, "english_card_headers.c"),
    "TitleData_0B484": (0xB518, 32, None),
}
BNR = {"OBJ_PARA", "OBJ_RAIN", "OBJ_SCEN", "OBJ_SNKF", "OBJ_SNOW", "OBJ_VEH"}


def title_offset(offset):
    """Relocate US TITLE labels relative to the start of the read-only section."""
    if offset == 0x790:
        return 0x6E4
    for start, delta in ((0x720, 16), (0x6DC, 12), (0x440, 0),
                         (0x3F8, 4), (0x280, -12), (0x118, 4), (0, 0)):
        if offset >= start:
            return offset + delta
    raise ValueError("Invalid TITLE offset")


def labels(obj, address):
    name = obj["name"]
    result = {}
    for symbol, old in obj["symbols"].items():
        offset = int(old, 16) - int(obj["address"], 16)
        if name == "MenuData_08AE0" and offset >= 0x4D4:
            offset += 4
        if name == "TitleRdata_00008":
            if symbol == "D_8014BD94":
                continue
            offset = title_offset(offset)
        result[symbol] = hex(address + offset)
    if name == "MenuData_08AE0":
        result["menuWordBeforeBuffers"] = hex(address + 0x4D4)
    if name == "TitleRdata_00008":
        result.update(titlePathFlag=hex(address + 0x118), titleExtraRect=hex(address + 0x3EC),
                      tallyLineBreak=hex(address + 0x6E0))
    return result


def references(obj, functions, base, revision, build):
    ro, _, overlay, bias = english_sdk.shifts(build)[1:]
    shift = bias + 4
    """Resolve references from reviewed placement and linked code, never table contents."""
    old_base = int(obj["address"], 16) - int(obj["file_offset"], 16)
    file = obj["file"]
    buffers = functions["menu_04AC4"]["linker_symbols"]
    result = {}
    for name, value in obj["external_symbols"].items():
        old = int(value, 16)
        offset = old - old_base
        if file == "BIN/INIT.OVL":
            # The prefix names MAIN/TITLE labels. INIT itself follows TITLE BSS.
            target = old + 0x230 + overlay - english_sdk.MOVIE_BASE + shift if offset < 0 else base + offset
        elif file == "BIN/MOVIE.OVL":
            target = base + offset + bias
        elif file == "BIN/MENU.OVL":
            base = overlay + shift
            if offset in (0x9258, 0x92BC, 0x9320):
                target = int(buffers["groupText" + str((offset - 0x9258) // 100)], 16)
            elif offset >= 0x8AE0:
                # Four bytes inserted before strbufPtr. BSS then gains one
                # more word before the last group of menu buffers.
                target = base + offset + 0x4C + revision * 0x48 + (8 if offset >= 0x939C else 0)
            elif offset >= 0x3490:
                target = base + offset + 0x4C + revision * 0x4C
            elif offset >= 0xDFC:
                target = base + offset + 0x4C
            else:
                target = base + offset - 4
        elif file == "BIN/TITLE.OVL":
            if name == "D_8010C8D0":
                target = old + 0xC4 + ro
            elif offset < 0x7A0:
                target = base + 8 + title_offset(offset - 8)
            elif offset >= 0xAC08:
                target = base + offset + 0x78
            elif offset >= 0x6240:
                target = base + offset + 0x68
            else:
                target = base + offset + 8
        else:
            raise ValueError(f"Unexpected external reference in {file}")
        result[name] = hex(target)
    if revision and obj["name"] == "MenuData_08AE0":
        result["palSelectDisc"] = functions["palSelectDisc"]["address"]
    return result


def owners(build, code):
    revision = int(build["id"].endswith("-1.1") or build["id"] == "pal-g")
    functions = {row["name"]: row for row in code}
    objects = missions.load(ROOT / "config/overlay_data_objects.json")["objects"]
    for obj in objects:
        name, file = obj["name"], obj["file"]
        if name in LAYOUT:
            start, size, source = LAYOUT[name]
            if name == "TitleRdata_00008" and not build["id"].startswith("pal-e-"):
                serial = build["version"].split("_")[1].replace(".", "")
                source = f"pal_{serial}_title.c"
            if build["id"] == "pal-g" and file in ("BIN/MENU.OVL", "BIN/MOVIE.OVL"):
                start += 4
            if name == "MenuData_08AE0":
                start += revision * 0x48
                if revision:
                    source = "english_menu_rev1_data.c"
        elif file.startswith("BNR/") and Path(file).stem in BNR:
            start, size, source = int(obj["file_offset"], 16), obj["size"], None
        else:
            continue
        (base, digest), = {(int(x["address"], 16) - int(x["target_file_offset"], 16),
                            x["target_file_sha256"]) for x in code if x.get("target_file") == file}
        address = base + start
        yield dict(name=name, section=obj["section"], target_file=file, target_file_sha256=digest,
                   target_file_offset=hex(start), size=size, address=hex(address),
                   source_path=f"regional/src/{source}" if source else obj["source_path"],
                   symbols=labels(obj, address), external_symbols=references(obj, functions, base, revision, build))

def extent_map(version, inventory):
    """Use logical sizes, excluding physical FOG sector slack and duplicate copies."""
    by_digest = {}
    for file, group in inventory["standalone"].items():
        key = group["builds"][version]
        by_digest[key] = (file, group["payloads"][key]["size"])
    for file, key, _ in missions.placements(inventory, version).values():
        extent = (file, inventory["mission"]["payloads"][key]["size"])
        if by_digest.setdefault(key, extent) != extent:
            raise ValueError("Ambiguous PAL overlay payload")
    return by_digest


def zero_ranges(version, inventory, rows):
    """Complement the original inventory with the new sections, once per payload."""
    old, unknown = overlay_report.plan(inventory, version)
    extents = extent_map(version, inventory)
    spans = defaultdict(list)
    for group in inventory["standalone"].values():
        key = group["builds"][version]
        code = group["payloads"][key]["code"]
        # Includes alignment already accounted for separately in the code scope.
        spans[key].append((code["start"], code["start"] + code["size"]))
    for (_, key, _, start), (size, _) in old.items():
        spans[key].append((start, start + size))
    for row in rows:
        key = row["target_file_sha256"]
        if row["target_file"] != extents[key][0]:
            raise ValueError("Overlay owner bound to another file")
        start = int(row["target_file_offset"], 16)
        spans[key].append((start, start + row["size"]))
    if spans.keys() != extents.keys():
        raise ValueError("Unaccounted overlay payload")
    result = {}
    for key, (file, size) in extents.items():
        gaps = []
        cursor = 0
        for start, stop in sorted(spans[key]):
            if not cursor <= start < stop <= size:
                raise ValueError(f"Overlapping or out-of-bounds owner in {file}")
            if cursor < start:
                gaps.append([cursor, start])
            cursor = stop
        if cursor < size:
            gaps.append([cursor, size])
        result[file] = gaps
    total = sum(stop - start for gaps in result.values() for start, stop in gaps)
    if total + sum(row["size"] for row in rows) != sum(unknown.values()):
        raise ValueError("Unbalanced overlay inventory")
    return dict(sorted(result.items()))


def layout(build, inventory):
    version = build["version"]
    pins = missions.load(PINS)
    code = missions.load(HERE / (version + ".json"))["functions"] + missions.expand(build, inventory)
    rows = list(owners(build, code))
    if len(rows) != len(LAYOUT) + len(BNR) or {r["name"] for r in rows} != pins[version].keys():
        raise ValueError("Incomplete English overlay data bindings")
    for row in rows:
        row["target_sha256"] = pins[version][row["name"]]
    gaps = zero_ranges(version, inventory, rows)
    if gaps != pins["zero_ranges"][version]:
        raise ValueError("Unexpected PAL zero-fill extent")
    return rows, gaps


def binding(build, rows, gaps):
    paths = {row["source_path"] for row in rows}
    paths.update(("regional/src/english_title_rdata.c", "regional/src/english_menu_data.c", "regional/english_overlays.py",
                  "regional/overlay_rdata.py", "tools/overlay_progress.py",
                  "tools/match_overlay_data.py", "tools/maspsx_adapter.py",
                  "regional/mission_data.py", "regional/mission_matches.py"))
    return {"version": build["version"], "owners_sha256": missions.digest(rows),
            "zero_ranges_sha256": missions.digest(gaps),
            "sources_sha256": missions.digest({
                path: sha((ROOT / path).read_bytes().replace(b"\r\n", b"\n")) for path in paths})}


def check_zeros(gaps, files):
    if gaps.keys() != files.keys():
        raise ValueError("Incomplete English retail overlay set")
    for file, spans in gaps.items():
        for start, stop in spans:
            if not 0 <= start < stop <= len(files[file]) or any(files[file][start:stop]):
                raise ValueError(f"Expected zero fill in {file} at {start:#x}")


def check_tables(owner, compiled, tables):
    """The separate code and data builds must agree on every shared table."""
    from overlay_rdata import validate_contents
    start = int(owner["target_file_offset"], 16)
    for row in tables:
        if row["target_file"] == owner["target_file"]:
            offset = int(row["rdata_file_offset"], 16) - start
            if not 0 <= offset <= len(compiled) - row["rdata_size"]:
                raise ValueError(f"Table outside read-only owner: {row['name']}")
            validate_contents(row, compiled[offset:offset + row["rdata_size"]])


def verify(build, inventory, retail, images):
    from match_overlay_data import assemble_object, link_object
    rows, gaps = layout(build, inventory)
    version = build["version"]
    manifest = missions.load(HERE / (version + ".json"))
    tables = [row for row in manifest["functions"] if "rdata_file_offset" in row]
    files = None
    if retail:
        files = missions.retail_files(build, inventory, images, include_standalone=True)
        check_zeros(gaps, files)
    out = OUTPUT / version
    out.mkdir(parents=True, exist_ok=True)
    for row in rows:
        assembly, obj = assemble_object(row, out)
        compiled = link_object(row, out, assembly, obj)[row["name"]]
        mission_data.check(row, compiled, out, files)
        if row["section"] == "rdata":
            check_tables(row, compiled, tables)
    if retail and missions.compare(out, rows) != missions.expected(rows):
        raise ValueError("Incorrect English overlay data report")
    path = out / ("retail.json" if retail else "verified.json")
    path.write_text(json.dumps(binding(build, rows, gaps), indent=2) + "\n", encoding="utf-8")
    print(f"{version}: verified {len(rows)} more overlay owners ({sum(r['size'] for r in rows)} bytes)")


def accepted(build, inventory, retail):
    rows, gaps = layout(build, inventory)
    folder = OUTPUT / build["version"]
    receipt = binding(build, rows, gaps)
    paths = ["retail.json"] if retail else ["verified.json", "retail.json"]
    if not any((folder / p).exists() and missions.load(folder / p) == receipt for p in paths):
        raise ValueError("Run regional/verify.py to verify English overlay data")
    units = missions.expected(rows)
    if retail and missions.load(folder / "report.json")["units"] != units:
        raise ValueError("Stale English overlay data report")
    return rows, units


def provenance(build, inventory, scope):
    rows, gaps = layout(build, inventory)
    families = {"BIN": "standalone", "MISSION": "mission", "BNR": "bnr"}
    added = dict.fromkeys(families.values(), 0)
    zeros = dict.fromkeys(families.values(), 0)
    for row in rows:
        added[families[row["target_file"].split("/")[0]]] += row["size"]
    for file, spans in gaps.items():
        zeros[families[file.split("/")[0]]] += sum(b-a for a, b in spans)
    remaining = {k: n - added[k] - zeros[k] for k, n in scope["unclassified_bytes"].items()}
    if any(remaining.values()):
        raise ValueError("Incomplete English classification")
    scope["english_overlay_data" if build["id"].startswith("pal-e-") else "localized_overlay_data"] = binding(build, rows, gaps)
    scope["additional_data_bytes"] = added
    scope["verified_zero_fill_bytes"] = zeros
    scope["unclassified_bytes"] = remaining
    scope["logical_overlay_bytes"] = sum(size for _, size in extent_map(build["version"], inventory).values())

def summarize(report, units, categories):
    """A category is a view. Only the unique unit list contributes to totals."""
    groups = defaultdict(list)
    names = set()
    for unit in units:
        if unit["name"] in names:
            raise ValueError(f"Duplicate overlay unit {unit['name']}")
        names.add(unit["name"])
        for key in unit["metadata"]["progress_categories"]:
            groups[key].append(unit)
    if groups.keys() != {cat["id"] for cat in categories}:
        raise ValueError("English report has missing or unexpected categories")
    categories = [dict(cat, measures=overlay_report.measures(groups[cat["id"]])) for cat in categories]
    return dict(report, units=units, categories=categories, measures=overlay_report.measures(units))


def assign(unit, categories):
    return dict(unit, metadata=dict(unit["metadata"], progress_categories=categories))


def project(report, build, inventory, manifest, *, retail):
    """Project the same per-file views as US using only this revision's owners."""
    from overlay_progress import mission_scopes, progress_categories
    import english_data
    rows, units = accepted(build, inventory, retail)
    embedded = missions.full_rows(build, inventory) + [english_data.layout(build, inventory)[2]] + rows
    files = {overlay_report.PREFIX + r["name"]: r["target_file"] for r in embedded}
    code = {r["name"]: r for r in manifest["functions"]}
    per_file = {r["file"]: r["category_id"] for r in mission_scopes()}
    per_file.update({file: "overlay_" + Path(file).stem.lower() for file in inventory["standalone"]})
    projected = []
    for unit in report["units"] + units:
        name = unit["name"]
        first = unit["metadata"]["progress_categories"]
        if "main_code" in first:
            categories = list(first)
            if unit["metadata"]["source_path"].endswith(".s"):
                categories.append("main_asm")
        else:
            if name.startswith(overlay_report.PREFIX):
                file = files[name]
            elif name.startswith("MovieSDK_"):
                file = "BIN/MOVIE.OVL"
            else:
                file = code[name]["target_file"]
            data = "total_data" in unit["measures"]
            categories = ["overlays", per_file[file], "overlay_data" if data else "overlay_code"]
            if not data and not file.startswith("BIN/"):
                categories.append("bnr_overlay_code" if file.startswith("BNR/") else "mission_overlay_code")
            source = code.get(name, {}).get("us_manifest")
            if name.startswith("MovieSDK_") or source in ("movie_sdk_asm", "movie_sdk_c"):
                categories.append("movie_sdk")
                if source == "movie_sdk_asm":
                    categories.append("movie_sdk_asm")
        projected.append(assign(unit, categories))

    # US-only MAIN data and level script categories have no regional owners.
    views = [dict(cat) for cat in progress_categories()
             if not cat["id"].startswith("main_data") and cat["id"] != "level_scripts"]
    language = {"e": "English", "f": "French", "g": "German", "s": "Spanish", "i": "Italian"}[build["id"][4]]
    revision = "" if build["id"] == "pal-g" else " v" + build["id"].split("-")[-1]
    for cat in views:
        if cat["id"] in ("main_code", "overlays"):
            cat["name"] += f" ({language} PAL{revision})"
    views.extend(cat for cat in overlay_report.CATEGORIES if cat["id"].endswith("_code"))
    return summarize(report, projected, views)
