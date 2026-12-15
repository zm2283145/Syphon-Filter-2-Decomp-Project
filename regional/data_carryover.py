"""Check unchanged US C data and scripts against both discs of every PAL retail build.

Run under Linux/WSL. This independent ledger never changes ByteMatch scope.
"""
import argparse
from bisect import bisect_right
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json
import struct
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "tools"))
from bootstrap_matching import bootstrap
from main_data_progress import main_data_objects, retail_slice, verify_main_data_inputs
from match_overlay_data import assemble_object, link_object, parts_of, sha256
from mips_align import sext16, startup_gp
from level_script_asm import assemble
from level_script_progress import level_script_source, level_scripts
from mission_matches import digest, files_for, placements
from overlay_inventory import Disc, disc_payloads, fog
from standalone_data import TITLE_OBJECTS

BUILD = ROOT / "local/build/pal_data"
LEDGER = HERE / "data_carryover.json"
MOVIE = "BIN/MOVIE.OVL"
LOAD = 0x80010000


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def read_release(root, folders, build, inventory):
    def image(folder):
        path, = (root / "local/images" / folder).glob("*.bin")
        return path

    return read_pair([image(folder) for folder in folders], build, inventory)


def read_pair(images, build, inventory):
    """Pin both disc images by their executables and every relevant module copy."""
    version = build["version"]
    pending = placements(inventory, version)
    modules, scripts, executables = {}, {}, []

    def observe(kind, path, name, data, logical=None):
        key = number, path, kind + "/" + name
        if key not in pending:
            if kind == "bnr" or (kind == "fog_overlay" and "BIN/" + name not in inventory["standalone"]):
                raise ValueError(f"Unexpected placement: {key}")
            return
        file, digest, whole = pending.pop(key)
        if sha256(data) != whole or modules.setdefault(file, data) != data:
            raise ValueError(f"Different module copy: {key}")
        if digest != whole and (not logical or not data.startswith(logical) or sha256(logical) != digest):
            raise ValueError(f"Wrong logical prefix: {key}")

    for number, image in enumerate(images, 1):
        resident = disc_payloads(image, build, number, inventory["standalone"], observe)
        for name, payload in resident.items():
            if modules.setdefault("BIN/" + name, payload) != payload:
                raise ValueError(f"Unequal standalone copies: {name}")
        disc = Disc(image)
        try:
            exe = build["executable"]
            if number == 2:
                exe = "SCUS_944.92" if exe == "SCUS_944.51" else exe.replace("_0", "_1")
            for row in disc.inventory():
                path = row["path"].upper()
                if path == exe:
                    executables.append(disc.read(row["lba"], row["size"]))
                if not path.endswith(".FOG"):
                    continue
                _, total, members = fog.parse(disc.read(row["lba"], 2048), name_len=20)
                for name, start, count in members:
                    if not count or not name.endswith(".SS"):
                        continue
                    key = number, path, name
                    if (key in scripts or not 1 <= start < start + count <= total
                            or (start + count) * 2048 > row["size"]):
                        raise ValueError(f"Invalid script allocation: {key}")
                    payload = disc.read(row["lba"] + start, count * 2048)
                    if len(payload) != count * 2048:
                        raise ValueError(f"Short script read: {key}")
                    scripts[key] = payload
        finally:
            disc.f.close()
    if (pending or len(executables) != 2 or executables[0] != executables[1]
            or sha256(executables[0]) != build["executable_sha256"]):
        raise ValueError(f"Incomplete or inconsistent release: {version}")
    return executables[0], modules, scripts


