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
import shutil
import subprocess
import sys

import bnr_storage
import particle_storage
from bootstrap_matching import ROOT, bootstrap, linux_run, unit_dir
from elf32 import function_bytes, read_elf, write_text_elf


DEFAULT_MANIFEST = Path("config/shared_functions.json")
# Hand-written assembly sources (src/asm/*.s, user decision 2026-12-03): GNU as for the
# R3000 with the source's own .set noreorder, as in SF1/SF3.
ASM_FLAGS = ["-march=r3000", "-mabi=32", "-EL", "-no-pad-sections"]


TOOL_FINGERPRINT = None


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
        # Old-style (K&R) definitions: parameter declarations sit between ")" and "{".
        body = re.match(r"(?:\s*[A-Za-z_][\w \t\*]*\w\s*;)*\s*\{", source[cursor:])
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


def is_asm(function):
    return function["source_path"].endswith(".s")


def validate_asm_item(function, manifest=None):
    """A hand-written assembly routine: one file under src/asm/, no compiler settings,
    the routine defined globally, and the evidence that the original was assembly."""
    path = function["source_path"]
    if not re.fullmatch(r"src/asm/[a-z0-9_]+\.s", path):
        raise ValueError(f"Assembly sources live directly under src/asm/: {path}")
    if function.get("scope", "main_core") != "main_core":
        import movie_sdk
        if manifest != (ROOT / movie_sdk.ASM_MANIFEST).resolve():
            raise ValueError("Unreviewed overlay assembly manifest")
        overlay, = (o for o in movie_sdk.load("config/overlay_code_scope.json")["overlays"]
                    if o["file"] == movie_sdk.FILE)
        movie_sdk.validate_asm_owner(function, overlay)
    if any(key in function for key in ("compiler", "compiler_extra_flags", "assembler_flags")):
        raise ValueError(f"Assembly routines take no compiler settings: {function['name']}")
    if function.get("hand_written_assembly") is not True or len(
            str(function.get("hand_written_evidence", "")).strip()) < 40:
        raise ValueError(f"Missing hand-written assembly evidence: {function['name']}")
    text = (ROOT / path).read_text(encoding="utf-8")
    if not re.search(r"^\s*\.globl\s+" + re.escape(function["name"]) + r"\s*$", text, re.M):
        raise ValueError(f"Assembly source does not define {function['name']}")


def target_code(image, address, size):
    load = int.from_bytes(image[0x18:0x1c], "little")
    payload_size = int.from_bytes(image[0x1c:0x20], "little")
    offset = 2048 + address - load
    if (address % 4 or size <= 0 or size % 4 or offset < 2048
            or offset + size > 2048 + payload_size or offset + size > len(image)):
        raise ValueError("Target function lies outside the PS-X executable payload")
    return image[offset:offset + size]


def validate_external_alignment(symbol, address, assembly):
    if address % 4 == 0:
        return
    if symbol == "_gp":
        raise ValueError(f"Invalid external PS1 address: {symbol}")
    lines = [line.split("#", 1)[0].strip() for line in assembly.splitlines()]
    declaration = re.compile(
        rf"\.extern\s+{re.escape(symbol)}\s*(?:,\s*(0[xX][0-9a-fA-F]+|[0-9]+))?\s*")
    sizes = [match[1] for line in lines if (match := declaration.fullmatch(line))]
    if not sizes or any(size is None for size in sizes):
        raise ValueError(f"Invalid external PS1 address: {symbol}")
    declared_sizes = {int(size, 16 if size.lower().startswith("0x") else 10) for size in sizes}
    if declared_sizes not in ({1}, {2}) or address % next(iter(declared_sizes)):
        raise ValueError(f"Invalid external PS1 address: {symbol}")
    # Size two also needs a direct halfword access, not merely an address or byte array.
    halfword_access = False
    widths = dict(lb=1, lbu=1, sb=1, lwl=1, lwr=1, swl=1, swr=1, la=1,
                  lh=2, lhu=2, sh=2, lw=4, sw=4,
                  lwc0=4, lwc1=4, lwc2=4, lwc3=4,
                  swc0=4, swc1=4, swc2=4, swc3=4)
    reference = re.compile(rf"(?<![A-Za-z_0-9.$]){re.escape(symbol)}(?![A-Za-z_0-9.$])")
    operand_pattern = re.compile(
        rf"{re.escape(symbol)}([+-](?:0[xX][0-9a-fA-F]+|[0-9]+))?")
    for line in lines:
        if not line or line.startswith(".") or not reference.search(line):
            continue
        pieces = line.split(None, 1)
        opcode = pieces[0]
        operand = pieces[1].rsplit(",", 1)[-1].strip() if len(pieces) == 2 else ""
        match = operand_pattern.fullmatch(operand)
        if opcode not in widths or match is None:
            raise ValueError(f"Unsupported unaligned external use: {symbol}: {line}")
        offset = int(match[1], 16 if "0x" in match[1].lower() else 10) if match[1] else 0
        if (not 0x80010000 <= address + offset < 0x80200000
                or (address + offset) % widths[opcode]):
            raise ValueError(f"Unaligned or out-of-range external access: {symbol}: {line}")
        if opcode in {"lh", "lhu", "sh"} and offset == 0:
            halfword_access = True
    if declared_sizes == {2} and not halfword_access:
        raise ValueError(f"Invalid external PS1 address: {symbol}")


