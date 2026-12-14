"""Extract only reviewed mission OVLs from the supplied retail FOG archives.

The output stays under ignored analysis/. Every embedded instance is checked
against the tracked scope, including repeated ARENA1 and GULAG copies.
"""

import argparse
from collections import defaultdict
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


def fog_entry(fog, name):
    entries = [struct.unpack_from("<II", fog, pos + 20)
               for pos in range(16, min(2048, len(fog)) - 28, 28)
               if fog[pos:pos + 20].split(b"\0", 1)[0] == name]
    if len(entries) > 1:
        raise ValueError(f"Duplicate FOG entry: {name!r}")
    return entries[0] if entries else None


def bnr_entries(fog):
    entry = fog_entry(fog, b"DLF.RFF")
    if entry is None:
        return
    start, count = (value * 2048 for value in entry)
    if count < 0xB8 or start < 2048 or start + count > len(fog):
        raise ValueError("Invalid DLF.RFF extent")
    relative, size = struct.unpack_from("<II", fog, start + 0x6C)
    if not size or (relative, size) == (0xCDCDCDCD, 0xCDCDCDCD):
        return
    if not 0xB8 <= relative <= count - size or size < 20:
        raise ValueError("Invalid DLF.RFF BNR HOG extent")
    start += relative
    hog = fog[start:start + size]
    _, blocks, offsets, names, data = struct.unpack_from("<IIIII", hog)
    if not 20 <= offsets <= offsets + blocks * 4 <= names <= data <= size:
        raise ValueError("Invalid BNR HOG directory")
    starts = [off for off, in struct.iter_unpack("<I", hog[offsets:offsets + blocks * 4])]
    starts.append(size - data)
    seen = set()
    for lo, hi in zip(starts, starts[1:]):
        stop = hog.find(b"\0", names, data)
        if stop <= names or not 0 <= lo < hi <= size - data:
            raise ValueError("Invalid BNR HOG block")
        name = hog[names:stop].decode("ascii")
        if name in seen:
            raise ValueError(f"Duplicate BNR HOG block: {name}")
        seen.add(name)
        names = stop + 1
        yield name, start + data + lo, hog[data + lo:data + hi]


def write_extracted(relative, payload, output_dir):
    output = (ROOT / relative).resolve()
    if not output.is_relative_to((ROOT / output_dir).resolve()):
        raise ValueError("Mission extraction path escaped analysis/")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(payload)


def extract_verified(disc1_archive=None, disc2_archive=None, *, observe_fog=None):
    if (disc1_archive is None) != (disc2_archive is None):
        raise ValueError("Specify both retail mission archives or neither")
    archives = ARCHIVES if disc1_archive is None else {
        1: Path(disc1_archive), 3: Path(disc2_archive)}
    scope = json.loads(SCOPE.read_text(encoding="utf-8"))
    if scope.get("schema_version") != 1:
        raise ValueError("Unsupported mission overlay scope")
    bnr_path = SCOPE.parent / "bnr_module_scope.json"
    modules = (json.loads(bnr_path.read_text(encoding="utf-8"))["modules"]
               if bnr_path.exists() else [])
    by_name = {m["id"] + ".BNR": m for m in modules}
    if len(by_name) != len(modules):
        raise ValueError("Duplicate BNR module identity")
    occurrences = defaultdict(list)
    canonical = set()
    mission_count = 0
    for disc, archive in archives.items():
        with ZipFile(archive) as zip_file:
            members = [name for name in zip_file.namelist() if name.lower().endswith(".bin")]
            if len(members) != 1:
                raise ValueError(f"Expected one retail disc image in {archive}")
            with zip_file.open(members[0]) as image:
                instances = [(overlay, row)
                             for overlay in scope["overlays"]
                             for row in overlay["instances"] if row["disc"] == disc]
                fogs = defaultdict(list)
                for overlay, row in instances + [(None, m["instance"]) for m in modules
                                                   if m["instance"]["disc"] == disc]:
                    fogs[row["fog_lba"]].append((overlay, row))
                for lba, entries in sorted(fogs.items()):
                    (fog_name, fog_size), = {(r["fog"], r["fog_size"]) for _, r in entries}
                    image.seek(lba * 2352)
                    extent = math.ceil(fog_size / 2048) * 2352
                    sectors = image.read(extent)
                    if len(sectors) != extent or any(
                            sectors[pos:pos + 12] != b"\x00" + b"\xff" * 10 + b"\x00"
                            or sectors[pos + 15] != 2
                            for pos in range(0, len(sectors), 2352)):
                        raise ValueError(f"Unexpected Mode 2 sectors for {fog_name}")
                    fog = b"".join(sectors[pos + 24:pos + 2072]
                                   for pos in range(0, len(sectors), 2352))[:fog_size]
                    if observe_fog is not None:
                        observe_fog(disc, fog_name, fog)
                    for overlay, row in entries:
                        if overlay is None:
                            continue
                        entry = fog_entry(fog, overlay["id"].encode() + b".OVL")
                        if entry != (row["start_sector"], row["sector_count"]):
                            raise ValueError(f"FOG directory moved: {fog_name} {overlay['id']}")
                        start = row["start_sector"] * 2048
                        end = start + row["sector_count"] * 2048
                        payload = fog[start:end]
                        if len(payload) != overlay["file_size"] or digest(payload) != overlay["file_sha256"]:
                            raise ValueError(f"Mission overlay changed: {fog_name} {overlay['id']}")
                        write_extracted(row["input"], payload, "analysis/mission_overlays")
                        mission_count += 1
                    for name, pos, payload in bnr_entries(fog) if modules else ():
                        if name not in by_name:
                            continue
                        module = by_name[name]
                        if len(payload) != module["file_size"] or digest(payload) != module["file_sha256"]:
                            raise ValueError(f"BNR module changed: {fog_name} {name}")
                        occurrences[module["file"]].append(dict(disc=disc, fog=fog_name, fog_offset=pos))
                        row = module["instance"]
                        if (disc, fog_name) == (row["disc"], row["fog"]):
                            if row["archive_entry"] != "DLF.RFF" or lba != row["fog_lba"] or pos != int(row["fog_offset"], 16):
                                raise ValueError(f"Canonical BNR directory moved: {fog_name} {name}")
                            write_extracted(module["input"], payload, "analysis/bnr_modules")
                            canonical.add(name)
    for name, module in by_name.items():
        if name not in canonical or len(occurrences[module["file"]]) != module["identical_instances"]:
            raise ValueError(f"Wrong retail BNR placement inventory: {name}")
    print(f"Verified {mission_count} mission OVL and {sum(map(len, occurrences.values()))} BNR placements "
          f"({len(scope['overlays'])} mission OVLs and {len(modules)} BNR modules)")
    return dict(occurrences)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc1-archive", type=Path)
    parser.add_argument("--disc2-archive", type=Path)
    args = parser.parse_args()
    extract_verified(args.disc1_archive, args.disc2_archive)
