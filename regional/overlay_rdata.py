"""PAL standalone compiler tables. Their bytes verify code, never count as code or data."""

import hashlib
import json
from pathlib import Path

from mips_align import references, words


HERE = Path(__file__).resolve().parent
# Switches live in the read-only prefix. Double switches are separately
# eight-byte aligned. iCardCheckError's US hash includes the last fill word.
LAYOUTS = {
    "MemCardAcceptCallback": ("MOVIE", 204, ()),
    "iMenuDoController": ("MENU", 60, ()),
    "iExecuteMain": ("MENU", 28, ()),
    "menu_01C34": ("MENU", 20, ()),
    "iExecuteOption": ("MENU", 40, ()),
    "iMenuSetController": ("MENU", 60, ()),
    "iMenuJoystickHandle": ("MENU", 76, (13,)),
    "menu_0852C": ("MENU", 32, ()),
    "iModifyMpOptions": ("TITLE", 24, ()),
    "title_071D8": ("TITLE", 36, ()),
    "title_0342C": ("TITLE", 364, ()),
    "title_03AB0": ("TITLE", 32, ()),
    "iCardCheckError": ("TITLE", 64, (7, 15)),
    "CollisionDetectorInitParams": ("INIT", 16, ()),
    "title_04198": ("TITLE", 20, ()),
}
# Offset from the initializer, linker symbol, expected null-terminated name.
NAMES = ((-56, "D_8014BF88", b"NEW.TIM"), (-48, "D_8014BF90", b"LOAD.TIM"),
         (-36, "D_8014BF9C", b"SEARCH.TIM"), (-24, "D_8014BFA8", b"ONEPLAY.TIM"),
         (-12, "D_8014BFB4", b"TWOPLAY.TIM"))
FIELDS = {"rdata_address", "rdata_file_offset", "rdata_size", "rdata_sha256", "us_rdata_address"}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def validate_layout(manifest, scope):
    """Pin each table to the declared module, before all code and disjoint from other tables."""
    us = json.loads((HERE.parent / "config/overlay_functions.json").read_text(encoding="utf-8"))
    originals = {r["name"]: r for r in us["functions"]}
    if any(row["name"] == "MemCardAcceptCallback" for row in manifest["functions"]):
        sdk = json.loads((HERE.parent / "config/movie_sdk_c.json").read_text(encoding="utf-8"))
        originals.update({r["name"]: r for r in sdk["functions"]})
    regions = {}
    for row in manifest["functions"]:
        name = row["name"]
        if name not in LAYOUTS:
            if row.get("scope", "main_core") != "main_core" and FIELDS.intersection(row):
                raise ValueError(f"Unexpected overlay table: {name}")
            continue
        module, size, _ = LAYOUTS[name]
        ov = scope["overlays"][module]
        if not FIELDS <= row.keys():
            raise ValueError(f"Missing overlay table fields: {name}")
        start = int(row["rdata_file_offset"], 16)
        code = int(row["target_file_offset"], 16)
        original = originals[name]
        if name == "menu_0852C" and row.get("regional_variant"):
            original = dict(original, source_path="regional/src/pal_menu.c")
            if start + size != int(ov["code_start"], 16):
                raise ValueError("Invalid MENU switch table boundary")
        if (row["scope"] != module.lower() + "_overlay"
                or row["target_file"] != ov["file"] or row["target_file_sha256"] != ov["file_sha256"]
                or any(row.get(k) != original.get(k) for k in ("size", "target_file", "source_path",
                                                              "compiler", "assembler_flags"))
                or row["us_rdata_address"] != original["rdata_address"]
                or row["rdata_size"] != size or start & 3
                or not 0 <= start < start + size <= int(ov["code_start"], 16)
                or not int(ov["code_start"], 16) <= code < code + row["size"] <= int(ov["code_end"], 16)
                or int(row["rdata_address"], 16) != int(row["address"], 16) - code + start):
            raise ValueError(f"Invalid standalone overlay table owner: {name}")
        occupied = regions.setdefault(module, [])
        if any(lo < start + size and start < hi for lo, hi in occupied):
            raise ValueError(f"Overlapping standalone overlay tables: {name}")
        occupied.append((start, start + size))


