"""Project authenticated regional overlay ranges into objdiff units."""

import hashlib
import json


CATEGORIES = [
    {"id": "mission_overlay_code", "name": "Reviewed mission OVL code"},
    {"id": "bnr_overlay_code", "name": "Reviewed BNR code"},
    {"id": "regional_overlay_data", "name": "Reviewed regional overlay data"},
]
PREFIX = "RegionalOverlayScope_"


def plan(inventory, version):
    standalone = inventory["standalone"]
    mission = inventory["mission"]
    units, unclassified = {}, {}

    def add(family, digest, section, span, limit):
        start, size = span["start"], span["size"]
        if not (0 <= start < start + size <= limit):
            raise ValueError(f"{version}: invalid reviewed {family} {section} range")
        key = family, digest, section, start
        previous = units.setdefault(key, (size, span["sha256"]))
        if previous != (size, span["sha256"]):
            raise ValueError(f"{version}: conflicting reviewed ranges for {digest}")

    for path, group in standalone.items():
        digest = group["builds"][version]
        payload = group["payloads"][digest]
        code = payload["code"]
        cursor = code["start"] + code["size"]
        spans = []
        if "initialized_objects" in payload:
            from standalone_data import ranges
            spans.extend(ranges(path, payload))
        if span := payload.get("confirmed_data"):
            spans.append(span)
        for span in spans:
            start, end = span["start"], span["start"] + span["size"]
            if end > code["start"] and start < cursor:
                raise ValueError(f"{version}: standalone data overlaps code or another object")
            cursor = max(cursor, end)
            add("standalone", digest, "data", span, payload["size"])
        unclassified["standalone", digest] = (
            payload["size"] - code["size"] - sum(span["size"] for span in spans))

    extents = {}
    for layout in mission["discs"][version]:
        for fog in mission["layouts"][layout].values():
            members = mission["fogs"][fog]
            nested = members.get("dlf_overlay/overlay")
            for name, key in members.items():
                kind, member = name.split("/", 1)
                placement = mission["placements"][key]
                if kind == "dlf_overlay" or (kind == "fog_overlay" and f"BIN/{member}" in standalone):
                    continue
                if kind not in ("fog_overlay", "bnr"):
                    raise ValueError(f"{version}: unrecognized overlay placement {name}")
                family = "mission" if kind == "fog_overlay" else "bnr"
                digest = placement["payload"]
                extent = placement.get("logical_prefix")
                if extent:
                    digest, limit = extent["sha256"], extent["size"]
                    if not nested or mission["placements"][nested]["payload"] != digest:
                        raise ValueError(f"{version}: mission prefix lacks its matching DLF payload")
                else:
                    limit = mission["payloads"][digest]["size"]
                if extents.setdefault((family, digest), limit) != limit:
                    raise ValueError(f"{version}: conflicting payload sizes for {digest}")
                ranges = placement.get("reviewed_ranges", {})
                rain = kind == "bnr" and member == "OBJ_RAIN.BNR"
                if rain and ranges:
                    from bnr_storage import RAIN_CODE
                    spans = [ranges.get("code", {}), *ranges.get("additional_code", [])]
                    if (set(ranges) != {"code", "additional_code"} or len(spans) != 2
                            or any(s.get("start") != a or s.get("size") != b - a
                                   for s, (a, b) in zip(spans, RAIN_CODE))):
                        raise ValueError("Regional OBJ_RAIN code must omit runtime storage")
                for section, span in ranges.items():
                    if section == "additional_code" and (family == "mission" or rain):
                        for interval in span:
                            add(family, digest, "code", interval, limit)
                    elif section in ("code", "data"):
                        add(family, digest, section, span, limit)
                    elif section == "additional_data" and family == "mission":
                        for interval in span:
                            add(family, digest, "data", interval, limit)
                    else:
                        raise ValueError(f"{version}: unexpected reviewed section {section}")

    # Subtract each non-overlapping reviewed slice only once, regardless of
    # which disc, FOG, or DLF copy supplied it.
    cursor = {}
    for (family, digest, section, start), (size, _) in sorted(
            units.items(), key=lambda item: (item[0][0], item[0][1], item[0][3])):
        if family == "standalone":
            continue
        key = family, digest
        if start < cursor.get(key, 0):
            raise ValueError(f"{version}: overlapping reviewed ranges for {digest}")
        cursor[key] = start + size
        unclassified[key] = unclassified.get(key, extents[key]) - size
    for key, size in extents.items():
        unclassified.setdefault(key, size)
    unknown = {family: sum(n for (kind, _), n in unclassified.items() if kind == family)
               for family in ("standalone", "mission", "bnr")}
    return units, unknown


