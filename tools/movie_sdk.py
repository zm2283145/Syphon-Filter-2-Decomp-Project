"""Link the retained US MOVIE PsyQ 4.4 allocations, without copying retail fields."""

import json
import os
from pathlib import Path
import re

from bootstrap_matching import ROOT, unit_dir
from bytematch import sha256
from elf32 import write_text_elf
import psyq_lib
from sdk_private import relocate

FILE = "BIN/MOVIE.OVL"
MANIFEST = "config/movie_sdk.json"
BASE = 0x80142150

# Archive, module, retail file offset, retained .text range, exports in order.
# The private patch payload predates the first public entry in PATCH.
RANGES = (
    ("LIBPRESS.LIB", "LIBPRESS", 0x13F0, 0x0, 0x34, "DecDCTReset"),
    ("LIBPRESS.LIB", "LIBPRESS", 0x1424, 0x158, 0x200, "DecDCTBufSize DecDCTin DecDCTout"),
    ("LIBPRESS.LIB", "LIBPRESS", 0x14CC, 0x29C, 0x690, "DecDCToutCallback"),
    ("LIBMCRD.LIB", "INIT", 0x18C0, 0x0, 0x30, "MemCardInit"),
    ("LIBMCRD.LIB", "LIBMCRD", 0x18F0, 0x0, 0xB0, "MemCardStart MemCardStop"),
    ("LIBMCRD.LIB", "LIBMCRD", 0x19A0, 0xB0, 0x118, "MemCardExist"),
    ("LIBMCRD.LIB", "LIBMCRD", 0x1D24, 0x418, 0x480, "MemCardAccept"),
    ("LIBMCRD.LIB", "LIBMCRD", 0x2034, 0x8F4, 0x118C, "MemCardReadData MemCardWriteData MemCardReadFile MemCardWriteFile"),
    ("LIBMCRD.LIB", "LIBMCRD", 0x2B28, 0x13EC, 0x151C, "MemCardCallback MemCardSync"),
    ("LIBMCRD.LIB", "LIBMCRD", 0x2DC8, 0x1988, 0x1B98, "MemCardUnformat"),
    ("LIBMCRD.LIB", "USERFUNC", 0x30B0, 0x0, 0x110, "UserFuncInit UserFuncOpen UserFuncExecute UserFuncComplete"),
    ("LIBMCRD.LIB", "BIOS", 0x31C0, 0x0, 0xA0, "funcEvSpIOE funcEvSpError funcEvSpTimeout funcEvSpNewcard funcEvSpIOEx funcEvSpErrorx funcEvSpTimeoutx funcEvSpNewcardx"),
    ("LIBMCRD.LIB", "BIOS", 0x3260, 0xD0, 0x2AC, "_card_start"),
    ("LIBMCRD.LIB", "BIOS", 0x343C, 0x2CC, 0x6B0, "_card_stop _clr_card_event _get_card_event _get_card_event_x _chk_card_event _chk_card_event_x"),
    ("LIBCARD.LIB", "C171", 0x3820, 0x0, 0x10, "_card_info"),
    ("LIBCARD.LIB", "CARD", 0x3830, 0x0, 0x40, "_card_clear"),
    ("LIBCARD.LIB", "C172", 0x3870, 0x0, 0x10, "_card_load"),
    ("LIBCARD.LIB", "A80", 0x4310, 0x0, 0x10, "_new_card"),
    ("LIBCARD.LIB", "A78", 0x4320, 0x0, 0x10, "_card_write"),
    ("LIBCARD.LIB", "A74", 0x4330, 0x0, 0x10, "InitCARD2"),
    ("LIBCARD.LIB", "PATCH", 0x4384, 0x0, 0x1D0, "private_prefix _patch_card _patch_card2 _copy_memcard_patch"),
    ("LIBCARD.LIB", "A75", 0x4560, 0x0, 0x10, "StartCARD2"),
    ("LIBCARD.LIB", "A79", 0x4570, 0x0, 0x10, "_card_read"),
)

# Section link anchors are file offsets, derived from the matched HI/LO
# references. They do not establish initialized data or BSS credit.
SECTIONS = {
    "LIBPRESS": {".data": 0x45E0, ".rdata": 0x30},
    "LIBMCRD": {".bss": 0x55F0, ".data": 0x5584, ".rdata": 0x80},
    "USERFUNC": {".bss": 0x5680, ".data": 0x55B0, ".rdata": 0x310},
    "BIOS": {".bss": 0x56D0},
    "PATCH": {".bss": 0x59D0},
}


