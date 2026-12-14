"""Build source-only sparse script sectors and verify their US disc placement."""
import argparse
import json
from pathlib import Path
import struct
import sys
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from bytematch import CONFIG_PATH, sha256
from inspect_psx_disc import Disc
from level_script_asm import assemble
from level_script_progress import level_script_source, level_scripts

SECTOR = 2048
RAW_SECTOR = 2352
RECORD = struct.Struct("<I2048s")
FOG_ENTRY = struct.Struct("<20sII")
EXECUTABLES = {1: "SCUS_944.51", 3: "SCUS_944.92"}


class RetailDisc(Disc):
    """Read ISO9660 from an open Mode 2 raw track without extracting the track."""

    def __init__(self, stream):
        self.f = stream
        self.pvd = self.read(16, SECTOR)
        if self.pvd[:7] != b"\x01CD001\x01":
            raise ValueError("Missing ISO9660 primary volume descriptor")

    def read(self, lba, size):
        self.f.seek(lba * RAW_SECTOR)
        data = bytearray()
        while len(data) < size:
            raw = self.f.read(RAW_SECTOR)
            if (len(raw) != RAW_SECTOR or raw[:12] != b"\0" + b"\xff" * 10 + b"\0"
                    or raw[15] != 2 or raw[16:20] != raw[20:24] or raw[18] & 0x20):
                raise ValueError(f"Expected Mode 2 Form 1 at LBA {lba + len(data) // SECTOR}")
            data.extend(raw[24:24 + SECTOR])
        return bytes(data[:size])


def build(rows):
    """Assemble source before touching either disc; emit one sorted package per disc."""
    packages = {disc: {} for disc in EXECUTABLES}
    for row in rows:
        source = level_script_source(row)
        if source is None:
            raise ValueError(f"Missing script source: {row['id']}")
        payload = assemble(source.read_text(encoding="latin-1"))
        if len(payload) != row["size"] or sha256(payload) != row["sha256"]:
            raise ValueError(f"Script source mismatch: {row['id']}")
        padded = payload + b"\xcd" * (-len(payload) % SECTOR)
        for inst in row["instances"]:
            base, start, count = inst["fog_lba"], inst["start_sector"], inst["sector_count"]
            if (inst["disc"] not in packages or base < 16 or start < 1
                    or count * SECTOR != len(padded) or (start + count) * SECTOR > inst["fog_size"]
                    or base + start + count > 2**32):
                raise ValueError(f"Invalid script allocation: {inst['fog']}")
            sectors = packages[inst["disc"]]
            for index in range(count):
                lba = base + start + index
                if lba in sectors:
                    raise ValueError(f"Overlapping script sector: {lba}")
                sectors[lba] = padded[index * SECTOR:(index + 1) * SECTOR]
    return {disc: b"".join(RECORD.pack(lba, data) for lba, data in sorted(sectors.items()))
            for disc, sectors in packages.items()}


def verify(disc, image, package, rows):
    """Find every active script slot through the retail ISO and FOG directories."""
    files = {}
    for row in image.inventory():
        if row["is_directory"]:
            continue
        path = row["path"]
        if path in files:
            raise ValueError(f"Duplicate ISO file: {path}")
        files[path] = row["lba"], row["size"]
    exe = EXECUTABLES[disc]
    if exe not in files or sha256(image.read(*files[exe])) != json.loads(
            CONFIG_PATH.read_bytes())["target_executable_sha256"]:
        raise ValueError(f"Wrong US executable: {exe}")

    if len(package) % RECORD.size:
        raise ValueError("Truncated packaged sector record")
    sectors = {}
    for lba, data in RECORD.iter_unpack(package):
        if sectors and lba <= last:
            raise ValueError(f"Out-of-order or duplicate packaged LBA: {lba}")
        sectors[lba] = data
        last = lba

    placements = {}
    for row in rows:
        for inst in row["instances"]:
            if inst["disc"] == disc:
                fog = inst["fog"]
                if fog in placements:
                    raise ValueError(f"Duplicate script placement: {fog}")
                if files.get(fog) != (inst["fog_lba"], inst["fog_size"]):
                    raise ValueError(f"ISO placement mismatch: {fog}")
                placements[fog] = inst
    if not placements:
        raise ValueError(f"No script placements for {exe}")

    fogs = ((base, path) for path, (base, _) in files.items()
            if path.startswith("FOG/") and path.endswith(".FOG"))
    verified = set()
    for base, fog in sorted(fogs):
        head = image.read(base, SECTOR)
        if head[:4] != struct.pack("<I", 0x80000001):
            raise ValueError(f"Invalid FOG marker: {fog}")
        entries = []
        for pos in range(16, 16 + 20 * FOG_ENTRY.size, FOG_ENTRY.size):
            raw_name, start, count = FOG_ENTRY.unpack_from(head, pos)
            name = raw_name.split(b"\0", 1)[0]
            if name.endswith(b".SS") and count:
                entries.append((name, start, count))
        inst = placements.get(fog)
        if inst is None:
            if entries:
                raise ValueError(f"Untracked script placement: {fog}")
            continue
        if entries != [(inst["entry"].encode("ascii"), inst["start_sector"], inst["sector_count"])]:
            raise ValueError(f"FOG directory mismatch: {fog}")
        _, start, count = entries[0]
        for lba in range(base + start, base + start + count):
            if sectors.pop(lba, None) != image.read(lba, SECTOR):
                raise ValueError(f"Packaged sector mismatch: {fog} at LBA {lba}")
        verified.add(fog)
    if sectors or verified != placements.keys():
        raise ValueError("Incomplete verification of packaged scripts")
    return len(verified)


def run(disc1_archive, disc2_archive, output):
    """Return whole report-unit names only after both source packages verify."""
    rows = level_scripts()
    packages = build(rows)
    counts = {}
    for disc, path in ((1, disc1_archive), (3, disc2_archive)):
        with ZipFile(path) as archive:
            tracks = [member for member in archive.infolist()
                      if not member.is_dir() and member.filename.lower().endswith(".bin")]
            if len(tracks) != 1:
                raise ValueError(f"Expected one raw BIN track in {path}")
            with archive.open(tracks[0]) as stream:
                counts[disc] = verify(disc, RetailDisc(stream), packages[disc], rows)

    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    for disc, data in packages.items():
        exe = EXECUTABLES[disc]
        (output / f"{exe}.ss-sectors").write_bytes(data)
        print(f"{exe}: {counts[disc]} placements, {len(data) // RECORD.size} sectors, SHA-256 {sha256(data)}")
    print(f"{len(rows)} distinct packaged scripts, {sum(row['size'] for row in rows):,} tracked bytes")
    return {f"LevelScript_{row['id']}" for row in rows}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc1-archive", required=True, type=Path)
    parser.add_argument("--disc2-archive", required=True, type=Path)
    parser.add_argument("--out", required=True, type=Path)
    args = parser.parse_args()
    run(args.disc1_archive, args.disc2_archive, args.out)