def validate_contents(row, data, retail=None):
    name = row["name"]
    _, size, zeros = LAYOUTS[name]
    start = int(row["rdata_file_offset"], 16)
    if (len(data) != size or sha(data) != row["rdata_sha256"]
            or (retail is not None and (sha(retail) != row["target_file_sha256"]
                                        or retail[start:start + size] != data))):
        raise ValueError(f"Overlay .rdata bytes differ: {name}")
    if name == "CollisionDetectorInitParams":
        if data != bytes(16):
            raise ValueError("Invalid collision detector zero vector")
    elif name == "title_04198":
        for ptr, (delta, symbol, text) in zip(words(data), NAMES, strict=True):
            pos = start + delta
            if (pos < 0 or ptr != int(row["rdata_address"], 16) + delta
                    or ptr != int(row["linker_symbols"][symbol], 16)
                    or (retail is not None and not retail.startswith(text + b"\0", pos))):
                raise ValueError("Invalid TITLE sprite name initializer")
    else:
        owner = int(row["address"], 16)
        for i, entry in enumerate(words(data)):
            if i in zeros:
                if entry:
                    raise ValueError(f"Nonzero switch separator: {name}")
            elif entry & 3 or not owner <= entry < owner + row["size"]:
                raise ValueError(f"Switch target outside owner: {name}")


def verify_link(row, path, retail=None):
    from elf32 import function_bytes, read_elf
    from match_shared import text_bytes
    name = row["name"]
    elf = read_elf(path)
    tables = [s for s in elf["sections"] if s["name"] == ".rdata"]
    functions = [s for s in elf["symbols"] if s["type"] == 2]
    address = int(row["address"], 16)
    size = row["size"]
    code = function_bytes(path, name)
    if (elf["type"] != 2 or len(functions) != 1 or functions[0]["name"] != name
            or functions[0]["value"] != address or functions[0]["size"] != size
            or len(code) != size or sha(code) != row["target_sha256"]
            or text_bytes(path) != code + bytes(-size % 16) or len(tables) != 1):
        raise ValueError(f"Overlay .rdata lacks its exact owner: {name}")
    table = tables[0]
    length = LAYOUTS[name][1]
    alignment = 4 if name == "title_04198" else 8
    if (table["type"] != 1 or table["flags"] & 7 != 2
            or table["address"] != int(row["rdata_address"], 16)
            or table["size"] != len(table["data"]) or table["data"][length:] != bytes(-length % alignment)):
        raise ValueError(f"Invalid standalone overlay .rdata section: {name}")
    validate_contents(row, table["data"][:length], retail)


def derive(row, us, pal, address, base, us_gp, gp, symbols):
    """Recover the prefix address from the owner's corresponding instruction references."""
    name = row["name"]
    if name not in LAYOUTS:
        return None, "overlay_rdata_unsupported"
    length = LAYOUTS[name][1]
    old = int(row["address"], 16)
    offset = int(row["target_file_offset"], 16)
    table = int(row["rdata_address"], 16)
    start = table - old + offset
    size = row["size"]
    source = us[start:start + length]
    if start < 0 or sha(source) != row["rdata_sha256"]:
        return None, "us_rdata_fingerprint_not_found"
    old_refs = references(words(us[offset:offset + size]), old, us_gp)
    new_offset = address - base
    refs = dict(references(words(pal[new_offset:new_offset + size]), address, gp))
    values = {refs[i] - (value - table) if i in refs else None
              for i, value in old_refs if table <= value < table + length}
    if len(values) != 1 or None in values:
        return None, "rdata_address_not_derived"
    new = values.pop()
    pos = new - base
    if pos < 0 or pos & 3 or pos + length > new_offset:
        return None, "rdata_address_not_derived"
    raw = pal[pos:pos + length]
    if name == "title_04198":
        for word, (delta, symbol, text) in zip(words(source), NAMES, strict=True):
            if word != table + delta or not us.startswith(text + b"\0", start + delta):
                return None, "us_title_names_differ"
            symbols[symbol] = f"0x{new + delta:08X}"
    elif [entry - old + address if entry else 0 for entry in words(source)] != words(raw):
        return None, "regional_table_targets_differ"
    fields = dict(rdata_address=f"0x{new:08X}", rdata_file_offset=f"0x{pos:X}", rdata_size=length,
                  us_rdata_address=row["rdata_address"], rdata_sha256=sha(raw))
    validate_contents(dict(row, **fields, address=f"0x{address:08X}", linker_symbols=symbols,
                           target_file_sha256=sha(pal)), raw, pal)
    return fields, None