def load(name):
    return json.loads((ROOT / name).read_text(encoding="utf-8"))


def validate(manifest, overlay):
    def fingerprint(value):
        return isinstance(value, str) and re.fullmatch("[a-f0-9]{64}", value)

    if (manifest["file"] != FILE or overlay["file"] != FILE or manifest["file_sha256"] != overlay["sha256"]
            or manifest["release"] != "Sony PsyQ Runtime Library 4.4"
            or manifest["load_address"] != f"0x{BASE:X}"
            or set(manifest["archives"]) != {r[0] for r in RANGES}
            or not all(map(fingerprint, manifest["archives"].values()))):
        raise ValueError("Invalid MOVIE SDK identity")
    rows = manifest["functions"]
    index = 0
    previous = int(overlay["code_start"], 16)
    for _, _, pos, lo, hi, exports in RANGES:
        if not previous <= pos < pos + hi - lo <= int(overlay["code_end"], 16):
            raise ValueError("MOVIE SDK allocations outside reviewed scope")
        cursor = pos
        for symbol in exports.split():
            if index >= len(rows):
                raise ValueError("Incomplete MOVIE SDK manifest")
            row = rows[index]
            if (row["symbol"] != symbol or int(row["offset"], 16) != cursor
                    or row["size"] <= 0 or row["size"] % 4
                    or not fingerprint(row["target_sha256"])):
                raise ValueError(f"Invalid MOVIE SDK export: {symbol}")
            cursor += row["size"]
            index += 1
        if cursor != pos + hi - lo:
            raise ValueError(f"Incorrect MOVIE SDK extent at {pos:#x}")
        previous = cursor
    if index != len(rows):
        raise ValueError("Unexpected MOVIE SDK entries")
    return rows


def entries(overlay):
    return [{"name": "MovieSDK_" + row["symbol"], "file": FILE,
             "offset": row["offset"], "size": row["size"], "sha256": row["target_sha256"],
             "source_path": MANIFEST, "manifest": MANIFEST, "sdk": True}
            for row in validate(load(MANIFEST), overlay)]


def text_address(module, offset):
    for _, name, pos, lo, hi, _ in RANGES:
        if name == module and lo <= offset < hi:
            return BASE + pos + offset - lo
    # The private callbacks following MemCardExist and MemCardAccept
    # begin at the pointers passed to UserFuncOpen. Do not credit either
    # callback from the public wrapper's match.
    if module == "LIBMCRD" and offset in (0x118, 0x480):
        return BASE + {0x118: 0x1A08, 0x480: 0x1D8C}[offset]
    # C replacements share only the export address with these SDK builds.
    # Interior references cannot use a fixed bias across differing bodies.
    if module == "LIBMCRD" and offset in (0x118C, 0x151C, 0x18CC):
        name = {0x118C: "MemCardGetDirentry", 0x151C: "MemCardCreateFile", 0x18CC: "MemCardFormat"}[offset]
        return BASE + C_EXTENTS[name][0]
    raise ValueError(f"Unmapped {module} .text reference {offset:#x}")


def link_range(obj, module, lo, hi, names):
    text, = (s for s in obj.sections.values() if s.name == ".text")
    bases = {s.id: BASE + SECTIONS[module][s.name] for s in obj.sections.values()
             if s.name in SECTIONS.get(module, {})}
    symbols = {i: names[name] for i, name in obj.xrefs.items() if name in names}
    for i, (name, section, offset) in obj.xdefs.items():
        if section == text.id and name in names:
            symbols[i] = text_address(module, offset)
            if symbols[i] != names[name]:
                raise ValueError(f"Inconsistent MOVIE SDK symbol: {name}")

    def remap(expr):
        # Dead stripping changes the bias between retained segments. Remap
        # each complete section-relative target, never a patched retail word.
        if expr == ("secbase", text.id):
            return ("const", text_address(module, 0))
        if expr[0] == ("op", 44) and expr[2] == ("secbase", text.id) and expr[1][0] == "const":
            return ("const", text_address(module, expr[1][1]))
        return expr

    patches = [(pos - lo, kind, remap(expr)) for pos, kind, expr in text.patches if lo <= pos < hi]
    return relocate(text.data[lo:hi], patches, bases, symbols)


