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
            "code_bytes": end - start,
            "credited_c_bytes": 0,
        })
    by_file = {row["file"]: row for row in rows}
    if len(by_file) != len(rows):
        raise ValueError("Duplicate overlay file")
    spans = {name: [] for name in by_file}
    for function in scope["credited_exact_c"]:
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
                raise ValueError(f"Overlapping C credit: {function['name']}")
        spans[name].append((begin, end))
        row["credited_c_bytes"] += function["size"]
    return {
        "coordinate_system": "retail overlay file offset, end exclusive",
        "overlays": rows,
        "code_bytes": sum(row["code_bytes"] for row in rows),
        "credited_c_bytes": sum(row["credited_c_bytes"] for row in rows),
        "target_only_bytes": sum(row["code_bytes"] - row["credited_c_bytes"] for row in rows),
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
