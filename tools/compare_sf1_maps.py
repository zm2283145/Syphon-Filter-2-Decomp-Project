"""Compare named core-code intervals in two Psy-Q linker maps.

The maps and PS-X executables are user-supplied, untracked inputs. A matching
name does not establish matching code. Exact bytes are compared only when the
two maps give an equal, nontrivial interval up to the next named address.
"""

import argparse
import collections
import json
import re
import struct
from pathlib import Path


SYMBOL = re.compile(r"^\s*([0-9A-F]{8})\s+(\S+)\s*$", re.MULTILINE)
SECTION = re.compile(
    r"^\s*([0-9A-F]{8})\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s+"
    r"([0-9A-F]{8})\s+(\S+)\s+(\S+)\s*$", re.MULTILINE
)


def read_map(path: Path):
    raw = path.read_text(encoding="ascii")
    alpha, ordered = raw.split("Address  Names in address order", 1)
    listed = [(int(address, 16), name) for address, name in SYMBOL.findall(alpha)]
    again = [(int(address, 16), name) for address, name in SYMBOL.findall(ordered)]
    if collections.Counter(listed) != collections.Counter(again):
        raise ValueError(f"Map symbol listings disagree: {path}")
    sections = [
        (int(start, 16), int(stop, 16), group, name)
        for start, stop, _size, _obj, group, name in SECTION.findall(alpha)
    ]
    start, stop, _, _ = next(s for s in sections if s[2:] == ("text", ".text"))
    names = collections.defaultdict(set)
    for address, name in listed:
        if start <= address <= stop and not name.startswith("_"):
            names[name].add(address)
    unique = {name: next(iter(addresses)) for name, addresses in names.items() if len(addresses) == 1}
    # Include linker labels when finding the next boundary, even though those
    # labels are not counted as candidate function names.
    addresses = sorted({address for address, _name in listed if start <= address <= stop})
    ends = {address: addresses[i + 1] if i + 1 < len(addresses) else stop + 1
            for i, address in enumerate(addresses)}
    return {"names": unique, "ends": ends, "text_start": start, "text_end": stop}


def read_exe(path: Path):
    data = path.read_bytes()
    if not data.startswith(b"PS-X EXE"):
        raise ValueError(f"Not a PS-X EXE: {path}")
    load, size = struct.unpack_from("<II", data, 0x18)
    if len(data) < 2048 + size:
        raise ValueError(f"Truncated executable: {path}")
    return data, load, size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sf1_map", type=Path)
    parser.add_argument("sf1_exe", type=Path)
    parser.add_argument("sf2_map", type=Path)
    parser.add_argument("sf2_exe", type=Path)
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    first, second = read_map(args.sf1_map), read_map(args.sf2_map)
    exe1, load1, size1 = read_exe(args.sf1_exe)
    exe2, load2, size2 = read_exe(args.sf2_exe)
    shared = sorted(first["names"].keys() & second["names"].keys())
    exact = []
    for name in shared:
        a1, a2 = first["names"][name], second["names"][name]
        length1, length2 = first["ends"][a1] - a1, second["ends"][a2] - a2
        if length1 != length2 or length1 < 16 or length1 % 4:
            continue
        off1, off2 = 2048 + a1 - load1, 2048 + a2 - load2
        if not (2048 <= off1 < 2048 + size1 and 2048 <= off2 < 2048 + size2):
            continue
        if exe1[off1:off1 + length1] == exe2[off2:off2 + length1]:
            exact.append({"name": name, "bytes": length1,
                          "sf1_address": f"0x{a1:08X}", "sf2_address": f"0x{a2:08X}"})
    result = {
        "sf1_named_core_symbols": len(first["names"]),
        "sf2_named_core_symbols": len(second["names"]),
        "shared_named_core_symbols": len(shared),
        "exact_equal_interval_matches_at_least_16_bytes": len(exact),
        "exact_equal_interval_bytes": sum(item["bytes"] for item in exact),
        "exact": exact,
    }
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({key: value for key, value in result.items() if key != "exact"}, indent=2))
    print("Example exact matches:", ", ".join(item["name"] for item in exact[:20]))


if __name__ == "__main__":
    main()
