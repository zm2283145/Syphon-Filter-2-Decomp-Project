"""Re-derive every pin from local US inputs, PAL images and real compiled objects.

Run from the repo root after compiling all PAL versions together (or at least
pal-e-1.0). Compares the result with the tracked ledger without rewriting it.
"""
from pathlib import Path
import argparse
import json
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import mission_matches as m
from mips_align import derive_symbols, masked, words
from overlay_progress import mission_scopes


def source_pins(rows, objects):
    pins = {}
    for row in rows:
        name = row["name"]
        obj = m.read_elf(objects / m.unit_dir(name) / "function.o")
        syms = obj["symbols"]
        references = {syms[info >> 8]["name"] for sec in obj["sections"] if sec["type"] == 9
                      for _, info in struct.iter_unpack("<II", sec["data"])
                      if syms[info >> 8]["section"] == 0} - {""}
        assert references <= row.get("linker_symbols", {}).keys()
        omitted = sorted(set(row.get("linker_symbols", {})) - references - {"_gp"})
        text = m.source_body(m.ROOT / row["source_path"], name).replace("\r\n", "\n")
        pins[name] = dict(row=m.digest(row), source=m.sha(text.encode()))
        if omitted:
            pins[name]["unused"] = omitted
    return pins


def group(build, rows, pins, us, pal):
    anchors = []
    modules = set()
    pairs = []
    for row in rows:
        file = row["target_file"]
        address = int(row["address"], 16)
        start = int(row["target_file_offset"], 16)
        end = start + row["size"]
        a, b = us[file][start:end], pal[file][start:end]
        assert m.sha(us[file]) == row["target_file_sha256"]
        assert m.sha(a) == row["target_sha256"]
        assert masked(words(a)) == masked(words(b))
        pairs.append((row, start, address, a, b))
        if m.family(row) == "mission":
            for x, y in zip(words(a), words(b), strict=True):
                if x >> 26 in (2, 3):
                    old, new = (0x80000000 | ((n & 0x03FFFFFF) << 2) for n in (x, y))
                    if address <= old < address + len(a):
                        anchors.append(new - (old - address) - start)
                        modules.add(file)
    assert len(set(anchors)) == 1 and len(modules) >= 2
    base = anchors[0]
    print(build["version"], hex(base), len(anchors), "internal jumps in", len(modules), "missions", flush=True)
    result = {"anchor": hex(base), "values": {}, "hashes": {}, "tables": {},
              "payloads": m.digest({f:m.sha(data) for f,data in pal.items()})}
    for row, start, address, a, b in pairs:
        name = row["name"]
        file = row["target_file"]
        bnr = m.family(row) == "bnr"
        new = (0x80180000 if bnr else base) + start
        syms = row.get("linker_symbols", {})
        fixed = {k:v for k,v in syms.items() if bnr and 0x80180000 <= int(v,16) < 0x80190000}
        mapped, errors = derive_symbols(words(a), address, 0x8011EC64, words(b), new,
                                        int(build["startup_gp"],16),
                                        {k:v for k,v in syms.items() if k not in fixed})
        assert not errors, (name, errors)
        mapped.update(fixed)
        for key, value in syms.items():
            if key not in pins[name].get("unused", []):
                assert result["values"].setdefault(value, mapped[key]) == mapped[key], (name,key)
        if "rdata_address" in row:
            assert m.sha(us[file][0x40:0x90]) == row["rdata_sha256"]
            result["tables"][name] = [f"0x{base + 0x40:08X}", m.sha(pal[file][0x40:0x90])]
        result["hashes"][name] = m.sha(b)
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--objects", type=Path, default=m.OUTPUT / "SCES_022.85_MAIN")
    parser.add_argument("--images", type=Path, default=m.ROOT / "local/build/pal-overlay-images")
    args = parser.parse_args()
    inventory = m.load(m.HERE / "overlay_inventory.json")
    rows = m.mission_functions()
    if not __debug__:
        raise SystemExit("Run without -O to retain all derivation checks")
    pins = source_pins(rows, args.objects)
    us = {s["file"]:(m.ROOT / s["input"]).read_bytes() for s in mission_scopes()}
    ledger = dict(schema_version=1, us_rows=pins, builds={}, groups={})
    for build in m.load(m.HERE / "versions.json")["builds"]:
        pal = m.retail_files(build, inventory, args.images)
        proof = group(build, rows, pins, us, pal)
        key = m.digest(proof)
        ledger["groups"][key] = proof
        ledger["builds"][build["version"]] = dict(group=key, exe=build["executable_sha256"])
        m.expand(build, inventory, ledger)
    assert m.load(m.LEDGER) == ledger
    print("Every ledger field reproduced", m.digest(ledger))


if __name__ == "__main__":
    main()
