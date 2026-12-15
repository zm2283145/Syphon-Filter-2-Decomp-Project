"""Emit full US overlay files from the joint ELF's load segments.

The layout comes from the existing allocation inventory, BSS bounds and
mission DLF lengths. Original file bytes are comparison inputs only.
"""
from collections import defaultdict
import struct

import combined as c
from overlay_link import BANKS, WINDOWS, load_address
from overlay_progress import expected_overlay_units


def segments(raw):
    """Index PT_LOAD by physical load address, never by shared execution address."""
    if raw[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<HH", raw, 16) != (2, 8):
        raise ValueError("Expected linked ELF32 MIPS image")
    start, = struct.unpack_from("<I", raw, 28)
    step, count = struct.unpack_from("<HH", raw, 42)
    if step != 32 or not count or start + step * count > len(raw):
        raise ValueError("Invalid program header table")
    loads, ranges = {}, []
    for pos in range(start, start + step * count, step):
        kind, off, addr, load, size, memory, flags, _ = struct.unpack_from("<8I", raw, pos)
        if kind != 1:
            continue
        if (not memory or size not in (0, memory) or load in loads or load + memory > 2**32
                or size and (off < start + step * count or off + size > len(raw))):
            raise ValueError("Invalid or duplicate load segment")
        loads[load] = (addr, memory, raw[off:off + size], flags)
        if size:
            ranges.append((off, off + size))
    for spans in (sorted(ranges), sorted((k, k + v[1]) for k, v in loads.items())):
        if any(end > following for (_, end), (following, _) in zip(spans, spans[1:])):
            raise ValueError("Overlapping load segments")
    return loads


def collect(loads, expected, tags, *, windows=None):
    banks = defaultdict(list)
    for section, (owner, (address, size, digest)) in expected.items():
        tag = tags[owner]
        load = address if tag in ("MAIN", "INIT") else load_address(tag, address, size, windows=windows)
        if load not in loads:
            raise ValueError(f"Missing segment for {tag} {section}")
        addr, memory, data, flags = loads.pop(load)
        if ((address, size) != (addr, memory) or (digest is None) != (not data)
                or data and digest != c.digest(data)):
            raise ValueError(f"Wrong segment for {tag} {section}")
        if data and tag in (*WINDOWS, "INIT", "MAIN"):
            code = section.startswith(".text.")
            if code != bool(flags & 1):
                raise ValueError(f"Wrong segment permissions for {tag} {section}")
            banks[tag].append((addr, data, "code" if code else "data"))
    if loads or banks.keys() != {*WINDOWS, "INIT", "MAIN"}:
        raise ValueError("Unaccounted load segment or missing overlay")
    return banks


def emit(parts, plan, base, limit, extent, size):
    """Emit bytes only where every allocation has exactly one segment owner."""
    if not 0 < limit <= extent <= size:
        raise ValueError("Invalid overlay extent")
    out = bytearray(extent)
    owned = bytearray(limit)
    kind_id = {"code": 1, "data": 2}
    for addr, data, kind in parts:
        start = addr - base
        end = start + len(data)
        if not 0 <= start < end <= limit or any(owned[start:end]):
            raise ValueError("Overlapping or out-of-range overlay segment")
        out[start:end] = data
        owned[start:end] = bytes([kind_id[kind]]) * len(data)
    for unit in plan:
        start = unit["file_offset"]
        length = unit.get("allocation_size", unit["size"])
        end = start + length
        if (not unit["recovered"] or not 0 <= start < end <= limit
                or owned[start:end] != bytes([kind_id[unit["kind"]]]) * length
                or c.digest(out[start:end]) != unit["target_sha256"]):
            raise ValueError(f"Missing or inconsistent overlay allocation {unit['name']}")
        owned[start:end] = bytes(length)
    if any(owned) or not parts:
        raise ValueError("Unowned overlay bytes")
    return bytes(out) + b"\xcd" * (size - extent)


def build(path, expected, tags, runs, worlds):
    banks = collect(segments(path.read_bytes()), expected, tags)
    main = banks.pop("MAIN")
    plan = defaultdict(list)
    for unit in expected_overlay_units():
        plan[unit["file"]].append(unit)
    scope = c.config("overlay_data_scope")
    missions = {r["id"]: r for r in c.config("mission_overlay_scope")["overlays"]}
    if set(BANKS[1:]) != missions.keys() or len(worlds) != 43:
        raise ValueError("Incomplete mission inventory")
    built, audit = {}, {}
    for tag, parts in sorted(banks.items()):
        result, (_, images, base), _, _ = runs[tag]
        if tag in missions:
            row = missions[tag]
            filename = row["file"]
            instances = [w for w in worlds if w.bank == tag]
            extent, = {w.extent for w in instances}
            limit = extent
            size = (extent + 2047) & ~2047
            digest = row["file_sha256"]
            if size != row["file_size"] or not len(images) == len(instances) == len(row["instances"]):
                raise ValueError(f"{tag}: incorrect mission sector count or placements")
        else:
            name = tag + ".OVL"
            filename = "BIN/" + name
            spec = scope["retail_files"][name]
            bss, = [r for r in scope["confirmed_bss"] if r["file"] == name]
            limit = bss["start"]
            extent = size = spec["size"]
            digest = spec["sha256"]
            if (len(images) != 2 or bss["end"] != size
                    or tuple(result["bss"]) != (base + limit, base + extent)):
                raise ValueError(f"{tag}: inconsistent BSS suffix or disc count")
        data = emit(parts, plan[filename], base, limit, extent, size)
        if c.digest(data) != digest or any(data != img for img in images):
            raise ValueError(f"{tag}: complete overlay differs from US placement")
        used = sum(len(blob) for _, blob, _ in parts)
        audit[tag] = dict(file=filename, size=size, sha256=digest, placements=len(images),
                          segments=len(parts), linked=used, zero_fill=extent - used, sector_fill=size - extent)
        built[tag] = data
    directory = path.parent / "overlays"
    directory.mkdir(exist_ok=True)
    for tag, data in built.items():
        target = directory / (tag + ".OVL")
        target.write_bytes(data)
        if target.read_bytes() != data:
            raise ValueError(f"Writing {tag} failed")
    print(f"Verified {len(audit)} complete OVL files in {sum(r['placements'] for r in audit.values())} placements")
    return audit, main