ABSOLUTE_SYMBOL_OPCODES = {"la", "li", "lui", "addiu", "ori"}


def validate_absolute_symbols(absolute_symbols, symbols, name, assembly):
    """Rows may declare link-time constants (e.g. an overlay size the original program
    took from a linker-defined symbol such as _SN_OVL_<name>_size, reached with lui/addiu).
    They are plain values, never PS1 addresses: each must be listed per ledger row, lie
    below 0x80000000, and may only be used to materialise the value (no memory access)."""
    if not isinstance(absolute_symbols, dict):
        raise ValueError("Absolute symbols must map names to constant values")
    lines = [line.split("#", 1)[0].strip() for line in assembly.splitlines()]
    assignments = []
    for symbol, value in absolute_symbols.items():
        if (not isinstance(symbol, str)
                or not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", symbol)
                or symbol == name or symbol in symbols or symbol == "_gp"):
            raise ValueError(f"Invalid absolute linker symbol: {symbol}")
        if (not isinstance(value, str)
                or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value)
                or int(value, 16) >= 0x80000000):
            raise ValueError(f"Invalid absolute symbol value: {symbol}")
        reference = re.compile(rf"(?<![A-Za-z_0-9.$]){re.escape(symbol)}(?![A-Za-z_0-9.$])")
        for line in lines:
            if not line or line.startswith(".") or not reference.search(line):
                continue
            if line.split(None, 1)[0] not in ABSOLUTE_SYMBOL_OPCODES:
                raise ValueError(f"Absolute symbol used as memory: {symbol}: {line}")
        assignments.append(f"{symbol} = {value};\n")
    return "".join(assignments)


OVERLAY_ABSOLUTE_LIMIT = 0x00200000


def validate_overlay_absolute_symbols(function):
    """Overlay and mission rows may name link-time constants (absolute_symbols) only with
    per-symbol evidence in "absolute_symbol_evidence" (at least 16 characters each, at most
    four symbols), and only as non-zero, word-aligned values below 0x00200000: sizes and
    offsets, never a RAM or code address. validate_absolute_symbols still requires that the
    constant is only materialised (la/li/lui/addiu/ori), never used as memory."""
    symbols = function.get("absolute_symbols")
    evidence = function.get("absolute_symbol_evidence")
    if (not isinstance(symbols, dict) or not symbols or len(symbols) > 4
            or not isinstance(evidence, dict) or set(evidence) != set(symbols)):
        raise ValueError(f"Overlay absolute symbols need per-symbol evidence: {function['name']}")
    for symbol, value in symbols.items():
        if not isinstance(value, str) or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value):
            raise ValueError(f"Invalid absolute symbol value: {symbol}")
        number = int(value, 16)
        if number % 4 or not 0 < number < OVERLAY_ABSOLUTE_LIMIT:
            raise ValueError(f"Overlay absolute symbol outside the link-constant range: {symbol}")
        text = evidence[symbol]
        if not isinstance(text, str) or len(text.strip()) < 16:
            raise ValueError(f"Overlay absolute symbol needs identity evidence: {symbol}")