def script_matches(rows, us, target):
    """Use the project's distinct-container unit. Sector slack never counts."""
    matches = {}
    expected = set()
    for row in rows:
        built = assemble(level_script_source(row).read_text(encoding="latin-1"))
        if len(built) != row["size"] or sha256(built) != row["sha256"]:
            raise ValueError(f"US script rebuild differs: {row['id']}")
        keys = [({1: 1, 3: 2}[i["disc"]], i["fog"], i["entry"]) for i in row["instances"]]
        expected.update(keys)
        if not all(us[k][:len(built)] == built for k in keys):
            raise ValueError(f"Wrong US script copy: {row['id']}")
        if all(target[k][:len(built)] == built for k in keys):
            matches[row["id"]] = len(built)
    if expected != us.keys() or expected != target.keys():
        raise ValueError("Unaccounted script placement")
    return matches


def unique(haystack, needle):
    pos = haystack.find(needle)
    if pos >= 0 and haystack.find(needle, pos + 1) == -1:
        return pos
    return None


def section_locations(parts, us, pal, start, end, target, limit):
    """Long unique matches anchor each section. Interpolate only equal shifts."""
    source = retail_slice(us, start, end - start)
    dest = retail_slice(pal, target, limit - target)
    anchors = {start: target, end: limit}
    for p in parts:
        address = int(p["address"], 16)
        block = retail_slice(us, address, p["size"])
        if len(block) < 16 or unique(source, block) is None:
            continue
        pos = unique(dest, block)
        if pos is not None and pos % 4 == 0:
            for old, new in ((address, target + pos), (address + len(block), target + pos + len(block))):
                if anchors.setdefault(old, new) != new:
                    raise ValueError(f"Conflicting section anchors at {old:#x}")
    keys = sorted(anchors)
    if any(anchors[a] >= anchors[b] for a, b in zip(keys, keys[1:])):
        raise ValueError("Ambiguous section order")
    result = {}
    for p in parts:
        a = int(p["address"], 16)
        b = a + p["size"]
        left = keys[bisect_right(keys, a) - 1]
        right = keys[bisect_right(keys, b - 1)]
        if anchors[left] - left == anchors[right] - right:
            result[a] = a + anchors[left] - left
    return result


def main_locations(us, pal, build, scope, parts):
    """Use independent PAL boundaries, including the end of the animation archive."""
    pc, = struct.unpack_from("<I", pal, 0x10)
    entry = struct.unpack("<33I", retail_slice(pal, pc, 132))
    gp = int(build["startup_gp"], 16)
    if (entry[0] >> 16 != 0x3C02 or entry[1] >> 16 != 0x2442
            or entry[4] != 0xAC400000 or startup_gp(entry, pc) != gp):
        raise ValueError("Unrecognized startup BSS clear or GP")
    bss = ((entry[0] & 0xFFFF) << 16) + sext16(entry[1] & 0xFFFF)
    rdata = int(scope["end"], 16)
    hmd = next(p for p in parts if p["name"] == "MainDataHmdLighting")
    prefix = retail_slice(us, int(hmd["address"], 16), hmd["size"])
    pos = unique(retail_slice(pal, rdata, gp - rdata), prefix)
    if pos is None or pos % 4 or not rdata < rdata + pos < gp < bss:
        raise ValueError("Missing PAL initialized data boundary")
    bounds = [rdata, rdata + pos, gp, bss]
    config = load(ROOT / "config/main_data_scope.json")
    locations = {}
    for section, lo, hi in zip(config["sections"], bounds[:-1], bounds[1:], strict=True):
        a, b = int(section["start"], 16), int(section["end"], 16)
        members = [p for p in parts if a <= int(p["address"], 16) < b]
        locations.update(section_locations(members, us, pal, a, b, lo, hi))

    # The old regional exclusion includes the CAS and XA tables after the HOG.
    archive, = (item for item in scope["exclusions"]
                if int(item["end"], 16) - int(item["start"], 16) == 0x800EFC6C - 0x800C33F0
                and retail_slice(pal, int(item["start"], 16), 4) == struct.pack("<I", 0x3888AF5B))
    base = int(archive["start"], 16)
    header = retail_slice(pal, base, 0x9B4)
    if struct.unpack_from("<5I", header) != (0x3888AF5B, 166, 0x14, 0x2B0, 0x9B4):
        raise ValueError("Unexpected player animation directory")
    offsets = struct.unpack_from("<167I", header, 0x14)
    first = base + len(header) + offsets[-1]
    if (offsets[0] or any(a >= b for a, b in zip(offsets, offsets[1:]))
            or first + (0x800EFC6C - 0x800ECA5C) != int(archive["end"], 16)):
        raise ValueError("Unexpected animation archive extent")
    for row in config["embedded_data"]:
        a, b = int(row["start"], 16), int(row["end"], 16)
        if a >= 0x800ECA5C:
            locations[a] = first + a - 0x800ECA5C
        else:
            # Includes both flanks so eight zero bytes cannot identify a global.
            window = retail_slice(us, a - 16, b - a + 32)
            pos = unique(retail_slice(pal, LOAD, base - LOAD), window)
            if pos is not None and pos % 4 == 0:
                locations[a] = LOAD + pos + 16
    return locations


