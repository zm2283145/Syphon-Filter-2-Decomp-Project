"""Pack complete retail FOG archives from generated members and original assets."""
import json
from pathlib import PurePosixPath
import re
import struct
from zipfile import ZipFile

import combined as c
from dispatch_banks import _inventory
from level_scripts import EXECUTABLES, FOG_ENTRY, RECORD, SECTOR, RetailDisc, build, level_scripts
from main_file import members, pack
from scenery import FILE as SCENERY


def names(level, bank):
    if not all(re.fullmatch("[A-Z0-9]+", n) for n in (level, bank)):
        raise ValueError("Invalid mission name")
    return ["SLF.RFF", "VLF.RFF", "DLF.RFF", "WLDEMD.HOG", "VRAM.HOG", "VRAM1.HOG",
            "MOVIE.OVL", "MENU.OVL", "TITLE.OVL", level + ".BIN", bank + ".OVL",
            level + ".DAT", "MENU.HOG", "INIT.OVL", level + ".SS", "NPC.HOG", "MUSIC.HOG"]


def directory(entries):
    """Compute every start sector from the generated payload lengths."""
    head = bytearray(b"\xcd" * SECTOR)
    position = 1
    for i, (name, data) in enumerate(entries):
        field = name.encode("ascii") + b"\x00"
        count, extra = divmod(len(data), SECTOR)
        if len(field) > 20 or extra or i >= 20:
            raise ValueError("Invalid FOG member")
        FOG_ENTRY.pack_into(head, 16 + i * FOG_ENTRY.size, field.ljust(20, b"\xcd"),
                            position if count else 0, count)
        position += count
    struct.pack_into("<4I", head, 0, 0x80000001, position, 0, 0)
    return bytes(head)


def rebuild_dlf(dlf, mission, world, modules):
    """The DLF contains a second mission image and optionally a BNR archive."""
    address, length = struct.unpack_from("<II", dlf, 20)
    start, size = struct.unpack_from("<II", dlf, 0x6C)
    end = address + length
    if (length != world.extent or not 0xB8 <= address < end <= len(dlf)
            or len(mission) < length or dlf[address:end] != mission[:length]):
        raise ValueError("Wrong DLF mission placement")
    prefix = dlf[:address] + mission[:length]
    if not world.bnr:
        if size not in (0, 0xCDCDCDCD):
            raise ValueError("Unexpected DLF object bank")
        return prefix + dlf[end:], 0, 0
    if not end <= start < start + size <= len(dlf):
        raise ValueError("Invalid DLF object bank extent")
    stamp, blocks = members(dlf[start:start + size], len(world.bnr))
    if [(n, b) for n, _, b in world.bnr] != blocks:
        raise ValueError("Changed DLF module inventory")
    built, inherited = [], 0
    for name, original in blocks:
        if "BNR/" + name == SCENERY:
            if world.bank not in {"TRAIN", "TRAIN2"}:
                raise ValueError("Unexpected inherited scenery")
            payload = modules.get(name)
            if payload != original:
                raise ValueError("Missing or different inherited scenery reconstruction")
            inherited += 1
        else:
            payload = modules.get(name)
            if payload != original:
                raise ValueError(f"Missing or different linked module {name}")
        built.append((name, payload))
    archive = pack(stamp, built)
    if len(archive) != size:
        raise ValueError("Wrong BNR archive size")
    return prefix + dlf[end:start] + archive + dlf[start + size:], len(blocks) - inherited, inherited


def rebuild(fog, world, overlays, modules, script):
    """Original assets supply untracked resources. Every BNR comes from a build."""
    level = PurePosixPath(world.fog).stem
    if world.fog != f"FOG/{level}.FOG" or world.script != level + ".SS":
        raise ValueError("Not a script for this level")
    entries = []
    for i, name in enumerate(names(level, world.bank)):
        _, start, count = FOG_ENTRY.unpack_from(fog, 16 + i * FOG_ENTRY.size)
        data = fog[start * SECTOR:(start + count) * SECTOR]
        if name == world.script:
            data = script
        elif name.endswith(".OVL"):
            image = overlays[name]
            data = image + b"\xcd" * (-len(image) % SECTOR)
        elif name == "DLF.RFF":
            data, linked, inherited = rebuild_dlf(data, overlays[world.bank + ".OVL"], world, modules)
        if len(data) != count * SECTOR:
            raise ValueError(f"Mismatch in {world.fog} member size for {name}")
        entries.append((name, data))
    packed = directory(entries) + b"".join(blob for _, blob in entries)
    if len(packed) > len(fog):
        raise ValueError("FOG exceeds the recorded ISO file size")
    packed += b"\xcd" * (len(fog) - len(packed))
    if packed != fog:
        raise ValueError(f"{world.fog}: complete FOG differs")
    return packed, linked, inherited