def measures(units):
    raw = [unit["measures"] for unit in units]
    totals = {}
    for kind in ("code", "data", "functions"):
        total = sum(int(row.get(f"total_{kind}", 0)) for row in raw)
        matched = sum(int(row.get(f"matched_{kind}", 0)) for row in raw)
        if total:
            totals[f"total_{kind}"] = total if kind == "functions" else str(total)
        if matched:
            totals[f"matched_{kind}"] = matched if kind == "functions" else str(matched)
        if not total or matched:
            totals[f"matched_{kind}_percent"] = 100.0 * matched / total if total else 100.0
    for kind in ("code", "data"):
        if f"total_{kind}" not in totals:
            totals[f"complete_{kind}_percent"] = 100.0
    percent = totals.get("matched_code_percent" if "total_code" in totals else "matched_data_percent", 0)
    if percent:
        totals["fuzzy_match_percent"] = percent
    totals["total_units"] = len(units)
    return totals


def project(report, inventory, version, matched=None, *, movie_tail=None):
    units, _ = plan(inventory, version)
    projected = list(matched or [])
    initialized = set()
    for group in inventory["standalone"].values():
        digest = group["builds"][version]
        for span in group["payloads"][digest].get("initialized_objects", []):
            initialized.add((digest, span["start"]))
    if movie_tail is not None:
        group = inventory["standalone"]["BIN/MOVIE.OVL"]
        digest = group["builds"][version]
        tail = group["payloads"][digest]["confirmed_data"]
        if (matched is None or movie_tail["name"] != PREFIX + "MovieSdkData"
                or int(movie_tail["measures"]["matched_data"]) != tail["size"]
                or (digest, tail["start"]) in initialized):
            raise ValueError("Invalid MOVIE tail projection")
        initialized.add((digest, tail["start"]))
        projected.append(movie_tail)
    if matched is not None:
        expected = sum(size for (kind, key, section, offset), (size, _) in units.items()
                       if section == "data" and (kind == "mission" or (key, offset) in initialized))
        if sum(int(unit["measures"].get("matched_data", 0)) for unit in projected) != expected:
            raise ValueError(f"{version}: incomplete overlay data projection")
    for (family, digest, section, start), (size, _) in sorted(units.items()):
        if matched is not None and (section == "code" or family == "mission"
                                    or (digest, start) in initialized):
            continue
        category = f"{family}_overlay_code" if section == "code" else "regional_overlay_data"
        unit = {"name": f"{PREFIX}{family}_{digest}_{section}_{start:05X}",
                "measures": {f"total_{section}": str(size)},
                "sections": [{"name": ".text" if section == "code" else ".data",
                              "size": str(size), "metadata": {}}],
                "metadata": {"progress_categories": [category], "auto_generated": True}}
        unit["measures"] = measures([unit])
        projected.append(unit)
    categories = [{"id": cat["id"], "name": cat["name"], "measures": measures(
        [u for u in projected if cat["id"] in u["metadata"]["progress_categories"]])}
        for cat in CATEGORIES]
    all_units = report["units"] + projected
    return {**report, "units": all_units, "categories": report["categories"] + categories,
            "measures": measures(all_units)}


def provenance(inventory, version):
    units, unknown = plan(inventory, version)
    canonical = json.dumps(sorted((*key, *value) for key, value in units.items())).encode()
    return {"inventory_sha256": hashlib.sha256(json.dumps(inventory, sort_keys=True).encode()).hexdigest(),
            "reviewed_ranges_sha256": hashlib.sha256(canonical).hexdigest(),
            "unclassified_bytes": unknown}
