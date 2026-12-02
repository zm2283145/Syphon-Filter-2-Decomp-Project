"""Check SF1's current exact-build ledger for uniquely shared SF2 retail code.

All game inputs remain local. The output contains names, sizes, addresses and
hashes only. A byte hit is a candidate until source and boundaries are checked.
Run after each SF2 matching round to catch new SF1 discoveries.
"""

import argparse
import hashlib
import importlib.util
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
    parser.add_argument("--sf1-root", required=True, type=Path)
    parser.add_argument("--sf2-exe", type=Path,
                        default=ROOT / "analysis/disc1/extracted/SCUS_944.51")
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    sf1 = args.sf1_root.resolve()
    ledger_path = sf1 / "config/progress/SCUS_942.40_MAIN/build.json"
    ledger_raw = ledger_path.read_bytes()
    ledger = json.loads(ledger_raw)
    sf1_exe = (sf1 / "analysis/retail-1.0/extracted/SCUS_942.40").read_bytes()
    sf1_config = json.loads((sf1 / "config/ps1_matching.json").read_text())
    if sha(sf1_exe) != sf1_config["original_executable_sha256"]:
        raise ValueError("SF1 retail executable does not match its build target")
    sf2_exe = args.sf2_exe.read_bytes()
    sf2_config = json.loads((ROOT / "config/shared_functions.json").read_text())
    if sha(sf2_exe) != sf2_config["target_executable_sha256"]:
        raise ValueError("SF2 retail executable does not match its build target")
    sf1_load = int.from_bytes(sf1_exe[0x18:0x1c], "little")
    sf2_load = int.from_bytes(sf2_exe[0x18:0x1c], "little")
    sf2_payload = sf2_exe[2048:2048 + int.from_bytes(sf2_exe[0x1c:0x20], "little")]
    known = {
        (int(row["address"], 16), row["size"], row["target_sha256"]): row["name"]
        for manifest in ("config/shared_functions.json", "config/sf2_functions.json")
        for row in json.loads((ROOT / manifest).read_text())["functions"]
    }

    spec = importlib.util.spec_from_file_location("sf1_bytematch", sf1 / "tools/bytematch.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    ledger_current = ledger.get("source_digest") == module.source_digest(sf1)
    head = subprocess.check_output(["git", "-C", str(sf1), "rev-parse", "HEAD"], text=True).strip()
    matches = []
    exact_count = 0
    for row in ledger["functions"]:
        if not row.get("exact"):
            continue
        exact_count += 1
        address, size = int(row["address"], 16), row["target_size"]
        offset = 2048 + address - sf1_load
        code = sf1_exe[offset:offset + size]
        if len(code) != size or sha(code) != row["compiled_sha256"]:
            raise ValueError(f"SF1 ledger fingerprint differs from retail: {row['name']}")
        hits = aligned_hits(sf2_payload, code, sf2_load)
        if len(hits) != 1:
            continue
        overlay_hits = []
        for overlay in sorted((args.sf2_exe.parent / "BIN").glob("*.OVL")):
            blob = overlay.read_bytes()
            for position in aligned_hits(blob, code, 0):
                overlay_hits.append({"path": "BIN/" + overlay.name,
                                     "file_offset": f"0x{position:X}"})
        existing_name = known.get((hits[0], size, sha(code)))
        matches.append({
            "name": row["name"], "bytes": size,
            "sf1_address": row["address"],
            "sf2_payload_address": f"0x{hits[0]:08X}",
            "sha256": sha(code), "sf1_source_path": row["source_path"],
            "already_imported": existing_name is not None,
            "sf2_existing_name": existing_name,
            "overlay_hits": overlay_hits,
        })
    matches.sort(key=lambda row: (row["already_imported"], -row["bytes"], row["name"]))
    result = {"sf1_head": head, "sf1_ledger_sha256": sha(ledger_raw),
              "sf1_ledger_matches_current_source": ledger_current,
              "sf1_exact_functions_scanned": exact_count,
              "unique_sf2_payload_matches": len(matches),
              "new_matches": sum(not row["already_imported"] for row in matches),
              "matches": matches}
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(f"SF1 {head[:7]}: {exact_count} exact functions, "
          f"{len(matches)} unique SF2 matches, {result['new_matches']} new; "
          f"ledger source {'current' if ledger_current else 'changed since build'}.")
    for row in matches:
        if not row["already_imported"]:
            print(f"NEW {row['name']}: {row['bytes']} bytes at {row['sf2_payload_address']}")


if __name__ == "__main__":
    main()