def write_disc(disc, image, output, sectors, jobs, overlays, modules):
    exe = EXECUTABLES[disc]
    files = {}
    for row in image.inventory():
        if not row["is_directory"]:
            if row["path"] in files:
                raise ValueError("Duplicate ISO path")
            files[row["path"]] = row["lba"], row["size"]
    if (image.read(*files[exe]) != (output.parent / "repacked.ps-exe").read_bytes()
            or exe.encode("ascii") not in image.read(*files["SYSTEM.CNF"])):
        raise ValueError("Packed executable disagrees with the selected US disc")
    for name in ("INIT.OVL", "MENU.OVL", "MOVIE.OVL", "TITLE.OVL"):
        if image.read(*files["BIN/" + name]) != overlays[name]:
            raise ValueError(f"{name}: ISO overlay differs")
    records = []
    for world in sorted(jobs, key=lambda w: files[w.fog][0]):
        key = (disc, world.fog)
        _, mission, source, slot = _inventory()[key]
        lba, size = files[world.fog]
        if ((lba, size) != (slot["fog_lba"], slot["fog_size"])
                or lba != mission["fog_lba"] or slot["entry"] != world.script):
            raise ValueError(f"Wrong ISO placement for {world.fog}")
        first = lba + slot["start_sector"]
        script = b"".join(sectors.pop(i) for i in range(first, first + slot["sector_count"]))
        if c.digest(script[:source["size"]]) != source["sha256"]:
            raise ValueError(f"Changed script package for {world.fog}")
        archive, linked, inherited = rebuild(image.read(lba, size), world, overlays, modules, script)
        target = output / f"disc{1 if disc == 1 else 2}" / world.fog
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(archive)
        if target.read_bytes() != archive:
            raise ValueError(f"Writing {world.fog} failed")
        records.append(dict(fog=world.fog, lba=lba, size=size, sha256=c.digest(archive),
                            bank=world.bank, script=world.script, source=source["id"], script_lba=first,
                            sectors=slot["sector_count"], modules=linked, inherited=inherited))
    if sectors:
        raise ValueError("Unplaced script sectors")
    return records


def run(archives, worlds):
    directory = c.BUILD / "combined/SHARED"
    output = directory / "levels"
    rows = level_scripts()
    packages = build(rows)
    if (len(worlds) != 43 or {(w.disc, w.fog) for w in worlds} != _inventory().keys()
            or len(rows) != 26 or sum(r["size"] for r in rows) != 97332):
        raise ValueError("Incomplete US script inventory")
    banks = {"INIT", "MOVIE", "MENU", "TITLE", *(w.bank for w in worlds)}
    objects = {n for w in worlds for n, _, _ in w.bnr if "BNR/" + n != SCENERY}
    if (len(objects) != 37 or len(banks) != 26
            or not all(re.fullmatch("[A-Z0-9]+", tag) for tag in banks)
            or not all(re.fullmatch(r"OBJ_[A-Z0-9]+\.BNR", n) for n in objects)):
        raise ValueError("Invalid US bank inventory")
    overlays = {tag + ".OVL": (directory / "overlays" / (tag + ".OVL")).read_bytes()
                for tag in banks}
    modules = {name: (directory / "bnr" / name).read_bytes() for name in objects}
    modules["OBJ_SCEN.BNR"] = (directory / "inherited/OBJ_SCEN.BNR").read_bytes()
    audit = {}
    for disc, path in zip(EXECUTABLES, archives, strict=True):
        sectors = dict(RECORD.iter_unpack(packages[disc]))
        jobs = [w for w in worlds if w.disc == disc]
        with ZipFile(path) as archive:
            track, = [n for n in archive.namelist() if n.lower().endswith(".bin")]
            with archive.open(track) as stream:
                audit[EXECUTABLES[disc]] = write_disc(disc, RetailDisc(stream), output, sectors,
                                                      jobs, overlays, modules)
    records = [r for group in audit.values() for r in group]
    if ({r["source"] for r in records} != {s["id"] for s in rows}
            or sum(r["modules"] for r in records) != 217 or sum(r["inherited"] for r in records) != 2):
        raise ValueError("Incomplete script or object placements")
    (output / "audit.json").write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
    print(f"Verified {len(records)} complete FOGs from {len(rows)} distinct script sources")
