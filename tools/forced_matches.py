#!/usr/bin/env python3
"""Sum and validate rows flagged "forced_match" (owner decision 2026-12-13).

A forced row matches only with a last-resort construct (register hint, empty asm
barrier, shaping/dummy local, volatile, duplicate extern/alias, hand-computed
offset arithmetic, dummy call argument). Such rows carry
    "forced_match": ["<construct>", ...]
and their source carries a /* FORCED: ... */ comment. Their bytes stay in the
normal progress categories; this audit reports them separately from clean C.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MANIFESTS = ["config/sf2_functions.json", "config/shared_functions.json",
             "config/overlay_functions.json", "config/mission_overlay_functions.json"]


def rows(manifest):
    data = json.loads((ROOT / manifest).read_text(encoding="utf-8"))
    return data["functions"] if isinstance(data, dict) else data


def audit():
    report, errors = {}, []
    for manifest in MANIFESTS:
        if not (ROOT / manifest).exists():
            continue
        count = size = 0
        for row in rows(manifest):
            if "forced_match" not in row:
                continue
            flag = row["forced_match"]
            name = row.get("name")
            if not isinstance(flag, list) or not flag or not all(isinstance(x, str) and x for x in flag):
                errors.append(f"{manifest}: {name}: forced_match must be a non-empty list of strings")
                continue
            if row.get("hand_written_assembly"):
                errors.append(f"{manifest}: {name}: forced_match applies to C rows only")
            source = ROOT / row.get("source_path", "")
            if not source.is_file() or "FORCED:" not in source.read_text(encoding="utf-8", errors="replace"):
                errors.append(f"{manifest}: {name}: source lacks a /* FORCED: ... */ comment")
            count += 1
            size += int(row["size"])
        report[manifest] = (count, size)
    return report, errors


def main():
    report, errors = audit()
    for manifest, (count, size) in report.items():
        print(f"{manifest}: {count} forced rows, {size} bytes")
    total = sum(c for c, _ in report.values()), sum(s for _, s in report.values())
    print(f"total: {total[0]} forced rows, {total[1]} bytes")
    for error in errors:
        print("ERROR", error)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