def verify_data(modules, payload):
    """Additional proof only. All these bytes already have MOVIE data owners."""
    for archive, module, section, offset, length in (
            ("LIBPRESS.LIB", "LIBPRESS", ".rdata", 0x30, 0x50),
            ("LIBMCRD.LIB", "USERFUNC", ".rdata", 0x310, 0x20),
            ("LIBPRESS.LIB", "BUILD", ".data", 0x4730, 0xE10),
            ("LIBMCRD.LIB", "USERFUNC", ".data", 0x55B0, 0x10)):
        obj = modules[archive, module]
        source, = (s for s in obj.sections.values() if s.name == section)
        if source.patches or len(source.data) != length or source.data != payload[offset:offset + length]:
            raise ValueError(f"Unexpected MOVIE SDK {module} {section}")


def rebuild(payload, lib_dir=None, output=None):
    overlay, = (item for item in load("config/overlay_code_scope.json")["overlays"] if item["file"] == FILE)
    manifest = load(MANIFEST)
    rows = validate(manifest, overlay)
    if sha256(payload) != overlay["sha256"]:
        raise ValueError("Incorrect US MOVIE fingerprint")
    lib_dir = lib_dir or Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../sdk/4.4/psx/lib"))
    modules = {}
    for archive, digest in manifest["archives"].items():
        data = (lib_dir / archive).read_bytes()
        if sha256(data) != digest:
            raise ValueError(f"Unexpected PsyQ library: {archive}")
        for m in psyq_lib.parse_lib(data):
            if (archive, m.name) in modules:
                raise ValueError(f"Duplicate MOVIE SDK module: {archive}:{m.name}")
            modules[archive, m.name] = m.obj
    verify_data(modules, payload)
    names = {r["symbol"]: int(r["address"], 16) for r in load("config/sdk_functions.json")["functions"]}
    for r in load("config/sf2_functions.json")["functions"]:
        if r["name"] in ("ResetCallback", "DMACallback", "VSyncCallbacks"):
            names[r["name"]] = int(r["address"], 16)
    names.update({r["name"]: BASE + int(r["offset"], 16) for r in c_entries(overlay)})
    names.update({r["symbol"]: BASE + int(r["offset"], 16) for r in rows})
    linked = {}
    for archive, module, pos, lo, hi, exports in RANGES:
        obj = modules[archive, module]
        text, = (s for s in obj.sections.values() if s.name == ".text")
        labels = {off: name for name, sid, off in list(obj.xdefs.values()) + obj.locals
                  if sid == text.id and off is not None}
        if module == "PATCH":
            labels[0] = "private_prefix"
        if module == "LIBMCRD" and hi == 0x1B98:
            if text.data[hi:] != bytes(8) or text.data[hi-8:hi-4] != bytes.fromhex("0800e003"):
                raise ValueError("Unexpected MemCardUnformat alignment")
        elif module == "LIBMCRD" and hi in (0x118, 0x480):
            # Both wrappers load the private callback pointer at +0x20.
            callback = (("op", 44), ("const", hi), ("secbase", text.id))
            if (text.data[hi-8:hi] != bytes.fromhex("0800e00300000000")
                    or (lo + 0x20, 0x52, callback) not in text.patches
                    or (lo + 0x24, 0x54, callback) not in text.patches
                    or text_address(module, hi) != BASE + pos + hi - lo):
                raise ValueError("Unproven private LIBMCRD callback boundary")
        elif hi not in labels and hi != len(text.data):
            raise ValueError(f"Incomplete MOVIE SDK export in {module}")
        starts = sorted(k for k in labels if lo <= k < hi)
        if starts[0] != lo or [labels[k] for k in starts] != exports.split():
            raise ValueError(f"Unexpected MOVIE SDK labels in {module}")
        result = link_range(obj, module, lo, hi, names)
        for a, b in zip(starts, starts[1:] + [hi]):
            linked[labels[a]] = result[a - lo:b - lo]
    for row in rows:
        symbol = row["symbol"]
        start = int(row["offset"], 16)
        data = linked[symbol]
        target = payload[start:start + row["size"]]
        if len(data) != row["size"] or sha256(data) != row["target_sha256"] or data != target:
            raise ValueError(f"Incorrect MOVIE SDK allocation: {symbol}")
        if output is not None:
            name = "MovieSDK_" + symbol
            directory = output / unit_dir(name)
            directory.mkdir(parents=True, exist_ok=True)
            write_text_elf(directory / "target.elf", target, BASE + start, name)
            write_text_elf(directory / "base.elf", data, BASE + start, name)
    return linked


