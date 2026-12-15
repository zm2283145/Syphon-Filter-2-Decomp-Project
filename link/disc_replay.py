"""Replay generated US files into authenticated raw tracks, retaining original disc framing."""
import hashlib
from pathlib import Path
from zipfile import ZipFile

from level_scripts import EXECUTABLES, RAW_SECTOR, ROOT, SECTOR, RetailDisc, level_scripts


TRACKS = {
    1: (732723264, "e52dbc28b02046a14863863d51d92f95cbf2d9e9dd36bf91246f1ac0999a69e4"),
    3: (737784768, "673f9a41d4070952526555cccc83c0b5e6152d915c3b181c323df68dea70f06a"),
}


def replay(stream, length, expected, spans, *, sink=None):
    """Stream the original and substituted track digests. Only the optional private emulator run supplies a sink."""
    original = hashlib.sha256()
    rebuilt = hashlib.sha256()
    cursor = 0
    changed = 0

    def emit(block):
        rebuilt.update(block)
        if sink is not None and sink.write(block) != len(block):
            raise ValueError("Short private track write")

    def retain(end):
        nonlocal cursor
        if end < cursor or end > length:
            raise ValueError("Overlapping or out-of-track extent")
        while cursor < end:
            block = stream.read(min(end - cursor, 1024 * 1024))
            if not block:
                raise ValueError("Short track")
            original.update(block)
            emit(block)
            cursor += len(block)

    if not spans or length % RAW_SECTOR:
        raise ValueError("Missing placements or partial raw sector")
    for lba, size, file in sorted(spans, key=lambda row: row[0]):
        retain(lba * RAW_SECTOR)
        sectors = (size + SECTOR - 1) // SECTOR
        if size <= 0 or cursor + sectors * RAW_SECTOR > length or file.stat().st_size != size:
            raise ValueError(f"Invalid size or extent for {file.name}")
        with file.open("rb") as source:
            for i in range(sectors):
                sector = bytearray(stream.read(RAW_SECTOR))
                if (len(sector) != RAW_SECTOR or sector[:12] != b"\0" + b"\xff" * 10 + b"\0"
                        or sector[15] != 2 or sector[16:20] != sector[20:24] or sector[18] & 0x20):
                    raise ValueError(f"Expected Mode 2 Form 1 at sector {lba + i}")
                original.update(sector)
                n = min(SECTOR, size - i * SECTOR)
                payload = source.read(n)
                if len(payload) != n:
                    raise ValueError(f"Short generated file {file.name}")
                # Keep the final sector's unused bytes and the original parity.
                sector[24:24 + n] = payload
                emit(sector)
                changed += n
                cursor += RAW_SECTOR
            if source.read(1):
                raise ValueError(f"Extra data in {file.name}")
    retain(length)
    if stream.read(1) or original.hexdigest() != expected:
        raise ValueError("Unauthenticated US track")
    if rebuilt.hexdigest() != expected:
        raise ValueError("Whole-track comparison failed")
    return changed


def verify(disc, archive, output, *, sink=None):
    exe = EXECUTABLES[disc]
    length, expected = TRACKS[disc]
    number = 1 if disc == 1 else 2
    levels = {p["fog"] for row in level_scripts() for p in row["instances"] if p["disc"] == disc}
    files = {exe: output / "repacked.ps-exe"}
    for name in ("INIT.OVL", "MOVIE.OVL", "TITLE.OVL", "MENU.OVL"):
        files["BIN/" + name] = output / "overlays" / name
    with ZipFile(archive) as z:
        track, = [r for r in z.infolist() if r.filename.lower().endswith(".bin")]
        if track.file_size != length:
            raise ValueError(f"Unexpected track length for {exe}")
        with z.open(track) as stream:
            image = RetailDisc(stream)
            rows = [r for r in image.inventory() if not r["is_directory"]]
            iso = {r["path"]: r for r in rows}
            if (len(rows) != len(iso) or levels != {p for p in iso if p.endswith(".FOG")}
                    or {p for p in iso if p.endswith(".OVL")} != set(files) - {exe}):
                raise ValueError(f"Incomplete or duplicated ISO inventory for {exe}")
            boot = iso["SYSTEM.CNF"]
            if exe.encode("ascii") not in image.read(boot["lba"], boot["size"]):
                raise ValueError("Incorrect boot executable")
            files.update({p: output / "levels" / f"disc{number}" / p for p in levels})
            spans = [(iso[p]["lba"], iso[p]["size"], path) for p, path in files.items()]
        with z.open(track) as stream:
            count = replay(stream, length, expected, spans, sink=sink)
    print(f"{exe}: {len(files)} files, {count} substituted bytes, {length} raw bytes, SHA-256 {expected}")
    return len(files), count


def run(archives, output):
    results = [verify(disc, archive, output)
               for disc, archive in zip(EXECUTABLES, archives, strict=True)]
    if [r[0] for r in results] != [34, 19]:
        raise ValueError("Unexpected number of US placements")


if __name__ == "__main__":
    run([ROOT / f"local/inputs/Syphon Filter 2 (USA) (Disc {i}).zip" for i in (1, 2)],
        ROOT / "local/build/combined/SHARED")
