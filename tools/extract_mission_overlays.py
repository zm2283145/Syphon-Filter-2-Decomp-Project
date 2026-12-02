"""Extract only reviewed mission OVLs from the supplied retail FOG archives.

The output stays under ignored analysis/. Every embedded instance is checked
against the tracked scope, including repeated ARENA1 and GULAG copies.
"""

import argparse
import hashlib
import json
import math
from pathlib import Path
import struct
from zipfile import ZipFile


ROOT = Path(__file__).resolve().parents[1]
SCOPE = ROOT / "config/mission_overlay_scope.json"
ARCHIVES = {
    1: ROOT.parent / "Syphon Filter 2 (USA) (Disc 1).zip",
    3: ROOT.parent / "Syphon Filter 2 (USA) (Disc 2).zip",
}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def extract_verified(disc1_archive=None, disc2_archive=None):
    if (disc1_archive is None) != (disc2_archive is None):
        raise ValueError("Specify both retail mission archives or neither")
    archives = ARCHIVES if disc1_archive is None else {
        1: Path(disc1_archive), 3: Path(disc2_archive)}
    scope = json.loads(SCOPE.read_text(encoding="utf-8"))
    if scope.get("schema_version") != 1:
        raise ValueError("Unsupported mission overlay scope")
    count = 0
    for disc, archive in archives.items():
        with ZipFile(archive) as zip_file:
            members = [name for name in zip_file.namelist() if name.lower().endswith(".bin")]
            if len(members) != 1:
                raise ValueError(f"Expected one retail disc image in {archive}")
            with zip_file.open(members[0]) as image:
                instances = [(overlay, row)
                             for overlay in scope["overlays"]
                             for row in overlay["instances"] if row["disc"] == disc]
                for overlay, row in sorted(instances, key=lambda pair: pair[1]["fog_lba"]):
                    image.seek(row["fog_lba"] * 2352)
                    sectors = image.read(math.ceil(row["fog_size"] / 2048) * 2352)
                    if len(sectors) % 2352 or any(
                            sectors[pos:pos + 12] != b"\x00" + b"\xff" * 10 + b"\x00"
                            or sectors[pos + 15] != 2
                            for pos in range(0, len(sectors), 2352)):
                        raise ValueError(f"Unexpected Mode 2 sectors for {row['fog']}")
                    fog = b"".join(sectors[pos + 24:pos + 2072]
                                   for pos in range(0, len(sectors), 2352))[:row["fog_size"]]
                    entry = None
                    for pos in range(16, min(2048, len(fog)) - 28, 28):
                        name = fog[pos:pos + 20].split(b"\0", 1)[0]
                        if name == overlay["id"].encode() + b".OVL":
                            entry = struct.unpack_from("<II", fog, pos + 20)
                            break
                    if entry != (row["start_sector"], row["sector_count"]):
                        raise ValueError(f"FOG directory moved: {row['fog']} {overlay['id']}")
                    start = row["start_sector"] * 2048
                    end = start + row["sector_count"] * 2048
                    payload = fog[start:end]
                    if (len(payload) != overlay["file_size"]
                            or digest(payload) != overlay["file_sha256"]):
                        raise ValueError(f"Mission overlay changed: {row['fog']} {overlay['id']}")
                    relative = Path(row["input"])
                    output = (ROOT / relative).resolve()
                    if not output.is_relative_to((ROOT / "analysis/mission_overlays").resolve()):
                        raise ValueError("Mission extraction path escaped analysis/")
                    output.parent.mkdir(parents=True, exist_ok=True)
                    output.write_bytes(payload)
                    count += 1
    print(f"Verified {count} embedded instances of {len(scope['overlays'])} mission OVLs")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc1-archive", type=Path)
    parser.add_argument("--disc2-archive", type=Path)
    args = parser.parse_args()
    extract_verified(args.disc1_archive, args.disc2_archive)