# Separate SDK C from game C and from byte-exact LIB object allocations.
# InitCARD and StartCARD differ from LIBCARD 4.4 even before relocation.
C_MANIFEST = "config/movie_sdk_c.json"
C_EXTENTS = {
    "MemCardExistCallback": (0x1A08, 0x1D24),
    "MemCardAcceptCallback": (0x1D8C, 0x2034),
    "MemCardGetDirentry": (0x28CC, 0x2B28),
    "MemCardCreateFile": (0x2C58, 0x2D54),
    "MemCardFormat": (0x2D54, 0x2DC8),
    "InitCARD": (0x2FD8, 0x3068),
    "StartCARD": (0x3068, 0x30B0),
    "_card_format2": (0x3880, 0x3C50),
    "_card_create2": (0x3C50, 0x4304),
}


def c_entries(overlay):
    manifest = load(C_MANIFEST)
    original = load("config/overlay_functions.json")
    if any(manifest[k] != original[k] for k in ("version", "target_executable_sha256")):
        raise ValueError("Wrong US MOVIE SDK C target")
    entries = []
    for row in manifest["functions"]:
        name = row["name"]
        if name not in C_EXTENTS:
            raise ValueError(f"Unreviewed MOVIE SDK C entry: {name}")
        lo, hi = C_EXTENTS[name]
        flags = {"MemCardExistCallback": ["--gas-reorder"],
                 "MemCardAcceptCallback": ["--gas-reorder"],
                 "MemCardGetDirentry": ["--gas-reorder"],
                 "_card_format2": ["--unaligned-load-delay"],
                 "_card_create2": ["--gas-indexed-loads"]}.get(name, [])
        if (row.get("scope") != "movie_overlay" or row["target_file"] != FILE
                or row["target_file_sha256"] != overlay["sha256"]
                or int(row["target_file_offset"], 16) != lo or row["size"] != hi - lo
                or int(row["address"], 16) != BASE + lo
                or not row["address_role"].startswith("inferred_runtime_address_from_static_evidence")
                or not re.fullmatch(r"src/sdk/movie_\w+\.c", row["source_path"])
                or row.get("assembler_flags") != flags
                or row.get("compiler") != ("gcc-2.7.2-cdk" if name == "MemCardFormat" else "gcc-2.8.1-psx")
                or not re.fullmatch("[a-f0-9]{64}", row["target_sha256"])
                or any(lo < p + end - start and p < hi for _, _, p, start, end, _ in RANGES)):
            raise ValueError(f"Invalid MOVIE SDK C owner: {name}")
        if name == "MemCardExistCallback":
            if (row.get("compiler_extra_flags") != ["-mno-split-addresses"]
                    or row["source_path"] != "src/sdk/movie_exist.c"
                    or row.get("unowned_alignment_pad", {}).get("bytes") != 4):
                raise ValueError("Incorrect MOVIE existence callback variant")
        if name == "MemCardAcceptCallback":
            if (row.get("compiler_extra_flags") != ["-mno-split-addresses"]
                    or row["source_path"] != "src/sdk/movie_accept.c"
                    or row.get("unowned_alignment_pad", {}).get("bytes") != 8
                    or row.get("rdata_address") != "0x80142200"
                    or row.get("rdata_sha256") !=
                    "4aa803d85e183834ebc07a3e5bd7d8e9979fa2cf30bf0ffacecb7465cc571dab"):
                raise ValueError("Incorrect MOVIE acceptance callback or switch table")
        if name == "MemCardGetDirentry":
            if (row.get("compiler_extra_flags") or row["source_path"] != "src/sdk/movie_getdirentry.c"
                    or row.get("unowned_alignment_pad", {}).get("bytes") != 4
                    or row["linker_symbols"].get("mcChannel") != "0x80147780"
                    or row["linker_symbols"].get("mcState") != "0x80147770"):
                raise ValueError("Incorrect MOVIE directory compiler variant")
        if name == "_card_create2":
            if (row.get("compiler_extra_flags") != ["-mno-split-addresses"]
                    or row["source_path"] != "src/sdk/movie_card_create.c"
                    or row.get("unowned_alignment_pad", {}).get("bytes") != 12):
                raise ValueError("Incorrect MOVIE creation compiler variant")
        if name == "_card_format2":
            if (row.get("compiler_extra_flags") != ["-mno-split-addresses"]
                    or row["source_path"] != "src/sdk/movie_card_format.c"):
                raise ValueError("Incorrect MOVIE format compiler variant")
        if name in ("MemCardCreateFile", "MemCardFormat"):
            if row.get("compiler_extra_flags") or row["source_path"] != "src/sdk/movie_libmcrd.c":
                raise ValueError(f"Incorrect MOVIE LIBMCRD compiler variant: {name}")
        if name in ("InitCARD", "StartCARD"):
            flags = ["-fno-schedule-insns2"] if name == "StartCARD" else []
            if (row["compiler"] != "gcc-2.8.1-psx" or row.get("compiler_extra_flags", []) != flags
                    or row["source_path"] != "src/sdk/movie_card_init.c"):
                raise ValueError(f"Incorrect MOVIE card compiler variant: {name}")
        entries.append({"name": name, "file": FILE, "offset": row["target_file_offset"],
                        "size": row["size"], "sha256": row["target_sha256"],
                        "source_path": row["source_path"], "manifest": C_MANIFEST, "sdk": True})
    if [r["name"] for r in entries] != list(C_EXTENTS):
        raise ValueError("Incomplete MOVIE SDK C manifest")
    return entries


