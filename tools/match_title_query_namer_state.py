"""Rebuild TITLE query and namer data with the pinned PS1 compiler."""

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


MANIFEST = ROOT / "config/title_query_namer_state_data.json"
BUILD = ROOT / "local/build/title_query_namer_state_data"


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def relative(path: Path) -> str:
    return path.relative_to(ROOT).as_posix()


def manifest() -> dict:
    config = json.loads(MANIFEST.read_text(encoding="utf-8"))
    identity = (config["schema_version"], config["version"], config["category"],
                config["name"], config["file"], config["file_offset"],
                config["size"], config["source_path"], config["link_address"])
    expected = (1, "SCUS_944.51_MAIN", "overlay_data", "titleQueryNamerState",
                "BIN/TITLE.OVL", "0xB1C8", 220,
                "src/overlays/title/data/title_query_namer_state.c", "0x80156B18")
    if identity != expected or len(config["symbols"]) != 13:
        raise ValueError("Unexpected TITLE query and namer data manifest identity or range")
    if int(config["link_address"], 16) != 0x8014B950 + int(config["file_offset"], 16):
        raise ValueError("TITLE runtime address does not align with the file offset")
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
            raise ValueError(f"Retail TITLE query and namer data region changed: {overlay}")
        targets.append(region)
    if targets[0] != targets[1]:
        raise ValueError("Disc 1 and Disc 2 TITLE query and namer data regions differ")
    return targets


def verify_prototype_layout(config: dict) -> None:
    scope = json.loads((ROOT / "config/overlay_data_scope.json").read_text(encoding="utf-8"))
    refs = scope["prototype_references"]
    map_ref, title_ref = refs["jan_2000_map"], refs["jan_2000_title"]
    map_bytes = (ROOT / map_ref["path"]).read_bytes()
    prototype = (ROOT / title_ref["path"]).read_bytes()
    if (sha256(map_bytes) != map_ref["sha256"]
            or sha256(prototype) != title_ref["sha256"]):
        raise ValueError("January TITLE prototype evidence changed")
    names = {int(address, 16): symbol for address, symbol in re.findall(
        rb"^\s*([0-9A-F]{8}) ([A-Za-z_]\w*)\s*$", map_bytes, flags=re.MULTILINE)}
    retail_base = 0x8014B950
    for symbol, retail_address in config["symbols"].items():
        old_address = 0x8014CEC0 + int(retail_address, 16) - retail_base - 0x410
        if names.get(old_address) != symbol.encode("ascii"):
            raise ValueError(f"January query/namer MAP owner moved: {symbol}")
    if names.get(0x80157D54) != b"mModes":
        raise ValueError("January query/namer data end changed")
    old = prototype[0xADB8:0xAE94]
    retail = (ROOT / config["retail_executables"][0]).parent.joinpath(config["file"]).read_bytes()
    new = retail[0xB1C8:0xB2A4]
    if len(old) != 220 or len(new) != 220:
        raise ValueError("Query/namer data extent changed")
    expected_changes = {
        0x08: (0x80157C78, 0x80156B18),
        0x28: (0x80159920, 0x801587E8),
        0x40: (0x80159948, 0x80158810),
        0x4C: (0x80157C58, 0x80156AF8),
        0xC4: (14, 15),
    }
    for offset in range(0, 220, 4):
        prior = int.from_bytes(old[offset:offset + 4], "little")
        current = int.from_bytes(new[offset:offset + 4], "little")
        expected = expected_changes.get(offset, (prior, prior))
        if (prior, current) != expected:
            raise ValueError(f"Query/namer prototype or retail word changed at {offset:#x}")
    if config["external_symbols"] != {
            "mSavePromptString": "0x801587E8",
            "mNamerPromptString": "0x80158810",
            "mFilenameLettersPointers": "0x80156AF8"}:
        raise ValueError("Query/namer external symbol bindings changed")


def compile_source(config: dict) -> bytes:
    BUILD.mkdir(parents=True, exist_ok=True)
    preprocessed, assembly, obj, linked, script = (
        BUILD / name for name in ("movies.i", "movies.s", "movies.o", "movies.elf", "movies.ld")
    )
    subprocess.run(
        ["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
         "-Iinclude", config["source_path"], "-o", relative(preprocessed)],
        cwd=ROOT, check=True,
    )
    subprocess.run(
        ["local/toolchain/gcc-2.7.2-cdk/cc1", "-quiet", "-O2", "-G8", "-mips1",
         "-mcpu=3000", "-msoft-float", relative(preprocessed), "-o", relative(assembly)],
        cwd=ROOT, check=True,
    )
    assignments = " ".join(f"{name} = {value};" for name, value in config["external_symbols"].items())
    script.write_text(
        f"{assignments} SECTIONS {{ .data {config['link_address']} : SUBALIGN(4) "
        "{ *(.data) *(.data.*) *(.sdata) *(.sdata.*) } "
        ".rdata : { *(.rdata) *(.rdata.*) } "
        "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) "
        "*(.comment) *(.gnu.attributes) } }\n",
        encoding="ascii",
    )
    with assembly.open("rb") as asm:
        subprocess.run(
            ["python3", "tools/maspsx_adapter.py", "--aspsx-version=2.77",
             "--run-assembler", "-o", relative(obj)],
            stdin=asm, cwd=ROOT, check=True,
        )
    subprocess.run(
        ["mipsel-linux-gnu-ld", "-T", relative(script), "-o", relative(linked),
         relative(obj)], cwd=ROOT, check=True,
    )
    elf = read_elf(linked)
    data_sections = [row for row in elf["sections"] if row["name"] == ".data"]
    if len(data_sections) != 1:
        raise ValueError("Expected one linked TITLE query and namer data data section")
    section = data_sections[0]
    if section["address"] != int(config["link_address"], 16) or section["size"] != 224 or any(section["data"][config["size"]:]):
        raise ValueError("Linked TITLE query and namer data section moved or changed size")
    for name, value in config["symbols"].items():
        symbols = [row for row in elf["symbols"] if row["name"] == name]
        if (len(symbols) != 1 or symbols[0]["section"] != elf["sections"].index(section)
                or symbols[0]["value"] != int(value, 16)):
            raise ValueError(f"Linked TITLE query and namer data symbol moved: {name}")
    compiled = section["data"][:config["size"]]
    if sha256(compiled) != config["target_sha256"]:
        raise ValueError("Authored TITLE query and namer data C does not match the retail SHA-256")
    (BUILD / "movies.bin").write_bytes(compiled)
    return compiled


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true",
                        help="Compare built C with the tracked retail hash, without disc inputs")
    args = parser.parse_args()
    if os.name == "nt":
        linux_run(["python3", "tools/match_title_query_namer_state.py", *sys.argv[1:]])
        return
    config = manifest()
    targets = [] if args.verify else retail_targets(config)
    if not args.verify:
        verify_prototype_layout(config)
    bootstrap()
    compiled = compile_source(config)
    if any(compiled != target for target in targets):
        raise ValueError("Authored TITLE query and namer data C differs from a retail disc")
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
