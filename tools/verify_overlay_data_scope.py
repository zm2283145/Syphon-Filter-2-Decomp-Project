#!/usr/bin/env python3
"""Verify the evidence for the currently scoped SF2 retail overlay data.

This checks extracted inputs and candidate section boundaries without treating
prototype identity, zero-filled BSS, or unknown regions as matched decomp data.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
from pathlib import Path


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_verified(root: Path, relative: str, expected_hash: str, expected_size: int | None = None) -> bytes:
    path = root / relative
    data = path.read_bytes()
    if expected_size is not None and len(data) != expected_size:
        raise ValueError(f"{relative}: size {len(data)}, expected {expected_size}")
    actual_hash = sha256(data)
    if actual_hash != expected_hash:
        raise ValueError(f"{relative}: SHA256 {actual_hash}, expected {expected_hash}")
    return data


def verify(root: Path, scope: dict) -> dict:
    retail: dict[str, bytes] = {}
    for disc in scope["retail_discs"]:
        for filename, metadata in scope["retail_files"].items():
            relative = f"{disc}/{filename}"
            data = load_verified(root, relative, metadata["sha256"], metadata["size"])
            prior = retail.setdefault(filename, data)
            if data != prior:
                raise ValueError(f"{relative}: differs from the other retail disc")

    references: dict[str, bytes] = {}
    for key, metadata in scope["prototype_references"].items():
        references[key] = load_verified(root, metadata["path"], metadata["sha256"], metadata.get("size"))

    for key in ("dec_21_1999_disc1_map", "jan_2000_map"):
        map_text = references[key].decode("ascii")
        for section, expected_length in (("data", 0x1040), ("bss", 0x430)):
            pattern = rf"^\s*[0-9A-F]{{8}}\s+[0-9A-F]{{8}}\s+([0-9A-F]{{8}})\s+.*\bmovie\.{section}\s*$"
            matches = re.findall(pattern, map_text, flags=re.MULTILINE)
            if matches != [f"{expected_length:08X}"]:
                raise ValueError(f"{key}: unexpected movie.{section} MAP length {matches}")

    confirmed_bytes = 0
    for section in scope["confirmed_data"]:
        data = retail[section["file"]]
        start, end = section["start"], section["end"]
        if not (0 <= start < end <= len(data)):
            raise ValueError(f"{section['file']}: invalid data range [{start}, {end})")
        region = data[start:end]
        if sha256(region) != section["sha256"]:
            raise ValueError(f"{section['file']}: data region SHA256 mismatch")
        prototype = references[section["prototype_file"]]
        p_start, p_end = section["prototype_start"], section["prototype_end"]
        if region != prototype[p_start:p_end]:
            raise ValueError(f"{section['file']}: prototype data comparison failed")
        confirmed_bytes += len(region)

    for section in scope["confirmed_bss"]:
        data = retail[section["file"]]
        start, end = section["start"], section["end"]
        if end != len(data) or not (0 <= start < end):
            raise ValueError(f"{section['file']}: invalid BSS suffix")
        if any(data[start:end]):
            raise ValueError(f"{section['file']}: BSS suffix contains nonzero bytes")
        for data_section in scope["confirmed_data"]:
            if data_section["file"] == section["file"] and data_section["start"] < end and start < data_section["end"]:
                raise ValueError(f"{section['file']}: data scope overlaps BSS")

    if scope["matched_data_bytes"] != 0:
        raise ValueError("No reconstructed overlay data has been byte verified yet")

    return {
        "version": scope["retail_version"],
        "confirmed_data_scope_bytes": confirmed_bytes,
        "matched_data_bytes": scope["matched_data_bytes"],
        "unresolved_file_count": len({item["file"] for item in scope["unresolved"]}),
        "disc_count": len(scope["retail_discs"]),
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--scope", type=Path, default=Path(__file__).resolve().parents[1] / "config/overlay_data_scope.json")
    args = parser.parse_args()
    scope = json.loads(args.scope.read_text(encoding="utf-8"))
    print(json.dumps(verify(args.root, scope), indent=2))


if __name__ == "__main__":
    main()
