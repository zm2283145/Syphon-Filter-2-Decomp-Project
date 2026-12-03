"""Level-script (.SS) containers from the retail FOG archives, for ByteMatch.

Each distinct <LEVEL>.SS container is one data unit. It is credited when its
decompiled source src/scripts/<LEVEL>.ss assembles (tools/level_script_asm.py)
to the pinned retail bytes. Extraction reads only the FOG
directory and the .SS sectors; outputs stay under the ignored analysis/ tree.
"""

import hashlib
import json
import math
from pathlib import Path, PurePosixPath
import re
import struct
from zipfile import ZipFile

from bytematch import CONFIG_PATH, ROOT, sha256


LEVEL_SCRIPT_SCOPE = ROOT / "config/level_script_scope.json"
LEVEL_SCRIPT_SOURCES = ROOT / "src/scripts"


def level_script_source(row):
    """Decompiled source of a container (src/scripts/<LEVEL>.ss), or None."""
    source = LEVEL_SCRIPT_SOURCES / f"{row['id']}.ss"
    return source if source.exists() else None


def level_scripts():
    document = json.loads(LEVEL_SCRIPT_SCOPE.read_text(encoding="utf-8"))
    config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))
    if (document.get("schema_version") != 1 or document.get("version") != config["version"]
            or document.get("target_executable_sha256") != config["target_executable_sha256"]):
        raise ValueError("Level script scope does not target the configured retail executable")
    ids, digests = set(), set()
    for row in document["scripts"]:
        if (row["id"] in ids or row["sha256"] in digests or row["file"] != f"SCRIPT/{row['id']}.SS"
                or type(row["size"]) is not int or row["size"] <= 0
                or not re.fullmatch(r"[0-9a-f]{64}", row["sha256"])
                or PurePosixPath(row["input"]).parts[:2] != ("analysis", "level_scripts")
                or not row["instances"]):
            raise ValueError(f"Invalid level script scope row: {row.get('id')}")
        ids.add(row["id"])
        digests.add(row["sha256"])
    return document["scripts"]


def expected_level_script_units():
    units = []
    for row in level_scripts():
        source = level_script_source(row)
        unit = {"name": f"LevelScript_{row['id']}", "file": row["file"], "file_offset": 0,
                "size": row["size"], "target_sha256": row["sha256"], "category": "level_script",
                "kind": "data", "recovered": source is not None, "symbols": []}
        if source is not None:
            unit["source_path"] = source.relative_to(ROOT).as_posix()
        units.append(unit)
    return units


def level_script_categories():
    return [{"id": "level_scripts", "name": "Level scripts (.SS bytecode)"}]


def level_script_membership(unit):
    if unit.get("category") != "level_script":
        raise ValueError("Unknown level script category membership")
    return ["level_scripts"]


def extract_level_scripts(disc1_archive, disc2_archive):
    archives = {1: Path(disc1_archive), 3: Path(disc2_archive)}
    rows = level_scripts()
    for disc, archive in archives.items():
        instances = sorted(((row, inst) for row in rows for inst in row["instances"]
                            if inst["disc"] == disc), key=lambda pair: pair[1]["fog_lba"])
        if not instances:
            continue
        with ZipFile(archive) as zip_file:
            members = [name for name in zip_file.namelist() if name.lower().endswith(".bin")]
            if len(members) != 1:
                raise ValueError(f"Expected one retail disc image in {archive}")
            with zip_file.open(members[0]) as image:
                def user_bytes(lba, size):
                    image.seek(lba * 2352)
                    sectors = image.read(math.ceil(size / 2048) * 2352)
                    if any(sectors[pos:pos + 12] != b"\x00" + b"\xff" * 10 + b"\x00"
                           for pos in range(0, len(sectors), 2352)):
                        raise ValueError("Unexpected sector sync in FOG archive")
                    return b"".join(sectors[pos + 24:pos + 2072]
                                    for pos in range(0, len(sectors), 2352))[:size]
                for row, inst in instances:
                    head = user_bytes(inst["fog_lba"], 2048)
                    if struct.unpack_from("<I", head, 0)[0] != 0x80000001:
                        raise ValueError(f"Unexpected FOG marker: {inst['fog']}")
                    entry = None
                    for pos in range(16, 2048 - 28, 28):
                        if head[pos:pos + 20].split(b"\0", 1)[0] == inst["entry"].encode():
                            entry = struct.unpack_from("<II", head, pos + 20)
                            break
                    if entry != (inst["start_sector"], inst["sector_count"]):
                        raise ValueError(f"FOG directory moved: {inst['fog']} {inst['entry']}")
                    payload = user_bytes(inst["fog_lba"] + entry[0], entry[1] * 2048)
                    if sha256(payload[:row["size"]]) != row["sha256"]:
                        raise ValueError(f"Level script changed: {inst['fog']} {inst['entry']}")
                    output = (ROOT / inst["input"]).resolve()
                    if not output.is_relative_to((ROOT / "analysis/level_scripts").resolve()):
                        raise ValueError("Level script extraction path escaped analysis/")
                    output.parent.mkdir(parents=True, exist_ok=True)
                    output.write_bytes(payload)


def verify_level_script_inputs():
    result = {}
    for row in level_scripts():
        raw = (ROOT / row["input"]).read_bytes()
        if len(raw) < row["size"] or sha256(raw[:row["size"]]) != row["sha256"]:
            raise ValueError(f"Level script input differs from scope: {row['id']}")
        result[row["file"]] = raw
    return result