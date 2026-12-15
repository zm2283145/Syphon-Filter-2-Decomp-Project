"""Check consolidated US gameplay modules using the original per-function compiler settings."""

import argparse
import json
import os
from pathlib import Path

from bootstrap_matching import ROOT, bootstrap, linux_run
from match_shared import worker


MANIFESTS = ("shared_functions", "sf2_functions", "overlay_functions", "mission_overlay_functions")


def select_modules(sources):
    """Resolve all owners, including routines with multiple verified placements."""
    requested = {Path(source).as_posix() for source in sources}
    selected = {}
    found = set()
    for stem in MANIFESTS:
        path = ROOT / "config" / (stem + ".json")
        manifest = json.loads(path.read_text(encoding="utf-8"))
        rows = [row for row in manifest["functions"]
                if row["source_path"] in requested and row["source_path"].endswith(".c")]
        if rows:
            found.update(row["source_path"] for row in rows)
            selected[stem] = dict(manifest, functions=rows)
    if requested - found:
        raise ValueError("No US C functions for " + ", ".join(sorted(requested - found)))
    return selected


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sources", type=Path, nargs="+", help="Repository-relative C source paths")
    args = parser.parse_args()
    if os.name == "nt":
        linux_run(["python3", "tools/check_us_module.py", *(s.as_posix() for s in args.sources)])
        return
    selected = select_modules(args.sources)
    bootstrap()
    # Keep these narrow checks separate from the full build and its link inputs.
    folder = ROOT / "local/build/module_checks"
    folder.mkdir(parents=True, exist_ok=True)
    for stem, manifest in selected.items():
        subset = folder / f"module_{stem}.json"
        subset.write_text(json.dumps(manifest), encoding="utf-8")
        worker(None, verify_only=True, manifest=subset)


if __name__ == "__main__":
    main()
