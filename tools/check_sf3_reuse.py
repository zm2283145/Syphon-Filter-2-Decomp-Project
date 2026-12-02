"""Find unique SF3 named-code candidates in the SF2 retail main executable.

This reads the sibling project's local executable and manifest but changes only
the optional SF2 analysis output. A hit is not matching C until rebuilt here.
"""

import argparse
import hashlib
import json
from pathlib import Path
import subprocess


ROOT = Path(__file__).resolve().parents[1]


def sha(data):
    return hashlib.sha256(data).hexdigest()


def aligned_hits(haystack, needle, base):
    hits = []
    position = haystack.find(needle)
    while position >= 0:
        if position % 4 == 0:
            hits.append(base + position)
        position = haystack.find(needle, position + 1)
    return hits


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sf3-root", required=True, type=Path)
    parser.add_argument("--sf3-exe", type=Path,
                        help="Explicit retail input when using a source-only SF3 worktree")
    parser.add_argument("--sf2-exe", type=Path,
                        default=ROOT / "analysis/disc1/extracted/SCUS_944.51")
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    sf3_root = args.sf3_root.resolve()
    sf3_manifest_raw = (sf3_root / "config/shared_functions.json").read_bytes()
    sf3_manifest = json.loads(sf3_manifest_raw)
    sf3_exe_path = args.sf3_exe or sf3_root / "analysis/retail/extracted/SCUS_946.40"
    sf3_exe = sf3_exe_path.read_bytes()
    if not sf3_exe.startswith(b"PS-X EXE") or sha(sf3_exe) != sf3_manifest["target_executable_sha256"]:
        raise ValueError("SF3 executable does not match its manifest")
    sf2_exe = args.sf2_exe.read_bytes()
    sf2_scope = json.loads((ROOT / "config/bytematch.json").read_text())
    if not sf2_exe.startswith(b"PS-X EXE") or sha(sf2_exe) != sf2_scope["target_executable_sha256"]:
        raise ValueError("SF2 executable does not match its retail target")
    sf2_load = int.from_bytes(sf2_exe[0x18:0x1c], "little")
    sf3_load = int.from_bytes(sf3_exe[0x18:0x1c], "little")
    code_start = int(sf2_scope["code_start"], 16)
    code_end = int(sf2_scope["code_end_exclusive"], 16)
    code_offset = 2048 + code_start - sf2_load
    sf2_code = sf2_exe[code_offset:code_offset + code_end - code_start]
    if len(sf2_code) != code_end - code_start or sha(sf2_code) != sf2_scope["code_sha256"]:
        raise ValueError("SF2 main-code range differs from its tracked scope")
    known = {}
    for manifest_path in ("config/shared_functions.json", "config/sf2_functions.json"):
        for row in json.loads((ROOT / manifest_path).read_text())["functions"]:
            if row.get("scope", "main_core") == "main_core":
                known[(int(row["address"], 16), row["size"],
                       row["target_sha256"])] = row["name"]
    matches = []
    for item in sf3_manifest["functions"]:
        address, size = int(item["address"], 16), item["size"]
        offset = 2048 + address - sf3_load
        code = sf3_exe[offset:offset + size]
        if len(code) != size or sha(code) != item["target_sha256"]:
            raise ValueError(f"SF3 target fingerprint differs: {item['name']}")
        hits = aligned_hits(sf2_code, code, code_start)
        if len(hits) != 1:
            continue
        existing_name = known.get((hits[0], size, item["target_sha256"]))
        matches.append({
            "name": item["name"], "bytes": size,
            "sf3_address": item["address"],
            "sf2_address": f"0x{hits[0]:08X}",
            "sha256": item["target_sha256"],
            "sf3_source_path": item["source_path"],
            "already_imported": existing_name is not None,
            "sf2_existing_name": existing_name,
        })
    matches.sort(key=lambda row: (row["already_imported"], -row["bytes"], row["name"]))
    head = subprocess.check_output(["git", "-C", str(sf3_root), "rev-parse", "HEAD"],
                                   text=True).strip()
    result = {"sf3_head": head, "sf3_manifest_sha256": sha(sf3_manifest_raw),
              "sf3_manifest_functions_scanned": len(sf3_manifest["functions"]),
              "unique_sf2_code_matches": len(matches),
              "new_matches": sum(not row["already_imported"] for row in matches),
              "matches": matches}
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(f"SF3 {head[:7]}: {result['sf3_manifest_functions_scanned']} named candidates, "
          f"{len(matches)} unique SF2 main-code hits, {result['new_matches']} new.")
    for row in matches:
        if not row["already_imported"]:
            print(f"NEW {row['name']}: {row['bytes']} bytes at {row['sf2_address']}")


if __name__ == "__main__":
    main()
