"""Main executable data scope (.rdata, .data, .sdata) for the ByteMatch report.

Every initialized byte of these sections is a data unit with a zero-credit
default. Only objects listed in config/main_data_objects.json, rebuilt from C
by tools/match_main_data.py and equal to the retail bytes, receive credit.
"""

import json
from functools import lru_cache
from pathlib import PurePosixPath
import re
import struct

from bytematch import CONFIG_PATH, ROOT, main_code_exclusions, sha256


MAIN_DATA_SCOPE = ROOT / "config/main_data_scope.json"
MAIN_DATA_OBJECTS = ROOT / "config/main_data_objects.json"
SECTIONS = ("rdata", "data", "sdata")
LOAD_ADDRESS = 0x80010000


def _identity(document, label):
    config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))
    if (document.get("schema_version") != 1
            or document.get("version") != config["version"]
            or document.get("target_executable_sha256") != config["target_executable_sha256"]):
        raise ValueError(f"{label} does not target the configured retail executable")
    return config


@lru_cache(maxsize=1)
def main_data_sections():
    scope = json.loads(MAIN_DATA_SCOPE.read_text(encoding="utf-8"))
    config = _identity(scope, "Main data scope")
    code_end = int(config["code_end_exclusive"], 16)
    sections, cursor = [], code_end
    if [row["name"] for row in scope["sections"]] != list(SECTIONS):
        raise ValueError("Main data scope must list rdata, data and sdata in order")
    for row in scope["sections"]:
        start, end = int(row["start"], 16), int(row["end"], 16)
        if start != cursor or end <= start or (start | end) & 3:
            raise ValueError(f"Main data section is not contiguous after .text: {row['name']}")
        if not re.fullmatch(r"[0-9a-f]{64}", row["sha256"]):
            raise ValueError(f"Main data section lacks a fingerprint: {row['name']}")
        sections.append({"name": row["name"], "start": start, "end": end,
                         "sha256": row["sha256"]})
        cursor = end
    # Only mapped globals and individually verified tables are eligible inside .text.
    # A buffer, archive or arbitrary gap cannot become initialized data here.
    sections.extend(embedded_sections(scope, main_code_exclusions(config)))
    return tuple(sections)


def embedded_sections(scope, exclusions):
    rows = scope.get("embedded_data", [])
    expected = [
        (0x8001D170, 0x8001D17C), (0x80099780, 0x80099788),
        (0x800ECA5C, 0x800EE64C), (0x800EE64C, 0x800EE740),
        (0x800EE740, 0x800EE860), (0x800EE860, 0x800EE92C),
        (0x800EE92C, 0x800EFC6C),
    ]
    if len(rows) != len(expected):
        raise ValueError("Unexpected number of embedded MAIN data intervals")
    sections = []
    for row, bounds in zip(rows, expected):
        start, end = int(row["start"], 16), int(row["end"], 16)
        if (row["name"] != "data" or (start, end) != bounds
                or (start, end, row["sha256"]) not in exclusions):
            raise ValueError("Embedded globals must coincide with the exact code exclusion")
        sections.append({**row, "start": start, "end": end})
    return sections


def object_parts(row):
    """One credited unit per section of a source file (single-section rows: one part)."""
    if "parts" not in row:
        return [{"name": row["name"], "section": row.get("section"), "address": row["address"],
                 "size": row["size"], "target_sha256": row["target_sha256"],
                 "source_path": row["source_path"]}]
    if len(row["parts"]) < 2 or len({part["section"] for part in row["parts"]}) != len(row["parts"]):
        raise ValueError(f"Invalid multi-section main data object: {row.get('name')}")
    return [{"name": f"{row['name']}_{part['section']}", "section": part["section"],
             "address": part["address"], "size": part["size"],
             "target_sha256": part["target_sha256"], "source_path": row["source_path"]}
            for part in row["parts"]]


