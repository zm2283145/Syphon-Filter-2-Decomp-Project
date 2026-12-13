#!/usr/bin/env python3
"""List built routines whose linked .text runs past their row size (alignment fill audit).

Run after tools/match_shared.py (or tools/build_progress.py) has built a manifest:

    python tools/text_pad_audit.py [--manifest config/sf2_functions.json ...]

For every row with a built local/build/<manifest>/<unit>/function.elf it prints the
row, its own size, the linked .text size and the fill size, and whether the row
carries an explicit "unowned_alignment_pad" flag. The fill is credited to nobody
(docs/BYTEMATCH.md). Exits 1 if any overrun is not pure zero fill.
"""
import argparse
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bootstrap_matching import ROOT, unit_dir  # noqa: E402
import bnr_storage  # noqa: E402
from elf32 import function_bytes, read_elf  # noqa: E402
from match_shared import text_overrun  # noqa: E402

MANIFESTS = ("config/sf2_functions.json", "config/shared_functions.json",
             "config/overlay_functions.json", "config/mission_overlay_functions.json",
             "config/movie_sdk_c.json", "config/movie_sdk_asm.json")


def audit(manifest):
    rows, bad, missing = [], [], 0
    config = json.loads((ROOT / manifest).read_text(encoding="utf-8"))
    for function in config["functions"]:
        elf = ROOT / "local/build" / Path(manifest).stem / unit_dir(function["name"]) / "function.elf"
        if not elf.is_file():
            missing += 1
            continue
        linked = read_elf(elf)
        text = [section["data"] for section in linked["sections"]
                if section["name"] == ".text" and section["type"] == 1]
        text = text[0] if text else b""
        try:
            if function["name"] == bnr_storage.OWNER:
                bnr_storage.verify_object(linked, function_bytes(elf, function["name"]))
            pad = text_overrun(text, function["size"])
        except ValueError:
            bad.append(function["name"])
            continue
        if pad:
            rows.append((function["name"], function.get("address", function.get("target_file_offset")),
                         function["size"], len(text), pad, "unowned_alignment_pad" in function))
    return rows, bad, missing


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--manifest", action="append")
    parser.add_argument("--quiet", action="store_true", help="print only the summary")
    args = parser.parse_args()
    failed = False
    for manifest in args.manifest or MANIFESTS:
        if not (ROOT / manifest).is_file():
            continue
        rows, bad, missing = audit(manifest)
        if not args.quiet:
            for name, where, size, linked, pad, flagged in rows:
                print(f"{manifest}\t{name}\t{where}\t{size}\t{linked}\t+{pad}"
                      + ("\tflagged" if flagged else ""))
        print(f"{manifest}: {len(rows)} rows with alignment fill past their size"
              f" ({sum(r[5] for r in rows)} flagged), {len(bad)} with other content, {missing} not built")
        for name in bad:
            print(f"  INVALID TEXT OR STORAGE: {name}")
        failed |= bool(bad)
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