def rebase(row, locations):
    """Relocate each section and its own labels independently."""
    parts = parts_of(row)
    symbols = {}
    for name, value in row.get("symbols", {}).items():
        address = int(value, 16)
        start, = [int(p["address"], 16) for p in parts
                  if 0 <= address - int(p["address"], 16) < p["size"]]
        symbols[name] = hex(locations[start] + address - start)
    moved = [dict(p, address=hex(locations[int(p["address"], 16)])) for p in parts]
    if "parts" in row:
        return dict(row, symbols=symbols, parts=moved)
    return dict(row, symbols=symbols, address=moved[0]["address"])


def nonoverlapping(matches):
    end = 0
    for address, size in sorted(matches.values()):
        if address < end:
            raise ValueError(f"Overlapping PAL objects at {address:#x}")
        end = address + size


def overlay_rows():
    config = load(ROOT / "config/overlay_data_objects.json")
    rows = config["objects"]
    movie = load(ROOT / "config/movie_data_globals.json")
    rows.append(dict(movie, section="data", address=movie["link_address"]))
    for stem, offset, size in TITLE_OBJECTS:
        row = load(ROOT / f"config/title_{stem}_data.json")
        # The expanded PAL movie descriptor has a different extent.
        rows.append(dict(row, section="data", address=row["link_address"],
                         title_offset=offset if size == row["size"] else None))
    return config["files"], rows


def overlay_bases(build, scope, ledger, inventory):
    version = build["version"]
    manifest = load(HERE / (version + ".json"))
    bases = {}
    for key, info in scope["overlays"].items():
        file = info["file"]
        functions = [r for r in manifest["functions"] if r.get("target_file") == file]
        base, = {int(r["address"], 16) - int(r["target_file_offset"], 16) for r in functions}
        if (any(r["target_file_sha256"] != info["file_sha256"] for r in functions)
                or inventory["standalone"][file]["builds"][version] != info["file_sha256"]):
            raise ValueError(f"Inconsistent overlay reference: {key}")
        bases[file] = base
    entry = ledger["builds"][version]
    group = ledger["groups"][entry["group"]]
    modules = files_for(inventory, version)
    if (entry["exe"] != build["executable_sha256"] or digest(group) != entry["group"]
            or digest(modules) != group["payloads"]):
        raise ValueError(f"Wrong mission bindings: {version}")
    for file in modules:
        # BNR data uses module-relative offsets in the US data manifest.
        bases[file] = 0 if file.startswith("BNR/") else int(group["anchor"], 16)
    return bases


def overlay_offset(row, scope):
    file = row["file"]
    offset = int(row["file_offset"], 16)
    if not file.startswith("BIN/") or offset == 0:
        return offset
    info = scope["overlays"][Path(file).stem]
    end = int(info["code_end"], 16)
    if file == MOVIE and row["section"] == "data":
        if end + 4160 + 0x430 != info["file_size"]:
            raise ValueError("Unexpected MOVIE BSS boundary")
        return end + offset - 0x4580
    if "title_offset" in row:
        return None if row["title_offset"] is None else end + row["title_offset"]
    if row["section"] == "rdata":
        return offset if offset + row["size"] <= int(info["code_start"], 16) else None
    # No independent placement for the PAL TITLE icons or the 32-byte gap.
    return None if file == "BIN/TITLE.OVL" else end


