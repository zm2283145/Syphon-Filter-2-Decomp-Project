"""Private US PS-X EXE pack. Only excluded resource members require donor bytes."""
import struct

import combined as c
import completion
import overlay_files


ORIGIN = 0x80010000
SECTOR = 2048
OVERLAYS = {"INIT.OVL", "MOVIE.OVL", "TITLE.OVL"}


def header(entry, size):
    if entry & 3 or not ORIGIN <= entry < ORIGIN + size or size % SECTOR:
        raise ValueError("Invalid executable entry or payload length")
    out = bytearray(SECTOR)
    out[:8] = b"PS-X EXE"
    struct.pack_into("<IIII", out, 16, entry, 0, ORIGIN, size)
    struct.pack_into("<I", out, 48, 0x80200000 - 16)
    area = b"Sony Computer Entertainment Inc. for North America area"
    out[76:76 + len(area)] = area
    return bytes(out)


def members(resource, count):
    """Validate the terminal offset, including alignment outside the HOG."""
    stamp, rows = c.hog.parse(resource)
    offsets, names, start = struct.unpack_from("<III", resource, 8)
    if (len(rows) != count or len({r[0] for r in rows}) != count
            or offsets != 20 or names != 20 + 4 * (count + 1)):
        raise ValueError("Invalid HOG directory")
    terminal = start + struct.unpack_from("<I", resource, names - 4)[0]
    if terminal > len(resource) or any(resource[terminal:]):
        raise ValueError("Invalid HOG terminal offset")
    blocks = []
    for i, (name, pos, length) in enumerate(rows):
        end = terminal if i == count - 1 else pos + length
        if not name or pos % 4 or not start <= pos < end <= terminal or end % 4:
            raise ValueError("Invalid HOG member extent")
        blocks.append((name, resource[pos:end]))
    return stamp, blocks


def pack(stamp, blocks):
    """Generate a fresh HOG directory, names, offsets and alignment."""
    names, data = bytearray(), bytearray()
    offsets = [0]
    for name, blob in blocks:
        names.extend(name.encode("ascii") + b"\x00")
        data.extend(blob)
        offsets.append(len(data))
    names.extend(bytes(-len(names) % 4))
    start = 20 + 4 * len(offsets)
    directory = struct.pack("<5I", stamp, len(blocks), 20, start, start + len(names))
    return directory + struct.pack(f"<{len(offsets)}I", *offsets) + names + data


def repack(resource, count, alignment, overlays=None, origin=0):
    stamp, entries = members(resource, count)
    replaced = set()
    rebuilt = []
    for name, blob in entries:
        if name.endswith(".OVL"):
            if overlays is None or name not in OVERLAYS or overlays[name] != blob:
                raise ValueError(f"Unexpected or mismatched load member {name}")
            blob = overlays[name]
            replaced.add(name)
        elif name == "TITLE.HOG" and overlays is not None:
            blob = repack(blob, 7, 4)
        elif name.endswith(".TIM"):
            if c.psximg.parse_tim(blob, 0)["size"] != len(blob):
                raise ValueError("Unexpected texture extent")
        rebuilt.append((name, blob))
    if overlays is not None and replaced != OVERLAYS:
        raise ValueError("Incomplete XLOAD overlay set")
    result = pack(stamp, rebuilt)
    # The final HOG aligns the entire executable, including its load address.
    result += bytes(-(origin + len(result)) % alignment)
    if result != resource:
        raise ValueError("Invalid repacked HOG or alignment")
    return result


def native(parts, config):
    plan = [dict(u, kind="code") for u in completion.bytematch.expected_units(config)]
    plan.extend(dict(r) for r in completion.expected_main_data_units())
    for u in plan:
        start = u["file_offset"] - SECTOR if "file_offset" in u else u["address"] - ORIGIN
        u["file_offset"] = start
    # The 48-byte patch buffer is a real, separately checked zero declaration.
    patch, = [p for p in parts if p[0] == 0x8001122C]
    if patch != (0x8001122C, bytes(48), "data"):
        raise ValueError("Wrong patch buffer")
    limit = c.BSS[0] - ORIGIN
    other = [p for p in parts if p[0] != patch[0]]
    out = bytearray(overlay_files.emit(other, plan, ORIGIN, limit, limit, limit))
    start = patch[0] - ORIGIN
    out[start:start + 48] = patch[1]
    return out, sum(r["size"] for r in plan)


def build(path, parts, main):
    config = c.config("bytematch")
    _, images, base = main
    if (base != ORIGIN - SECTOR or len(images) != 2 or
            any(c.digest(img) != config["target_executable_sha256"] for img in images)):
        raise ValueError("Unauthenticated executable resource donor")
    code, tracked = native(parts, config)
    entry, = struct.unpack_from("<I", path.read_bytes(), 24)
    header_info = {s["name"]: s["value"] for s in c.read_elf(path)["symbols"] if s["binding"]}
    row, = [r for r in c.config("main_data_scope")["excluded"] if r["name"] == "embedded_hogs"]
    loads, end = int(row["start"], 16), int(row["end"], 16)
    anim, stop = header_info["D_800C33F0"], header_info["gCASDat"]
    if (entry != header_info["__SN_ENTRY_POINT"] or loads != header_info["gINTRFACEHog"]
            or end != len(images[0]) + base or not ORIGIN < anim < stop < c.BSS[0] < loads
            or any(a < stop and anim < a + len(data) for a, data, _ in parts)):
        raise ValueError("Inconsistent executable layout")
    animation = repack(images[0][anim - base:stop - base], 166, 4)
    code[anim - ORIGIN:stop - ORIGIN] = animation
    textures, xload = header_info["D_80190418"], header_info["D_801B92A8"]
    if (c.archive_origins(images[0], base, loads) !=
            {s: header_info[s] for s in ("gINTRFACEHog", "D_80190418", "D_801B92A8")}):
        raise ValueError("Inconsistent archive origins")
    overlays = {n: (path.parent / "overlays" / n).read_bytes() for n in OVERLAYS}
    group = (repack(images[0][loads - base:textures - base], 87, 8)
             + repack(images[0][textures - base:xload - base], 97, 8)
             + repack(images[0][xload - base:end - base], 8, SECTOR, overlays, xload))
    payload = code + bytes(loads - c.BSS[0]) + group
    result = header(entry, len(payload)) + payload
    if any(result != image for image in images):
        raise ValueError("Packed executable differs from the US discs")
    output = path.parent / "repacked.ps-exe"
    output.write_bytes(result)
    if output.read_bytes() != result:
        raise ValueError("Executable write failed")
    print(f"Verified {len(result)}-byte PS-X EXE pack against both US discs")
    return dict(file=output.name, size=len(result), sha256=c.digest(result), entry=entry,
                tracked=tracked, sections=len(parts), allocated=sum(len(blob) for _, blob, _ in parts),
                animation=len(animation), load_group=len(group), overlays=sum(map(len, overlays.values())))
