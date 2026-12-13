"""Rebuild retail overlay data objects (.rdata/.data and the overlay id word) from C.

config/overlay_data_objects.json lists, per overlay file, its load address and
data section ranges, and the data objects rebuilt from C under src/data/overlay.
Each object is compiled with the pinned PS1 compiler, linked at its runtime
address (load address + file offset) with referenced symbols bound to their
retail addresses, and must reproduce the overlay file bytes exactly.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys

from bootstrap_matching import ROOT, bootstrap, linux_run
from elf32 import read_elf


MANIFEST = ROOT / "config/overlay_data_objects.json"
CONFIG = ROOT / "config/bytematch.json"
BUILD = ROOT / "local/build/overlay_data"
SECTIONS = ("rdata", "data", "sdata")
OTHER_BASES = {"rdata": 0x10000000, "data": 0x20000000, "sdata": 0x30000000,
               "sbss": 0x40000000, "bss": 0x50000000}
LOAD_ADDRESS = 0x80010000


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def relative(path: Path) -> str:
    return path.relative_to(ROOT).as_posix()


def _string_length(text: str) -> int:
    body, length, index = text.strip()[1:-1], 0, 0
    while index < len(body):
        if body[index] == "\\":
            index += 1
            if body[index] in "01234567":
                digits = 1
                while digits < 3 and index + digits < len(body) and body[index + digits] in "01234567":
                    digits += 1
                index += digits
            elif body[index] == "x":
                index += 1
                while index < len(body) and body[index] in "0123456789abcdefABCDEF":
                    index += 1
            else:
                index += 1
        else:
            index += 1
        length += 1
    return length


def assembly_sizes(path: Path) -> dict:
    """Unpadded byte size of each data section, from the compiler's assembly."""
    sizes, current = {}, "text"
    widths = {".word": 4, ".half": 2, ".short": 2, ".byte": 1}
    for line in path.read_text(encoding="latin-1").splitlines():
        line = line.split("#", 1)[0].strip()
        if not line or line.endswith(":"):
            continue
        parts = line.split(None, 1)
        directive, argument = parts[0], parts[1] if len(parts) > 1 else ""
        if directive in (".text", ".data", ".rdata", ".sdata", ".bss", ".sbss"):
            current = directive[1:]
            continue
        if directive == ".section":
            current = argument.split(",")[0].strip().lstrip(".")
            continue
        offset = sizes.get(current, 0)
        if directive == ".align":
            step = 1 << int(argument)
            offset = (offset + step - 1) & -step
        elif directive in widths:
            offset += widths[directive] * len([item for item in argument.split(",") if item.strip()])
        elif directive == ".space":
            offset += int(argument, 0)
        elif directive in (".ascii", ".asciiz"):
            offset += _string_length(argument) + (directive == ".asciiz")
        elif directive in (".comm", ".lcomm", ".globl", ".local", ".file", ".type",
                           ".size", ".set", ".ent", ".end", ".frame", ".mask",
                           ".fmask", ".extern", ".gnu_attribute", ".previous"):
            continue
        elif current != "text":
            raise ValueError(f"Unsupported data directive in {path.name}: {line}")
        sizes[current] = offset
    return {key: value for key, value in sizes.items() if key != "text" and value}


def parts_of(row: dict) -> list:
    if "parts" in row:
        return [{**part, "unit": f"{row['name']}_{part['section']}"} for part in row["parts"]]
    return [{"section": row["section"], "address": row["address"], "size": row["size"],
             "target_sha256": row["target_sha256"], "unit": row["name"]}]


def compile_object(row: dict) -> dict:
    """Compile one source file; return {unit name: bytes} for each section part."""
    assembly, obj = assemble_object(row, BUILD)
    return link_object(row, BUILD, assembly, obj)


def object_sections(row):
    wanted = {part["section"]: part for part in parts_of(row)}
    if not set(wanted) <= set(SECTIONS):
        raise ValueError(f"Unknown section for {row['name']}")
    return wanted


def assemble_object(row, build):
    """Produce assembly and a relocatable object, independent of its final load address."""
    name, wanted = row["name"], object_sections(row)
    work = build / name
    work.mkdir(parents=True, exist_ok=True)
    preprocessed, assembly, obj = (work / f"{name}.{suffix}" for suffix in ("i", "s", "o"))
    subprocess.run(
        ["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
         "-Iinclude", row["source_path"], "-o", relative(preprocessed)],
        cwd=ROOT, check=True)
    gp = row.get("gp_size", 8 if "sdata" in wanted else 0)
    subprocess.run(
        ["local/toolchain/gcc-2.7.2-cdk/cc1", "-quiet", "-O2", f"-G{gp}", "-mips1",
         "-mcpu=3000", "-msoft-float", relative(preprocessed), "-o", relative(assembly)],
        cwd=ROOT, check=True)
    with assembly.open("rb") as asm:
        subprocess.run(
            ["python3", "tools/maspsx_adapter.py", "--aspsx-version=2.77",
             "--run-assembler", "-o", relative(obj)],
            stdin=asm, cwd=ROOT, check=True)
    return assembly, obj