def slice_at(image, address, size):
    data, base = image
    offset = address - base
    if offset < 0 or offset + size > len(data):
        raise ValueError(f"Data outside image at {address:#x}")
    return data[offset:offset + size]


def match(row, reference, locations, images):
    """Build the US owner once and relink at every distinct PAL placement."""
    parts = parts_of(row)
    addresses = [int(p["address"], 16) for p in parts]
    candidates = {}
    for version, placement in locations.items():
        image = images[version]
        if not all(a in placement for a in addresses):
            continue
        targets = tuple(placement[a] for a in addresses)
        for p, a, t in zip(parts, addresses, targets):
            block = slice_at(reference, a, p["size"])
            if sha256(block) != p["target_sha256"]:
                raise ValueError(f"Wrong US data: {p['unit']}")
            if slice_at(image, t, p["size"]) == block:
                candidates.setdefault(targets, []).append((version, p["unit"], t, block))
    if not candidates:
        return []
    if row.get("external_symbols"):
        # One packed SPU table has a fixed US link constant. Never infer a
        # regional symbol from the bytes we are testing.
        if row["external_symbols"] != {"L_800E8000": "0x800E8000"} or row["name"] != "MainData_8011E444":
            raise ValueError(f"Unreviewed external binding: {row['name']}")
    assembly, obj = assemble_object(row, BUILD / "us")
    compiled = link_object(row, BUILD / "us", assembly, obj)
    for p, a in zip(parts, addresses):
        if compiled[p["unit"]] != slice_at(reference, a, p["size"]):
            raise ValueError(f"US rebuild differs: {p['unit']}")
    matches = []
    for targets, group in candidates.items():
        moved = rebase(row, dict(zip(addresses, targets)))
        linked = link_object(moved, BUILD / group[0][0], assembly, obj)
        for version, unit, address, expected in group:
            if linked[unit] != expected:
                raise ValueError(f"PAL relink differs: {version} {unit}")
            matches.append((version, unit, address, len(expected)))
    return matches


def audit(root):
    registry = load(HERE / "versions.json")
    config = load(ROOT / "config/main_data_objects.json")
    inventory = load(HERE / "overlay_inventory.json")
    ledger = load(HERE / "mission_matches.json")
    parts = [p for p in main_data_objects() if p["section"] != "sdk"]
    files, overlays = overlay_rows()
    scripts = level_scripts()
    baseline = dict(version=config["version"], executable="SCUS_944.51",
                    executable_sha256=config["target_executable_sha256"])
    us, originals, us_scripts = read_release(root, ["disc1", "disc3"], baseline, inventory)
    verify_main_data_inputs(us)
    for file, info in files.items():
        if sha256(originals[file]) != info["sha256"]:
            raise ValueError(f"Wrong US overlay: {file}")

    images, locations, modules, bases, scopes, shared_scripts = {}, {}, {}, {}, {}, {}
    for build in registry["builds"]:
        v = build["version"]
        scope = scopes[v] = load(HERE / "scopes" / (v + ".json"))
        prefix = Path(build["default_input"]).parent.name.removesuffix("-d1")
        pal, modules[v], containers = read_release(root, [prefix + "-d1", prefix + "-d2"], build, inventory)
        for alias in registry["aliases"]:
            if alias["same_as"] == v:
                dirs = [alias["build"] + suffix for suffix in ("-d1", "-d2")]
                if read_release(root, dirs, build, inventory) != (pal, modules[v], containers):
                    raise ValueError(f"Different alias: {alias['build']}")
        images[v] = pal, LOAD - 0x800
        locations[v] = main_locations(us, pal, build, scope["main"], parts)
        bases[v] = overlay_bases(build, scope, ledger, inventory)
        shared_scripts[v] = script_matches(scripts, us_scripts, containers)

    bootstrap()
    results = {v: {} for v in images}
    with ThreadPoolExecutor(max_workers=6) as pool:
        jobs = [pool.submit(match, r, (us, LOAD - 0x800), locations, images) for r in config["objects"]]
        for row in overlays:
            file = row["file"]
            old_base = int(files[file]["load_address"], 16)
            old = int(row["address"], 16)
            if old != old_base + int(row["file_offset"], 16):
                raise ValueError(f"Bad US address: {row['name']}")
            placements_by_version, targets = {}, {}
            for v in images:
                offset = overlay_offset(row, scopes[v])
                if offset is not None:
                    base = bases[v][file]
                    placements_by_version[v] = {old: base + offset}
                    targets[v] = modules[v][file], base
            jobs.append(pool.submit(match, row, (originals[file], old_base), placements_by_version, targets))
        for job in jobs:
            for v, unit, address, size in job.result():
                if unit in results[v]:
                    raise ValueError(f"Duplicate unit: {unit}")
                results[v][unit] = address, size

    return summarize(parts, overlays, scripts, results, shared_scripts)