# The hand-written BIOS helper is absent from the supplied LIBCARD archives.
# Its return delay slot ends exactly where PATCH's private payload begins.
ASM_MANIFEST = "config/movie_sdk_asm.json"


def validate_asm_owner(row, overlay):
    lo, hi = 0x4340, 0x4384
    address = BASE + lo
    flush, = (f for f in load("config/sdk_functions.json")["functions"] if f["name"] == "FlushCache")
    saved = BASE + SECTIONS["PATCH"][".bss"]
    init, = (f for f in load(C_MANIFEST)["functions"] if f["name"] == "InitCARD")
    if (row.get("name") != "_patch_card_info" or row.get("scope") != "movie_overlay"
            or overlay["file"] != FILE or row.get("target_file") != FILE
            or row.get("target_file_sha256") != overlay["sha256"]
            or row.get("source_path") != "src/asm/movie_patch_card_info.s"
            or row.get("target_file_offset") != f"0x{lo:X}" or row.get("size") != hi - lo
            or row.get("address") != f"0x{address:X}"
            or init["linker_symbols"]["_patch_card_info"] != row["address"]
            or not row.get("address_role", "").startswith("inferred_runtime_address_from_static_evidence")
            or not re.fullmatch("[a-f0-9]{64}", row.get("target_sha256", ""))
            or row.get("hand_written_assembly") is not True
            or len(row.get("hand_written_evidence", "").strip()) < 40
            or row.get("linker_symbols") != {"cardPatchReturn": f"0x{saved:X}", "FlushCache": flush["address"]}
            or any(k in row for k in ("compiler", "compiler_extra_flags", "assembler_flags",
                                      "unowned_alignment_pad", "rdata_address", "absolute_symbols"))
            or any(lo < pos + end - start and pos < hi for _, _, pos, start, end, _ in RANGES)
            or any(lo < end and start < hi for start, end in C_EXTENTS.values())):
        raise ValueError("Incorrect MOVIE BIOS assembly owner")


def asm_entries(overlay):
    manifest = load(ASM_MANIFEST)
    original = load("config/overlay_functions.json")
    if any(manifest[k] != original[k] for k in ("version", "target_executable_sha256")):
        raise ValueError("Wrong US MOVIE assembly target")
    row, = manifest["functions"]
    validate_asm_owner(row, overlay)
    return [{"name": row["name"], "file": FILE, "offset": row["target_file_offset"],
             "size": row["size"], "sha256": row["target_sha256"],
             "source_path": row["source_path"], "manifest": ASM_MANIFEST, "sdk": True}]
