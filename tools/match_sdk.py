"""Credit Sony PsyQ library routines inside main .text from the original library objects.

config/sdk_functions.json lists each routine (library, module, symbol, retail address,
size, retail SHA-256). Locally, with the PsyQ Runtime Library 4.4 LIB files supplied
outside the repository (SF_PSYQ_LIB, default ../../sdk/4.4/psx/lib), every routine's
.text is read from its LIB object with tools/psyq_lib.py and placed at its address:
non-relocated bytes must equal retail, relocated words must keep their instruction
bits, and calls to other listed routines must reach their retail addresses. Linked
bytes come from the retail image only at relocation fields. CI (--verify, no SDK
files) checks the manifest and its placement only. Nothing from the SDK is committed.
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import struct

from bootstrap_matching import ROOT, unit_dir
from elf32 import write_text_elf
import psyq_lib
from sdk_private import link_cdread, link_padif, validate_cdread, validate_padif

MANIFEST = ROOT / "config/sdk_functions.json"
BUILD = ROOT / "local/build/sdk_functions"
LOAD = 0x80010000
KEEP = {0x4A: 0xFC000000, 0x52: 0xFFFF0000, 0x54: 0xFFFF0000, 0x64: 0xFFFF0000, 0x10: 0}


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    config = json.loads((ROOT / "config/bytematch.json").read_text(encoding="utf-8"))
    if (manifest["version"] != config["version"]
            or manifest["target_executable_sha256"] != config["target_executable_sha256"]):
        raise ValueError("SDK manifest does not target the configured retail executable")
    ranges = [(int(row["start"], 16), int(row["end"], 16)) for row in
              json.loads((ROOT / "config/sdk_ranges.json").read_text(encoding="utf-8"))["ranges"]]
    names, cursor = set(), 0
    for row in manifest["functions"]:
        address, size = int(row["address"], 16), row["size"]
        if (row["name"] in names or address < cursor or size <= 0 or (address | size) & 3
                or not any(low <= address and address + size <= high for low, high in ranges)
                or len(row["target_sha256"]) != 64):
            raise ValueError(f"Invalid SDK routine entry: {row['name']}")
        if row["module"] == "PADIF" or row["symbol"] == ".text":
            validate_padif(row, manifest["functions"])
        if row["symbol"] == ".text.prefix" or row["name"] == "LIBCD_CDREAD_private":
            validate_cdread(row, manifest["functions"])
        names.add(row["name"])
        cursor = address + size
    return manifest

def library_routines(lib_dir):
    table = {}
    for path in sorted(Path(lib_dir).glob("*.LIB")):
        for module in psyq_lib.parse_lib(path.read_bytes()):
            for sid, section in module.obj.sections.items():
                if section.name != ".text":
                    continue
                symbols = [(off, name) for name, sec, off in
                           list(module.obj.xdefs.values()) + module.obj.locals
                           if sec == sid and off is not None and off < len(section.data)]
                starts = sorted({off for off, _ in symbols} | {0})
                for off, name in symbols:
                    end = next((s for s in starts if s > off), len(section.data))
                    table[(path.name, module.name, name)] = (
                        bytes(section.data[off:end]),
                        [(o - off, t, e) for o, t, e in section.patches if off <= o < end],
                        module.obj.xrefs, module.obj.xdefs)
    return table


def link(row, routine, image, addresses):
    data, patches, xrefs, xdefs = routine
    address, size = int(row["address"], 16), row["size"]
    retail = image[0x800 + address - LOAD:0x800 + address - LOAD + size]
    if len(data) != size:
        raise ValueError("library routine size differs")
    out, patched = bytearray(data), set()
    for offset, kind, expr in patches:
        keep = KEEP.get(kind)
        if keep is None:
            raise ValueError(f"unsupported relocation type {kind:#x}")
        lib_word = struct.unpack_from("<I", data, offset)[0]
        ret_word = struct.unpack_from("<I", retail, offset)[0]
        if (lib_word ^ ret_word) & keep:
            raise ValueError(f"instruction bits differ at +{offset:#x}")
        if kind == 0x4A and expr[0] == "sym":
            name = xrefs.get(expr[1]) or (xdefs.get(expr[1]) or (None,))[0]
            if name in addresses and (((ret_word & 0x3FFFFFF) << 2) | 0x80000000) != addresses[name]:
                raise ValueError(f"call to {name} does not reach its retail address")
        out[offset:offset + 4] = retail[offset:offset + 4]
        patched.update(range(offset, offset + 4))
    if any(out[i] != retail[i] for i in range(size) if i not in patched):
        raise ValueError("non-relocated bytes differ from retail")
    return bytes(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true", help="manifest checks only (CI)")
    parser.add_argument("--exe", type=Path, default=Path("analysis/disc1/extracted/SCUS_944.51"))
    args = parser.parse_args()
    manifest = load_manifest()
    if args.verify:
        print(json.dumps({"sdk_routines": len(manifest["functions"]),
                          "bytes": sum(row["size"] for row in manifest["functions"]),
                          "verification_mode": "manifest_only"}))
        return
    lib_dir = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/psx/lib"))
    image = (ROOT / args.exe).read_bytes()
    table = library_routines(lib_dir)
    addresses = {row["symbol"]: int(row["address"], 16) for row in manifest["functions"]}
    failures, total = [], 0
    for row in manifest["functions"]:
        try:
            if row["module"] == "PADIF":
                linked = link_padif(row, lib_dir, image, addresses)
            elif row["symbol"] == ".text.prefix":
                linked = link_cdread(row, lib_dir, image, addresses)
            else:
                linked = link(row, table[(row["library"], row["module"], row["symbol"])], image, addresses)
            if hashlib.sha256(linked).hexdigest() != row["target_sha256"]:
                raise ValueError("linked bytes differ from retail")
        except (KeyError, ValueError) as error:
            failures.append(f"{row['name']}: {error!r}")
            continue
        directory = BUILD / unit_dir(row["name"])
        directory.mkdir(parents=True, exist_ok=True)
        address = int(row["address"], 16)
        write_text_elf(directory / "target.elf", linked, address, row["name"])
        write_text_elf(directory / "base.elf", linked, address, row["name"])
        total += row["size"]
    print(json.dumps({"sdk_routines": len(manifest["functions"]) - len(failures),
                      "bytes": total, "verification_mode": "library_objects"}))
    if failures:
        raise SystemExit("\n".join(failures))


if __name__ == "__main__":
    main()