def linker_script(address, name, symbols, assembly="", rdata_address=None,
                  absolute_symbols=None):
    if (type(address) is not int or not 0x80010000 <= address < 0x80200000
            or address % 4):
        raise ValueError("Invalid PS1 code address")
    if not isinstance(symbols, dict):
        raise ValueError("Linker symbols must map names to PS1 addresses")
    assignments = []
    for symbol, value in symbols.items():
        if (not isinstance(symbol, str)
                or not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", symbol)
                or symbol == name):
            raise ValueError(f"Invalid external linker symbol: {symbol}")
        if (not isinstance(value, str)
                or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value)
                or not 0x80010000 <= int(value, 16) < 0x80200000):
            raise ValueError(f"Invalid external PS1 address: {symbol}")
        validate_external_alignment(symbol, int(value, 16), assembly)
        assignments.append(f"{symbol} = {value};\n")
    rdata = ""
    if rdata_address is not None:
        # Switch jump tables (and other read-only data the routine emits) are placed at
        # their retail .rdata address so the lui/lw table references match exactly.
        if (type(rdata_address) is not int or not 0x80010000 <= rdata_address < 0x80200000
                or rdata_address % 4):
            raise ValueError("Invalid PS1 .rdata address")
        rdata = f".rdata 0x{rdata_address:08X} : SUBALIGN(4) {{ *(.rdata) *(.rodata) }} "
    if absolute_symbols is not None:
        assignments.append(validate_absolute_symbols(absolute_symbols, symbols, name, assembly))
    return ("".join(assignments)
            + f"SECTIONS {{ .text 0x{address:08X} : SUBALIGN(4) {{ *(.text) }} " + rdata
            + "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) "
            "*(.comment) *(.gnu.attributes) } }\n")


def rdata_address(function):
    """Optional retail address of the routine's own .rdata (switch jump tables)."""
    value = function.get("rdata_address")
    if value is None:
        return None
    if not isinstance(value, str) or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value):
        raise ValueError(f"Invalid rdata_address: {function['name']}")
    if not re.fullmatch(r"[0-9a-f]{64}", function.get("rdata_sha256", "")):
        raise ValueError(f"rdata_address needs rdata_sha256: {function['name']}")
    return int(value, 16)


def rdata_bytes(elf_path):
    sections = [section for section in read_elf(elf_path)["sections"]
                if section["name"] == ".rdata" and section["type"] == 1]
    return sections[0]["data"] if sections else b""


def rdata_matches(table, fingerprint):
    """Return the routine's tables when they equal the fingerprint, else None.

    GNU as pads a MIPS section to a 16-byte multiple while the retail table may be
    followed directly by the next unit's data, so the compiled .rdata is also
    accepted after dropping up to 12 trailing zero bytes of that padding (word steps).
    """
    for cut in range(0, 13, 4):
        if cut > len(table) - 4:
            break
        if cut and any(table[len(table) - cut:]):
            break
        if sha(table[:len(table) - cut]) == fingerprint:
            return table[:len(table) - cut]
    return None


def text_overrun(text, size):
    """Bytes by which a routine's linked .text runs past its own size.

    Per-function objects are zero-filled by GNU as to a 16-byte multiple. That fill
    is a build artifact: it is never credited and stays owned by whatever follows
    in retail. Anything else past the routine's end (non-zero bytes, or 16 or more
    bytes) is real extra content and fails the build. Returns the fill size.
    """
    overrun = len(text) - size
    if overrun <= 0:
        return 0
    if overrun >= 16 or any(text[size:]):
        raise ValueError("linked .text runs past the routine with content other than alignment fill")
    return overrun


def alignment_pad_ok(text, size, flag):
    """Check a row's explicit "unowned_alignment_pad" flag against its linked .text.

    A per-function object is padded by GNU as with zero bytes up to a 16-byte
    multiple. Where the retail routine is followed directly by the next item, that
    fill reaches past the routine's end. Such a routine is credited at its own size
    only when its row carries {"bytes": N, "reason": "..."}, the .text is exactly
    size + N bytes, N is the zero fill that completes the 16-byte multiple (4, 8 or
    12) and every fill byte is zero. Rows without the flag are unchanged.
    """
    if not isinstance(flag, dict) or set(flag) != {"bytes", "reason"}:
        return False
    pad = flag["bytes"]
    if (type(pad) is not int or pad not in (4, 8, 12) or not isinstance(flag["reason"], str)
            or not flag["reason"].strip()):
        return False
    return (len(text) == size + pad and (size + pad) % 16 == 0 and pad == -size % 16
            and not any(text[size:]))


