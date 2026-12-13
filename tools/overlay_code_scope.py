#!/usr/bin/env python3
"""Inspect or verify the SF2 retail overlay code inventory.

The report is in file-offset coordinates. It does not infer runtime addresses
or award C credit to prototype matches, data tables, or uncompiled code.
"""

import argparse
import hashlib
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SCOPE = ROOT / "config" / "overlay_code_scope.json"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def offset(value):
    return int(value, 0)


def alignment_fill(overlay, raw=None):
    """Only reviewed, unowned retail gaps, never NOPs within a linked object."""
    # File offsets and the preceding JR RA delay slots (see OVERLAY_CODE_SCOPE.md).
    reviewed = {
        "MENU": [(0x8ADC, 0x8AE0, 0)],
        "MOVIE": [(0x13EC, 0x13F0, 0x27BD0018), (0x4304, 0x4310, 0x27BD0048),
                  (0x4554, 0x4560, 0)],
        "TITLE": [(0xAC04, 0xAC08, 0)],
    }.get(overlay["name"], [])
    spans = [(offset(a), offset(b)) for a, b in overlay.get("alignment_fill", [])]
    if spans != [(a, b) for a, b, _ in reviewed]:
        raise ValueError(f"Unreviewed alignment inventory for {overlay['name']}")
    for start, end, delay in reviewed:
        if not offset(overlay["code_start"]) < start < end <= offset(overlay["code_end"]):
            raise ValueError("Alignment lies outside overlay code")
        if raw is not None:
            expected = bytes.fromhex("0800e003") + delay.to_bytes(4, "little") + bytes(end - start)
            if raw[start - 8:end] != expected:
                raise ValueError(f"Invalid {overlay['name']} return or alignment at {start:#x}")
    return spans


def sdk_entries(overlay):
    if overlay["name"] != "MOVIE":
        return []
    import movie_sdk
    return (movie_sdk.entries(overlay) + movie_sdk.c_entries(overlay)
            + movie_sdk.asm_entries(overlay))


def report(scope):
    rows = []
    for overlay in scope["overlays"]:
        start, end = offset(overlay["code_start"]), offset(overlay["code_end"])
        if start < 0 or start >= end or start % 4 or end % 4:
            raise ValueError(f"Invalid code interval for {overlay['name']}")
        rows.append({
            "name": overlay["name"],
            "file": overlay["file"],
            "code_start": overlay["code_start"],
            "code_end": overlay["code_end"],
            "code_bytes": end - start - sum(b - a for a, b in alignment_fill(overlay)),
            "credited_c_bytes": 0,
            "sdk_object_bytes": 0,
            "sdk_asm_bytes": 0,
        })
    by_file = {row["file"]: row for row in rows}
    if len(by_file) != len(rows):
        raise ValueError("Duplicate overlay file")
    spans = {overlay["file"]: alignment_fill(overlay) for overlay in scope["overlays"]}
    functions = list(scope["credited_exact_c"])
    for overlay in scope["overlays"]:
        functions.extend(sdk_entries(overlay))
    for function in functions:
        name = function["file"]
        if name not in by_file:
            raise ValueError(f"Credit references unknown overlay: {name}")
        begin = offset(function["offset"])
        end = begin + function["size"]
        row = by_file[name]
        if begin < offset(row["code_start"]) or end > offset(row["code_end"]):
            raise ValueError(f"Credit falls outside code: {function['name']}")
        for other_begin, other_end in spans[name]:
            if begin < other_end and other_begin < end:
                raise ValueError(f"Overlapping overlay credit: {function['name']}")
        spans[name].append((begin, end))
        field = {"config/movie_sdk.json": "sdk_object_bytes",
                 "config/movie_sdk_asm.json": "sdk_asm_bytes"}.get(function["manifest"], "credited_c_bytes")
        row[field] += function["size"]
    for row in rows:
        row["target_only_bytes"] = (row["code_bytes"] - row["credited_c_bytes"]
                                    - row["sdk_object_bytes"] - row["sdk_asm_bytes"])
    return {
        "coordinate_system": "retail overlay file offset, end exclusive",
        "overlays": rows,
        "code_bytes": sum(row["code_bytes"] for row in rows),
        "credited_c_bytes": sum(row["credited_c_bytes"] for row in rows),
        "sdk_object_bytes": sum(row["sdk_object_bytes"] for row in rows),
        "sdk_asm_bytes": sum(row["sdk_asm_bytes"] for row in rows),
        "target_only_bytes": sum(row["target_only_bytes"] for row in rows),
    }


def verify(scope, disc_dirs, root):
    for overlay in scope["overlays"]:
        start, end = offset(overlay["code_start"]), offset(overlay["code_end"])
        for disc_dir in disc_dirs:
            path = disc_dir / overlay["file"]
            data = path.read_bytes()
            if digest(data) != overlay["sha256"]:
                raise ValueError(f"Whole-file SHA-256 differs: {path}")
            if len(data) < end or digest(data[start:end]) != overlay["code_sha256"]:
                raise ValueError(f"Code-region SHA-256 differs: {path}")
            alignment_fill(overlay, data)
            for entry in sdk_entries(overlay):
                begin = offset(entry["offset"])
                if digest(data[begin:begin + entry["size"]]) != entry["sha256"]:
                    raise ValueError(f"SDK target bytes differ: {entry['name']}")
    manifests = {}
    for function in scope["credited_exact_c"]:
        manifest_path = root / function["manifest"]
        if manifest_path not in manifests:
            manifests[manifest_path] = json.loads(manifest_path.read_text(encoding="utf-8"))
        entries = [item for item in manifests[manifest_path]["functions"]
                   if item.get("name") == function["name"]
                   and item.get("target_file") == function["file"]]
        if len(entries) != 1:
            raise ValueError(f"Missing or ambiguous exact C manifest entry: {function['name']}")
        entry = entries[0]
        for field, expected in (
            ("target_file_offset", offset(function["offset"])),
            ("size", function["size"]),
            ("target_sha256", function["sha256"]),
            ("source_path", function["source_path"]),
        ):
            actual = offset(entry[field]) if field == "target_file_offset" else entry[field]
            if actual != expected:
                raise ValueError(f"Manifest {field} differs for {function['name']}")
        if not (root / function["source_path"]).is_file():
            raise ValueError(f"Missing C source for {function['name']}")
        for disc_dir in disc_dirs:
            data = (disc_dir / function["file"]).read_bytes()
            begin = offset(function["offset"])
            if digest(data[begin:begin + function["size"]]) != function["sha256"]:
                raise ValueError(f"Exact C target bytes differ: {function['name']}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scope", type=Path, default=DEFAULT_SCOPE)
    parser.add_argument("--verify", action="store_true", help="verify both extracted retail discs and existing exact-C linkage")
    parser.add_argument("--disc1", type=Path, default=ROOT / "analysis" / "disc1" / "extracted")
    parser.add_argument("--disc2", type=Path, default=ROOT / "analysis" / "disc3" / "extracted")
    args = parser.parse_args()
    scope = json.loads(args.scope.read_text(encoding="utf-8"))
    result = report(scope)
    if args.verify:
        verify(scope, (args.disc1, args.disc2), ROOT)
        result["verified"] = True
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