def summarize(parts, overlays, scripts, results, shared_scripts):
    owners = {p["name"]: "MAIN" for p in parts}
    owners.update({r["name"]: r["file"] for r in overlays})
    layouts = []
    for v, matches in results.items():
        for file in set(owners.values()):
            nonoverlapping({u: span for u, span in matches.items() if owners[u] == file})
        addresses = {k: f"0x{a:08X}" for k, (a, _) in sorted(matches.items())}
        for layout in layouts:
            if layout["addresses"] == addresses and layout["scripts"] == shared_scripts[v]:
                layout["versions"].append(v)
                break
        else:
            sizes = [s for u, (_, s) in matches.items() if owners[u] == "MAIN"]
            layouts.append(dict(versions=[v], main_units=len(sizes), main_bytes=sum(sizes),
                                overlay_bytes=sum(s for _, s in matches.values()) - sum(sizes),
                                script_bytes=sum(shared_scripts[v].values()),
                                scripts=shared_scripts[v], addresses=addresses))
    totals = dict(us_main_units=len(parts), us_main_bytes=sum(p["size"] for p in parts),
                  us_overlay_bytes=sum(r["size"] for r in overlays),
                  us_script_bytes=sum(r["size"] for r in scripts))
    # Keep the full denominator including out-of-scope SDK tags and ARENA1 switch.
    report = load(ROOT / "config/progress/SCUS_944.51_MAIN/report.json")
    total = int(report["measures"]["total_data"])
    if total != totals["us_main_bytes"] + totals["us_overlay_bytes"] + totals["us_script_bytes"] + 24 + 80:
        raise ValueError("Reconcile US data scope before reporting carryover")
    for layout in layouts:
        layout["total_bytes"] = layout["main_bytes"] + layout["overlay_bytes"] + layout["script_bytes"]
    return dict(us_tracked_bytes=total, **totals, layouts=layouts)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT, help="Directory containing local/images/")
    parser.add_argument("--write", action="store_true", help="Replace the tracked address ledger")
    args = parser.parse_args()
    result = audit(args.root)
    for layout in result["layouts"]:
        print(", ".join(layout["versions"]), layout["main_units"], "MAIN units,",
              layout["main_bytes"], "MAIN bytes,", layout["overlay_bytes"], "overlay bytes,",
              layout["script_bytes"], "script bytes,",
              f"{layout['total_bytes']}/{result['us_tracked_bytes']} tracked US data bytes")
    if args.write:
        LEDGER.write_bytes((json.dumps(result, indent=2) + "\n").encode())
    elif result != load(LEDGER):
        raise SystemExit("PAL data carryover differs from the tracked ledger")


if __name__ == "__main__":
    main()