def text_bytes(elf_path):
    sections = [section for section in read_elf(elf_path).get("sections", [])
                if section.get("name") == ".text" and section.get("type") == 1]
    return sections[0]["data"] if sections else b""


def compile_function(function, pp_path, asm_path, ld_path, obj_path, elf_path, address, name):
    if is_asm(function):
        # Hand-written assembly: assemble the tracked source as is, then the same
        # link and checks as compiled C.
        subprocess.run(["mipsel-linux-gnu-as", *ASM_FLAGS, "-o", relative(obj_path),
                        relative(asm_path)], cwd=ROOT, check=True)
        ld_path.write_text(
            linker_script(address, name, function.get("linker_symbols", {}),
                          asm_path.read_text(encoding="utf-8"), rdata_address(function),
                          function.get("absolute_symbols")),
            encoding="utf-8")
        subprocess.run(["mipsel-linux-gnu-ld", "-T", relative(ld_path), "-e", name,
                        "-o", relative(elf_path), relative(obj_path)], cwd=ROOT, check=True)
        return
    compiler = function.get("compiler", "gcc-2.7.2-cdk")
    pinned = json.loads((Path(__file__).resolve().parent.parent / "config/matching_toolchain.json")
                        .read_text(encoding="utf-8"))
    allowed = {pinned["gcc"]["version"],
               *(entry["version"] for entry in pinned.get("additional_compilers", []))}
    if compiler not in allowed:
        raise ValueError(f"Unsupported compiler: {compiler}")
    subprocess.run(
        [f"local/toolchain/{compiler}/cc1", "-quiet", "-O2", "-G8",
         "-mips1", "-mcpu=3000", "-msoft-float", *function.get("compiler_extra_flags", []),
         relative(pp_path),
         "-o", relative(asm_path)], cwd=ROOT, check=True
    )
    ld_path.write_text(
        linker_script(address, name, function.get("linker_symbols", {}),
                      asm_path.read_text(encoding="utf-8"), rdata_address(function),
                      function.get("absolute_symbols")),
        encoding="utf-8"
    )
    with asm_path.open("rb") as assembly:
        subprocess.run(
            ["python3", "tools/maspsx_adapter.py", "--aspsx-version=2.77",
             "--run-assembler", *function.get("assembler_flags", []),
             "-o", relative(obj_path)], stdin=assembly, cwd=ROOT, check=True
        )
    subprocess.run(
        ["mipsel-linux-gnu-ld", "-T", relative(ld_path), "-e", name,
         "-o", relative(elf_path), relative(obj_path)], cwd=ROOT, check=True
    )


