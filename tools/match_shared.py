"""Compile authored C with the pinned PS1 toolchain against SF2 retail bytes.

Only authored C, target hashes, and the toolchain pin are tracked. Original
executable slices and all ELF/build outputs remain under ignored local/.
This focused check does not make a whole-game ByteMatch report.
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

from bootstrap_matching import ROOT, bootstrap, linux_run
from elf32 import function_bytes, read_elf, write_text_elf


DEFAULT_MANIFEST = Path("config/shared_functions.json")


def sha(data):
    return hashlib.sha256(data).hexdigest()


def relative(path):
    return path.relative_to(ROOT).as_posix()


def source_body(path, name):
    source = path.read_text(encoding="utf-8")
    definitions = []
    for match in re.finditer(r"\b" + re.escape(name) + r"\s*\(", source):
        cursor, depth = match.end(), 1
        while cursor < len(source) and depth:
            depth += (source[cursor] == "(") - (source[cursor] == ")")
            cursor += 1
        if depth:
            continue
        body = re.match(r"\s*\{", source[cursor:])
        if body is not None:
            definitions.append((match.start(), cursor + body.end() - 1))
    if len(definitions) != 1:
        raise ValueError(f"Expected one source definition for {name}")
    declaration, opening = definitions[0]
    start = source.rfind("\n", 0, declaration) + 1
    depth = 0
    for index in range(opening, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if depth == 0:
                return source[start:index + 1]
    raise ValueError(f"Unclosed function body for {name}")


def target_code(image, address, size):
    load = int.from_bytes(image[0x18:0x1c], "little")
    payload_size = int.from_bytes(image[0x1c:0x20], "little")
    offset = 2048 + address - load
    if (address % 4 or size <= 0 or size % 4 or offset < 2048
            or offset + size > 2048 + payload_size or offset + size > len(image)):
        raise ValueError("Target function lies outside the PS-X executable payload")
    return image[offset:offset + size]


def linker_script(address, name, symbols):
    if not isinstance(symbols, dict):
        raise ValueError("Linker symbols must map names to PS1 addresses")
    assignments = []
    for symbol, value in symbols.items():
        if (not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", symbol)
                or symbol == name):
            raise ValueError(f"Invalid external linker symbol: {symbol}")
        if (not isinstance(value, str)
                or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value)
                or not 0x80010000 <= int(value, 16) < 0x80200000
                or int(value, 16) % 4):
            raise ValueError(f"Invalid external PS1 address: {symbol}")
        assignments.append(f"{symbol} = {value};\n")
    return ("".join(assignments)
            + f"SECTIONS {{ .text 0x{address:08X} : SUBALIGN(4) {{ *(.text) }} "
            "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) "
            "*(.comment) *(.gnu.attributes) } }\n")


def worker(executable, verify_only=False, manifest=ROOT / DEFAULT_MANIFEST):
    config = json.loads(manifest.read_text(encoding="utf-8"))
    build_root = ROOT / "local/build" / manifest.stem
    image = None if verify_only else executable.read_bytes()
    if image is not None and (not image.startswith(b"PS-X EXE")
                              or sha(image) != config["target_executable_sha256"]):
        raise ValueError("Supply the configured NTSC-U retail executable")
    rows = []
    names = set()
    for function in config["functions"]:
        name = function["name"]
        if name in names:
            raise ValueError(f"Duplicate function: {name}")
        names.add(name)
        address = int(function["address"], 16)
        size = function["size"]
        scope_name = function.get("scope", "main_core")
        if scope_name not in {"main_core", "init_overlay"}:
            raise ValueError(f"Unknown function scope: {scope_name}")
        if verify_only:
            target = None
        elif scope_name == "main_core":
            target = target_code(image, address, size)
        elif scope_name == "init_overlay":
            overlay_path = executable.parent / function["target_file"]
            overlay = overlay_path.read_bytes()
            if sha(overlay) != function["target_file_sha256"]:
                raise ValueError(f"Retail overlay fingerprint changed: {name}")
            offset = int(function["target_file_offset"], 16)
            if offset % 4 or offset < 0 or offset + size > len(overlay):
                raise ValueError(f"Invalid retail overlay interval: {name}")
            target = overlay[offset:offset + size]
        else:
            raise ValueError(f"Unknown function scope: {scope_name}")
        if target is not None and sha(target) != function["target_sha256"]:
            raise ValueError(f"Retail target fingerprint changed: {name}")
        source_path = ROOT / function["source_path"]
        directory = build_root / name
        directory.mkdir(parents=True, exist_ok=True)
        c_path, pp_path, asm_path, obj_path, elf_path, ld_path = (
            directory / ("function." + suffix)
            for suffix in ("c", "i", "s", "o", "elf", "ld")
        )
        c_path.write_text('#include "sf/recovered.h"\n' +
                          source_body(source_path, name) + "\n", encoding="utf-8")
        subprocess.run(
            ["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
             "-Iinclude", relative(c_path), "-o", relative(pp_path)], cwd=ROOT, check=True
        )
        compiler = function.get("compiler", "gcc-2.7.2-cdk")
        if compiler not in {"gcc-2.7.2-cdk", "gcc-2.7.2-psx"}:
            raise ValueError(f"Unsupported compiler: {compiler}")
        subprocess.run(
            [f"local/toolchain/{compiler}/cc1", "-quiet", "-O2", "-G8",
             "-mips1", "-mcpu=3000", "-msoft-float", relative(pp_path),
             "-o", relative(asm_path)], cwd=ROOT, check=True
        )
        with asm_path.open("rb") as assembly:
            subprocess.run(
                ["python3", "tools/maspsx_adapter.py", "--aspsx-version=2.77",
                 "--run-assembler", *function.get("assembler_flags", []),
                 "-o", relative(obj_path)], stdin=assembly, cwd=ROOT, check=True
            )
        ld_path.write_text(
            linker_script(address, name, function.get("linker_symbols", {})),
            encoding="utf-8"
        )
        subprocess.run(
            ["mipsel-linux-gnu-ld", "-T", relative(ld_path), "-e", name,
             "-o", relative(elf_path), relative(obj_path)], cwd=ROOT, check=True
        )
        elf = read_elf(elf_path)
        symbols = [symbol for symbol in elf["symbols"]
                   if symbol["name"] == name and symbol["type"] == 2]
        if len(symbols) != 1 or symbols[0]["value"] != address:
            raise ValueError(f"Linked function moved from the retail address: {name}")
        compiled = function_bytes(elf_path, name)
        if target is not None:
            write_text_elf(directory / "target.elf", target, address, name)
        write_text_elf(directory / "base.elf", compiled, address, name)
        exact = (len(compiled) == size and sha(compiled) == function["target_sha256"]
                 and (target is None or compiled == target))
        rows.append({
            "name": name, "scope": scope_name, "address": function["address"],
            "target_size": size, "compiled_size": len(compiled),
            "target_sha256": function["target_sha256"], "compiled_sha256": sha(compiled),
            "exact": exact,
        })
        print(f"{name}: {len(compiled)}/{size} bytes, " +
              ("EXACT" if exact else "nonmatching"), flush=True)
    result = {"version": config["version"],
              "target_executable_sha256": config["target_executable_sha256"],
              "verification_mode": "tracked_fingerprints" if verify_only else "retail_bytes",
              "functions": rows,
              "exact_main_code_bytes": sum(row["target_size"] for row in rows
                                           if row["exact"] and row["scope"] == "main_core"),
              "exact_overlay_code_bytes": sum(row["target_size"] for row in rows
                                              if row["exact"] and row["scope"] != "main_core")}
    build_root.mkdir(parents=True, exist_ok=True)
    (build_root / "build.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(f"Exact C: {result['exact_main_code_bytes']} main bytes, "
          f"{result['exact_overlay_code_bytes']} overlay bytes in "
          f"{sum(row['exact'] for row in rows)}/{len(rows)} routines.")
    if not all(row["exact"] for row in rows):
        raise SystemExit(1)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", type=Path,
                        default=Path("analysis/disc1/extracted/SCUS_944.51"))
    parser.add_argument("--verify", action="store_true",
                        help="Rebuild against tracked target hashes without game inputs")
    parser.add_argument("--manifest", type=Path, default=DEFAULT_MANIFEST)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = (ROOT / args.manifest).resolve()
    if not manifest.is_relative_to(ROOT.resolve()):
        raise ValueError("Manifest must be inside this repository")
    if args.worker:
        worker((ROOT / args.exe).resolve(), args.verify, manifest)
    else:
        bootstrap()
        if os.name == "nt":
            command = ["python3", "tools/match_shared.py", "--worker", "--exe", args.exe.as_posix(),
                       "--manifest", args.manifest.as_posix()]
            if args.verify:
                command.append("--verify")
            linux_run(command)
        else:
            worker((ROOT / args.exe).resolve(), args.verify, manifest)


if __name__ == "__main__":
    main()
