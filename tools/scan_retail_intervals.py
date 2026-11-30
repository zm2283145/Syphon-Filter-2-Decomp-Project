"""Find conservative exact core-code interval candidates in a retail PS-X EXE.

Every source interval comes from a prototype linker map. A unique byte hit in
the retail payload is useful triage evidence, but is not by itself proof that
the target bytes are executable or retain the source function's identity.
"""

import argparse
import json
from pathlib import Path

from compare_sf1_maps import read_exe, read_map


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("prototype_map", type=Path)
    parser.add_argument("prototype_exe", type=Path)
    parser.add_argument("retail_exe", type=Path)
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    source = read_map(args.prototype_map)
    original, src_load, src_size = read_exe(args.prototype_exe)
    retail, dst_load, dst_size = read_exe(args.retail_exe)
    payload = retail[2048:2048 + dst_size]
    hits = []
    for name, address in sorted(source["names"].items()):
        length = source["ends"][address] - address
        if length < 32 or length % 4:
            continue
        offset = 2048 + address - src_load
        if not (2048 <= offset and offset + length <= 2048 + src_size):
            continue
        needle = original[offset:offset + length]
        if len(set(needle)) < 8:
            continue
        first = payload.find(needle)
        if first < 0 or first % 4 or payload.find(needle, first + 1) >= 0:
            continue
        hits.append({"name": name, "bytes": length,
                     "prototype_address": f"0x{address:08X}",
                     "retail_candidate_address": f"0x{dst_load + first:08X}"})
    result = {
        "prototype_named_core_symbols": len(source["names"]),
        "unique_exact_retail_candidates_at_least_32_bytes": len(hits),
        "candidate_bytes_unadjusted_for_overlap": sum(item["bytes"] for item in hits),
        "candidates": hits,
    }
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: v for k, v in result.items() if k != "candidates"}, indent=2))
    print("Examples:", ", ".join(hit["name"] for hit in hits[:20]))


if __name__ == "__main__":
    main()