def link_object(row, build, assembly, obj):
    """Bind a compiled object and validate its complete, unpadded sections and labels."""
    name, wanted = row["name"], object_sections(row)
    work = build / name
    work.mkdir(parents=True, exist_ok=True)
    linked, script = (work / f"{name}.{suffix}" for suffix in ("elf", "ld"))
    assignments = " ".join(f"{symbol} = {value};"
                           for symbol, value in row.get("external_symbols", {}).items())
    inputs = {"rdata": "*(.rdata) *(.rdata.*) *(.rodata) *(.rodata.*)",
              "data": "*(.data) *(.data.*)", "sdata": "*(.sdata) *(.sdata.*)",
              "sbss": "*(.sbss) *(.sbss.*)", "bss": "*(.bss) *(.bss.*) *(COMMON)"}
    outputs = []
    for section, pattern in inputs.items():
        if section in wanted:
            outputs.append(f".{section} {wanted[section]['address']} : SUBALIGN(4) {{ {pattern} }}")
        else:
            outputs.append(f".{section} 0x{OTHER_BASES[section]:08X} : {{ {pattern} }}")
    outputs.append(".text 0x60000000 : { *(.text) *(.text.*) }")
    script.write_text(
        f"{assignments} SECTIONS {{ {' '.join(outputs)} "
        "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.mdebug*) "
        "*(.comment) *(.gnu.attributes) } }\n", encoding="ascii")
    subprocess.run(["mipsel-linux-gnu-ld", "-T", relative(script), "-o", relative(linked),
                    relative(obj)], cwd=ROOT, check=True)
    elf = read_elf(linked)
    by_name = {row_["name"]: row_ for row_ in elf["sections"]}
    for other in [*OTHER_BASES, "text"]:
        if other not in wanted and by_name.get(f".{other}", {}).get("size", 0):
            raise ValueError(f"{name}: unexpected bytes in .{other}")
    sizes = assembly_sizes(assembly)
    if {key: value for key, value in sizes.items()} != {
            section: part["size"] for section, part in wanted.items()}:
        raise ValueError(f"{name}: assembled section sizes {sizes} differ from the manifest")
    result, ranges = {}, []
    for section, part in wanted.items():
        address = int(part["address"], 16)
        output = by_name.get(f".{section}")
        # GNU as pads each ELF section to 16 bytes; that zero tail is not source content.
        if (output is None or output["address"] != address
                or output["size"] < part["size"] or output["size"] > (part["size"] + 15) & ~15
                or any(output["data"][part["size"]:])):
            raise ValueError(f"{name}: linked .{section} is at the wrong address or has the "
                             f"wrong size ({output and hex(output['address'])}, "
                             f"{output and output['size']})")
        ranges.append((elf["sections"].index(output), address, address + part["size"]))
        compiled = bytes(output["data"][:part["size"]])
        (build / f"{part['unit']}.bin").write_bytes(compiled)
        result[part["unit"]] = compiled
    for symbol, value in row.get("symbols", {}).items():
        found = [entry for entry in elf["symbols"] if entry["name"] == symbol]
        if (len(found) != 1 or not any(index == found[0]["section"] and
                                       found[0]["value"] == int(value, 16)
                                       for index, _, _ in ranges)):
            raise ValueError(f"{name}: symbol {symbol} is not at {value}")
    return result


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true",
                        help="Compare built C with tracked retail hashes, without disc inputs")
    parser.add_argument("--bin", type=Path, default=Path("analysis/disc1/extracted"),
                        help="Folder holding the extracted retail BIN/*.OVL files")
    parser.add_argument("--only", action="append", help="Build only the named object(s)")
    args = parser.parse_args()
    if os.name == "nt":
        linux_run(["python3", "tools/match_overlay_data.py", *sys.argv[1:]])
        return
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    config = json.loads(CONFIG.read_text(encoding="utf-8"))
    if manifest["version"] != config["version"]:
        raise ValueError("Overlay data manifest does not target the configured version")
    images = {}
    if not args.verify:
        for name, info in manifest["files"].items():
            images[name] = (ROOT / info["input"] if "input" in info else ROOT / args.bin / name).read_bytes()
            if sha256(images[name]) != info["sha256"]:
                raise ValueError(f"Target is not the configured retail {name}")
    bootstrap()
    BUILD.mkdir(parents=True, exist_ok=True)
    results, failures = [], []
    for row in manifest["objects"]:
        if args.only and row["name"] not in args.only:
            continue
        info = manifest["files"][row["file"]]
        if int(row["address"], 16) != int(info["load_address"], 16) + int(row["file_offset"], 16):
            failures.append(f"{row['name']}: address is not load address + file offset")
            continue
        try:
            built = compile_object(row)
        except (ValueError, subprocess.CalledProcessError) as error:
            failures.append(f"{row['name']}: {error}")
            continue
        exact = True
        for part in parts_of(row):
            compiled = built[part["unit"]]
            same = sha256(compiled) == part["target_sha256"]
            if images:
                offset = int(row["file_offset"], 16)
                same = same and compiled == images[row["file"]][offset:offset + part["size"]]
            if not same:
                failures.append(f"{part['unit']}: compiled bytes differ from retail")
            exact = exact and same
        results.append({"name": row["name"], "exact": exact,
                        "size": sum(part["size"] for part in parts_of(row))})
    BUILD.joinpath("build.json").write_text(json.dumps({
        "verification_mode": "tracked_fingerprint" if args.verify else "retail_bytes",
        "objects": results}, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({"objects": len(results),
                      "matched_data_bytes": sum(r["size"] for r in results if r["exact"]),
                      "verification_mode": "tracked_fingerprint" if args.verify else "retail_bytes"}))
    if failures:
        raise SystemExit("\n".join(failures))


if __name__ == "__main__":
    main()