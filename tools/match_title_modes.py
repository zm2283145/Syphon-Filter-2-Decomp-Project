"""Rebuild the SF2 TITLE mModes table from typed C with the pinned PS1 tools.

The normal mode compares all 480 compiled bytes against both local retail
discs. --verify checks the same compiled bytes against the tracked retail
SHA-256 when original disc files are unavailable (for CI).
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

from bootstrap_matching import ROOT, bootstrap, linux_run
from elf32 import read_elf


MANIFEST = ROOT / "config/title_modes_data.json"
BUILD = ROOT / "local/build/title_modes_data"


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def relative(path: Path) -> str:
    return path.relative_to(ROOT).as_posix()


def load_manifest() -> dict:
    config = json.loads(MANIFEST.read_text(encoding="utf-8"))
    if (config["schema_version"] != 1 or config["version"] != "SCUS_944.51_MAIN"
            or config["category"] != "overlay_data" or config["name"] != "mModes"
            or config["file"] != "BIN/TITLE.OVL" or config["file_offset"] != "0xB2A4"
            or config["size"] != 480 or config["source_path"] != "src/overlays/title/data/title_modes.c"
            or config["link_address"] != "0x80156BF4"):
        raise ValueError("Unexpected TITLE mModes manifest identity or range")
    if len(config["linker_symbols"]) != 49 or "mModes" in config["linker_symbols"]:
        raise ValueError("Unexpected TITLE mModes external symbol inventory")
    for symbol, address in config["linker_symbols"].items():
        if (re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", symbol) is None
                or re.fullmatch(r"0x[0-9A-F]{8}", address) is None
                or not 0x80010000 <= int(address, 16) < 0x80200000):
            raise ValueError(f"Invalid TITLE mModes linker binding: {symbol}")
    return config


def retail_targets(config: dict) -> list[bytes]:
    if len(config["retail_executables"]) != 2:
        raise ValueError("Expected both NTSC-U retail discs")
    targets = []
    for executable_name in config["retail_executables"]:
        executable = ROOT / executable_name
        if sha256(executable.read_bytes()) != config["retail_executable_sha256"]:
            raise ValueError(f"Retail executable fingerprint changed: {executable}")
        overlay = executable.parent / config["file"]
        data = overlay.read_bytes()
        if sha256(data) != config["target_file_sha256"]:
            raise ValueError(f"Retail TITLE overlay fingerprint changed: {overlay}")
        offset = int(config["file_offset"], 16)
        region = data[offset:offset + config["size"]]
        if len(region) != config["size"] or sha256(region) != config["target_sha256"]:
            raise ValueError(f"Retail TITLE mModes region changed: {overlay}")
        targets.append(region)
    if targets[0] != targets[1]:
        raise ValueError("Disc 1 and Disc 2 mModes tables differ")
    return targets


def linker_script(config: dict) -> str:
    assignments = "".join(f"{name} = {value};\n" for name, value in config["linker_symbols"].items())
    address = config["link_address"]
    return (assignments
            + f"SECTIONS {{ .data {address} : SUBALIGN(4) {{ *(.data) *(.data.*) }} "
            + ".rdata : { *(.rdata) *(.rdata.*) } "
            + "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) "
            + "*(.comment) *(.gnu.attributes) } }\n")


def compile_source(config: dict) -> bytes:
    BUILD.mkdir(parents=True, exist_ok=True)
    preprocessed, assembly, obj, linked, script = (
        BUILD / name for name in ("mModes.i", "mModes.s", "mModes.o", "mModes.elf", "mModes.ld")
    )
    source = ROOT / config["source_path"]
    subprocess.run(
        ["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
         "-Iinclude", relative(source), "-o", relative(preprocessed)],
        cwd=ROOT, check=True,
    )
    subprocess.run(
        ["local/toolchain/gcc-2.7.2-cdk/cc1", "-quiet", "-O2", "-G8", "-mips1",
         "-mcpu=3000", "-msoft-float", relative(preprocessed), "-o", relative(assembly)],
        cwd=ROOT, check=True,
    )
    script.write_text(linker_script(config), encoding="ascii")
    with assembly.open("rb") as asm:
        subprocess.run(
            ["python3", "tools/maspsx_adapter.py", "--aspsx-version=2.77",
             "--run-assembler", "-o", relative(obj)],
            stdin=asm, cwd=ROOT, check=True,
        )
    subprocess.run(
        ["mipsel-linux-gnu-ld", "-T", relative(script), "-o", relative(linked), relative(obj)],
        cwd=ROOT, check=True,
    )
    elf = read_elf(linked)
    symbols = [row for row in elf["symbols"] if row["name"] == config["name"]]
    if len(symbols) != 1:
        raise ValueError("Expected one linked mModes symbol")
    symbol = symbols[0]
    section = elf["sections"][symbol["section"]]
    if (section["name"] != ".data" or section["address"] != int(config["link_address"], 16)
            or symbol["value"] != section["address"] or section["size"] != config["size"]):
        raise ValueError("Linked mModes data section moved or changed size")
    compiled = section["data"]
    if sha256(compiled) != config["target_sha256"]:
        raise ValueError("Authored mModes C does not match the retail SHA-256")
    (BUILD / "mModes.bin").write_bytes(compiled)
    return compiled


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true",
                        help="Compare built C with the tracked retail hash, without disc inputs")
    args = parser.parse_args()
    if os.name == "nt":
        linux_run(["python3", "tools/match_title_modes.py", *sys.argv[1:]])
        return
    config = load_manifest()
    targets = [] if args.verify else retail_targets(config)
    bootstrap()
    compiled = compile_source(config)
    if any(compiled != target for target in targets):
        raise ValueError("Authored mModes C differs from a retail disc")
    print(json.dumps({
        "name": config["name"],
        "category": config["category"],
        "source_path": config["source_path"],
        "matched_data_bytes": len(compiled),
        "sha256": sha256(compiled),
        "retail_disc_count": 0 if args.verify else len(targets),
        "verification_mode": "tracked_fingerprint" if args.verify else "retail_bytes",
    }, indent=2))


if __name__ == "__main__":
    main()