def worker(executable, verify_only=False, manifest=ROOT / DEFAULT_MANIFEST):
    global TOOL_FINGERPRINT
    if os.environ.get("SF_MATCH_CACHE"):
        tools = Path(__file__).resolve().parent
        TOOL_FINGERPRINT = sha(b"".join(path.read_bytes() for path in (
            tools / "match_shared.py", tools / "maspsx_adapter.py",
            tools.parent / "config/matching_toolchain.json")))
    config = json.loads(manifest.read_text(encoding="utf-8"))
    if manifest.name == "movie_sdk_asm.json":
        import movie_sdk
        if manifest.resolve() != (ROOT / movie_sdk.ASM_MANIFEST).resolve():
            raise ValueError("Wrong MOVIE assembly manifest path")
        overlay, = (o for o in movie_sdk.load("config/overlay_code_scope.json")["overlays"]
                    if o["file"] == movie_sdk.FILE)
        movie_sdk.asm_entries(overlay)
    build_root = ROOT / "local/build" / manifest.stem
    image = None if verify_only else executable.read_bytes()
    if image is not None and (not image.startswith(b"PS-X EXE")
                              or sha(image) != config["target_executable_sha256"]):
        raise ValueError("Supply the configured NTSC-U retail executable")
    rows = []
    names = set()
    mission = [row for row in config["functions"] if row.get("scope") == "mission_overlay"]
    if mission:
        from overlay_progress import mission_function_scope, validate_mission_functions
        validate_mission_functions(mission)
    for function in config["functions"]:
        if function["name"] in names:
            raise ValueError(f"Duplicate function: {function['name']}")
        names.add(function["name"])

    def build_one(function):
        name = function["name"]
        address = int(function["address"], 16)
        size = function["size"]
        scope_name = function.get("scope", "main_core")
        if scope_name not in {"main_core", "init_overlay", "movie_overlay",
                              "menu_overlay", "title_overlay", "mission_overlay"}:
            raise ValueError(f"Unknown function scope: {scope_name}")
        if scope_name != "main_core" and ("absolute_symbols" in function
                                           or "absolute_symbol_evidence" in function):
            validate_overlay_absolute_symbols(function)
        if verify_only:
            target = None
        elif scope_name == "main_core":
            target = target_code(image, address, size)
        elif scope_name == "mission_overlay":
            overlay = mission_function_scope(function)
            raw = (ROOT / overlay["input"]).read_bytes()
            if len(raw) != overlay["file_size"] or sha(raw) != overlay["file_sha256"]:
                raise ValueError(f"Retail mission module fingerprint changed: {name}")
            offset = int(function["target_file_offset"], 16)
            target = raw[offset:offset + size]
        elif scope_name.endswith("_overlay"):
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
        directory = build_root / unit_dir(name)
        directory.mkdir(parents=True, exist_ok=True)
        c_path, pp_path, asm_path, obj_path, elf_path, ld_path = (
            directory / ("function." + suffix)
            for suffix in ("c", "i", "s", "o", "elf", "ld")
        )
        if is_asm(function):
            validate_asm_item(function, manifest)
            # The tracked assembly is both the "preprocessed" input (cache key) and
            # the assembler input.
            text = source_path.read_text(encoding="utf-8")
            pp_path.write_text(text, encoding="utf-8")
            asm_path.write_text(text, encoding="utf-8")
        else:
            c_path.write_text('#include "sf/recovered.h"\n' +
                              source_body(source_path, name) + "\n", encoding="utf-8")
            subprocess.run(
                ["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
                 "-Iinclude", relative(c_path), "-o", relative(pp_path)], cwd=ROOT, check=True
            )
        cache = None
        if os.environ.get("SF_MATCH_CACHE") and pp_path.is_file():
            # Opt-in compile cache: keyed by the preprocessed source, every flag that
            # reaches the compiler/assembler/linker, and the bytes of this tool chain.
            cache = ROOT / "local/build/compile_cache" / sha(json.dumps([
                pp_path.read_text(encoding="utf-8"), function.get("compiler", "gcc-2.7.2-cdk"),
                function.get("assembler_flags", []), function.get("linker_symbols", {}),
                address, name, TOOL_FINGERPRINT]
                + ([function["compiler_extra_flags"]] if "compiler_extra_flags" in function else [])
                + ([function["absolute_symbols"]] if "absolute_symbols" in function else [])
                + ([function["rdata_address"]] if "rdata_address" in function else [])).encode())
        if cache is not None and (cache / "function.elf").exists():
            for suffix in ("s", "o", "ld", "elf"):
                shutil.copyfile(cache / ("function." + suffix), directory / ("function." + suffix))
        else:
            compile_function(function, pp_path, asm_path, ld_path, obj_path, elf_path,
                             address, name)
            if cache is not None:
                cache.mkdir(parents=True, exist_ok=True)
                for suffix in ("s", "o", "ld", "elf"):
                    shutil.copyfile(directory / ("function." + suffix), cache / ("function." + suffix))
        elf = read_elf(elf_path)
        symbols = [symbol for symbol in elf["symbols"]
                   if symbol["name"] == name and symbol["type"] == 2]
        if len(symbols) != 1 or symbols[0]["value"] != address:
            raise ValueError(f"Linked function moved from its configured address: {name}")
        compiled = function_bytes(elf_path, name)
        code_size = size
        if scope_name == "main_core" and name == particle_storage.OWNER:
            code_size = len(particle_storage.code_view(elf, compiled))
        # validate_mission_functions already bound this owner to its exclusion.
        if scope_name == "mission_overlay" and name == bnr_storage.OWNER:
            bnr_storage.verify_object(elf, compiled)
            code_size -= bnr_storage.END - bnr_storage.START
        if target is not None:
            write_text_elf(directory / "target.elf", target, address, name)
        write_text_elf(directory / "base.elf", compiled, address, name)
        exact = (len(compiled) == size and sha(compiled) == function["target_sha256"]
                 and (target is None or compiled == target))
        try:
            text_overrun(text_bytes(elf_path), size)
        except ValueError:
            # Real content past the routine's end is never acceptable.
            exact = False
        if is_asm(function) and scope_name != "main_core":
            obj = read_elf(obj_path)
            external = {s["name"] for s in obj["symbols"] if s["section"] == 0 and s["name"]}
            exact = (exact and text_bytes(elf_path) == compiled and len(text_bytes(obj_path)) == size
                     and external == set(function["linker_symbols"]))
        if "unowned_alignment_pad" in function:
            # Credit stays at the routine's own size; the zero fill past its end
            # belongs to whatever follows in retail (see docs/BYTEMATCH.md).
            exact = exact and alignment_pad_ok(text_bytes(elf_path), size,
                                               function["unowned_alignment_pad"])
        if rdata_address(function) is not None:
            # The jump tables must also come out byte-exact at their retail address.
            # (Their bytes are credited to the data category, not to this routine.)
            tables = rdata_matches(rdata_bytes(elf_path), function["rdata_sha256"])
            retail_tables = (None if image is None or scope_name != "main_core" or not tables
                             else target_code(image, rdata_address(function), len(tables)))
            if image is not None and scope_name == "movie_overlay" and tables:
                table_start = offset + rdata_address(function) - address
                if table_start < 0 or table_start + len(tables) > len(overlay):
                    raise ValueError(f"Invalid MOVIE table interval: {name}")
                retail_tables = overlay[table_start:table_start + len(tables)]
            exact = exact and bool(tables) and (
                retail_tables is None or tables == retail_tables)
        row = {
            "name": name, "scope": scope_name, "address": function["address"],
            "target_size": size, "compiled_size": len(compiled),
            "target_sha256": function["target_sha256"], "compiled_sha256": sha(compiled),
            "exact": exact,
        }
        if code_size != size:
            row["code_size"] = code_size
        if scope_name == "mission_overlay":
            row.update({key: function[key] for key in (
                "target_file", "target_file_offset", "target_file_sha256")})
        print(f"{name}: {len(compiled)}/{size} bytes, " +
              ("EXACT" if exact else "nonmatching"), flush=True)
        return row

    # Optional parallel rebuild (SF_MATCH_JOBS, default 1); row order is unchanged.
    jobs = max(1, int(os.environ.get("SF_MATCH_JOBS", "1")))
    if jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            rows = list(pool.map(build_one, config["functions"]))
    else:
        rows = [build_one(function) for function in config["functions"]]
    result = {"version": config["version"],
              "target_executable_sha256": config["target_executable_sha256"],
              "verification_mode": "tracked_fingerprints" if verify_only else "retail_bytes",
              "functions": rows,
              "exact_main_code_bytes": sum(row.get("code_size", row["target_size"]) for row in rows
                                           if row["exact"] and row["scope"] == "main_core"),
              "exact_overlay_code_bytes": sum(row.get("code_size", row["target_size"]) for row in rows
                                              if row["exact"] and row["scope"] != "main_core")}
    asm_names = {function["name"] for function in config["functions"] if is_asm(function)}
    exact_asm = [row for row in rows if row["exact"] and row["name"] in asm_names]
    asm_bytes = sum(row.get("code_size", row["target_size"]) for row in exact_asm
                    if row["scope"] == "main_core")
    overlay_asm = sum(row["target_size"] for row in exact_asm if row["scope"] != "main_core")
    build_root.mkdir(parents=True, exist_ok=True)
    (build_root / "build.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    if asm_names:
        print(f"Exact hand-written assembly (src/asm): {asm_bytes} main bytes, {overlay_asm} overlay bytes in "
              f"{sum(row['exact'] for row in rows if row['name'] in asm_names)}/{len(asm_names)} routines.")
    print(f"Exact C: {result['exact_main_code_bytes'] - asm_bytes} main bytes, "
          f"{result['exact_overlay_code_bytes'] - overlay_asm} overlay bytes in "
          f"{sum(row['exact'] for row in rows if row['name'] not in asm_names)}/"
          f"{len(rows) - len(asm_names)} routines.")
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