def main_data_objects():
    manifest = json.loads(MAIN_DATA_OBJECTS.read_text(encoding="utf-8"))
    _identity(manifest, "Main data object manifest")
    sections = main_data_sections()
    names, result = set(), []
    for row in [part for entry in manifest["objects"] for part in object_parts(entry)]:
        address, size = int(row["address"], 16), row["size"]
        source = PurePosixPath(row["source_path"])
        if (type(size) is not int or size <= 0
                or not any(s["name"] == row.get("section")
                           and s["start"] <= address < address + size <= s["end"] for s in sections)
                or not re.fullmatch(r"[0-9a-f]{64}", row["target_sha256"])
                or source.is_absolute() or ".." in source.parts
                or source.parts[:2] != ("src", "data")
                or not ROOT.joinpath(*source.parts).exists()):
            raise ValueError(f"Invalid main data object: {row.get('name')}")
        if row["name"] in names:
            raise ValueError(f"Duplicate main data object: {row['name']}")
        names.add(row["name"])
        result.append(row)
    result.sort(key=lambda row: int(row["address"], 16))
    for previous, current in zip(result, result[1:]):
        if int(previous["address"], 16) + previous["size"] > int(current["address"], 16):
            raise ValueError(f"Overlapping main data objects: {current['name']}")
    return result


def expected_main_data_units():
    """Partition every main data byte into credited objects and unrecovered gaps."""
    objects = main_data_objects()
    units = []
    for section in main_data_sections():
        cursor, end = section["start"], section["end"]
        inside = [row for row in objects if row["section"] == section["name"]
                  and cursor <= int(row["address"], 16) < end]
        for row in inside + [None]:
            next_address = int(row["address"], 16) if row else end
            if cursor < next_address:
                units.append({
                    "name": f"UnrecoveredData_{section['name']}_{cursor:08X}_{next_address:08X}",
                    "address": cursor, "size": next_address - cursor,
                    "section": section["name"], "category": "main_data",
                    "kind": "data", "recovered": False, "symbols": [],
                })
            if row:
                units.append({
                    "name": row["name"], "address": next_address, "size": row["size"],
                    "section": section["name"], "category": "main_data",
                    "kind": "data", "recovered": True,
                    "target_sha256": row["target_sha256"],
                    "source_path": row["source_path"], "manifest": "main_data",
                    "symbols": [],
                })
                cursor = next_address + row["size"]
            else:
                cursor = next_address
        if cursor != end:
            raise ValueError(f"Main data partition is incomplete: {section['name']}")
    if sum(unit["size"] for unit in units) != sum(
            row["end"] - row["start"] for row in main_data_sections()):
        raise ValueError("Main data units do not cover the configured sections")
    return units


def main_data_categories():
    return [{"id": "main_data", "name": "Main executable data"},
            {"id": "main_data_rdata", "name": "Main .rdata (strings, constant and jump tables)"},
            {"id": "main_data_data", "name": "Main .data (initialized globals)"},
            {"id": "main_data_sdata", "name": "Main .sdata (GP-relative small data)"}]


def main_data_membership(unit):
    if unit.get("category") != "main_data" or unit.get("section") not in SECTIONS:
        raise ValueError("Unknown main data category membership")
    return ["main_data", f"main_data_{unit['section']}"]


def retail_slice(image, address, size):
    offset = 0x800 + address - LOAD_ADDRESS
    payload = image[offset:offset + size]
    if len(payload) != size:
        raise ValueError("Main data range lies outside the executable")
    return payload


def verify_player_archive(image):
    """The last player-animation offset ends at the first CAS action."""
    start = 0x800C33F0
    header = retail_slice(image, start, 0x9B4)
    if struct.unpack_from("<5I", header) != (0x3888AF5B, 166, 0x14, 0x2B0, 0x9B4):
        raise ValueError("Unexpected player animation archive header")
    offsets = struct.unpack_from("<167I", header, 0x14)
    names = header[0x2B0:].rstrip(b"\0").split(b"\0")
    if (len(names) != 166 or names[0] != b"CLIMBA.HAN" or names[-1] != b"WKRHL2.UPR"
            or offsets[0] or any(a >= b for a, b in zip(offsets, offsets[1:]))
            or start + len(header) + offsets[-1] != 0x800ECA5C):
        raise ValueError("Player animation directory does not end at gCASDat")


def verify_main_data_inputs(image):
    verify_player_archive(image)
    for section in main_data_sections():
        payload = retail_slice(image, section["start"], section["end"] - section["start"])
        if sha256(payload) != section["sha256"]:
            raise ValueError(f"Retail main {section['name']} fingerprint changed")
    for unit in expected_main_data_units():
        if unit["recovered"] and sha256(
                retail_slice(image, unit["address"], unit["size"])) != unit["target_sha256"]:
            raise ValueError(f"Retail main data object fingerprint changed: {unit['name']}")