#!/usr/bin/env python3
"""Verify the evidence for the currently scoped SF2 retail overlay data.

This checks extracted inputs and candidate section boundaries without treating
prototype identity, zero-filled BSS, or unknown regions as matched decomp data.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_verified(root: Path, relative: str, expected_hash: str, expected_size: int | None = None) -> bytes:
    path = root / relative
    data = path.read_bytes()
    if expected_size is not None and len(data) != expected_size:
        raise ValueError(f"{relative}: size {len(data)}, expected {expected_size}")
    actual_hash = sha256(data)
    if actual_hash != expected_hash:
        raise ValueError(f"{relative}: SHA256 {actual_hash}, expected {expected_hash}")
    return data


def verify_relocated_title_modes(section: dict, region: bytes, prototype: bytes, map_bytes: bytes) -> None:
    """Check an aligned mode descriptor table across changed code addresses."""
    names = {int(address, 16): name for address, name in re.findall(
        r"^\s*([0-9A-F]{8}) ([A-Za-z_][A-Za-z_0-9]*)\s*$",
        map_bytes.decode("ascii"), flags=re.MULTILINE)}
    mapped_start, mapped_end = 0x80157D54, 0x80157F34
    if (names.get(mapped_start) != "mModes" or names.get(mapped_end) != "mMpScorePtr"
            or section["prototype_start"] != mapped_start - 0x8014CEC0
            or section["prototype_end"] != mapped_end - 0x8014CEC0
            or section["start"] != 0xB2A4 or section["end"] != 0xB484):
        raise ValueError("TITLE mModes MAP or retail table boundaries changed")
    old_region = prototype[section["prototype_start"]:section["prototype_end"]]
    if len(region) != 0x1E0 or len(old_region) != len(region):
        raise ValueError("TITLE mModes must contain 120 aligned words")
    equal_words = named_code_pairs = other_pointer_pairs = 0
    for position in range(0, len(region), 4):
        old = int.from_bytes(old_region[position:position + 4], "little")
        new = int.from_bytes(region[position:position + 4], "little")
        if old == new:
            equal_words += 1
        elif (0x8014D6C0 <= old < 0x801576D0 and old in names
              and 0x7A0 <= new - 0x8014B950 < 0xAC08):
            named_code_pairs += 1
        elif 0x80010000 <= old < 0x80200000 and 0x80010000 <= new < 0x80200000:
            other_pointer_pairs += 1
    if (equal_words, named_code_pairs, other_pointer_pairs) != (65, 46, 8):
        raise ValueError("TITLE mModes value/pointer alignment changed")


def verify_title_small_table(section: dict, region: bytes, prototype: bytes,
                             map_bytes: bytes) -> None:
    """Corroborate three source-built TITLE subranges with the January MAP."""
    names: dict[int, set[str]] = {}
    for address, symbol in re.findall(
            r"^\s*([0-9A-F]{8}) ([A-Za-z_][A-Za-z_0-9]*)\s*$",
            map_bytes.decode("ascii"), flags=re.MULTILINE):
        names.setdefault(int(address, 16), set()).add(symbol)
    name = section["name"]
    old = prototype[section["prototype_start"]:section["prototype_end"]]
    if len(old) != len(region) and name != "mTitleCheatKeys":
        raise ValueError(f"TITLE {name}: prototype/retail size differs")
    if name == "mFilenameArray":
        if (section["start"], section["end"], section["prototype_start"],
                section["prototype_end"]) != (0xAD6C, 0xADA8, 0xA95C, 0xA998):
            raise ValueError("TITLE filename pointer bounds changed")
        if not all(symbol in names.get(address, set()) for address, symbol in (
                (0x8015781C, "mFilenameArray"), (0x80157858, "mFileHeader"),
                (0x80158250, "mFileList"))):
            raise ValueError("TITLE filename pointer MAP owner changed")
        for index in range(15):
            at = index * 4
            if (int.from_bytes(old[at:at + 4], "little") != 0x80158250 + index * 40
                    or int.from_bytes(region[at:at + 4], "little") != 0x80157118 + index * 40):
                raise ValueError("TITLE filename pointer stride changed")
    elif name == "mTitleMpMode_mMpPositions":
        if (section["start"], section["end"], section["prototype_start"],
                section["prototype_end"]) != (0xB6B0, 0xB6D4, 0xB280, 0xB2A4):
            raise ValueError("TITLE multiplayer table bounds changed")
        if not all(symbol in names.get(address, set()) for address, symbol in (
                (0x80158140, "mTitleMpMode"), (0x8015815C, "mMpPositions"),
                (0x80158164, "mMpModes"))):
            raise ValueError("TITLE multiplayer table MAP owners changed")
        if region != old:
            raise ValueError("TITLE multiplayer table differs from mapped prototype")
    elif name == "mTitleCheatKeys":
        if (section["start"], section["end"], section["prototype_start"],
                section["prototype_end"]) != (0xB794, 0xB7C4, 0xB364, 0xB390):
            raise ValueError("TITLE cheat-key table bounds changed")
        if not all(symbol in names.get(address, set()) for address, symbol in (
                (0x80158224, "mTitleCheatKeys"), (0x80158250, "mFileList"))):
            raise ValueError("TITLE cheat-key table MAP owner changed")
        if len(region) != 48 or len(old) != 44 or old[4:12] != region[8:16] or old[12:40] != region[20:48]:
            raise ValueError("TITLE cheat-key table retained fields differ from prototype")
    else:
        raise ValueError(f"Unknown TITLE small table: {name}")



def map_symbol_addresses(map_bytes: bytes) -> dict[int, set[str]]:
    names: dict[int, set[str]] = {}
    for address, symbol in re.findall(
            r"^\s*([0-9A-F]{8}) ([A-Za-z_][A-Za-z_0-9]*)\s*$",
            map_bytes.decode("ascii"), flags=re.MULTILINE):
        names.setdefault(int(address, 16), set()).add(symbol)
    return names


def verify_movie_globals(section: dict, region: bytes, prototype: bytes,
                         map_bytes: bytes, manifest: dict) -> None:
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0x4580, 0x45D4, 0x45D0, 0x4624):
        raise ValueError("MOVIE globals bounds changed")
    if region != prototype[0x45D0:0x4624]:
        raise ValueError("MOVIE globals differ from January mapped data")
    names = map_symbol_addresses(map_bytes)
    if ("_movie_data_org" not in names.get(0x80147C90, set())
            or len(manifest["symbols"]) != 24):
        raise ValueError("MOVIE globals MAP or manifest changed")
    for name, address in manifest["symbols"].items():
        retail_address = int(address, 16)
        if (not 0x801466D0 <= retail_address < 0x80146724
                or name not in names.get(retail_address + 0x15C0, set())):
            raise ValueError(f"MOVIE global MAP alignment changed: {name}")


def verify_title_mp_modes(section: dict, region: bytes, prototype: bytes,
                          map_bytes: bytes, manifest: dict) -> None:
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0xB6D4, 0xB794, 0xB2A4, 0xB364):
        raise ValueError("TITLE mMpModes bounds changed")
    old = prototype[0xB2A4:0xB364]
    if len(region) != 192 or len(old) != 192:
        raise ValueError("TITLE mMpModes must contain six 32-byte records")
    names = map_symbol_addresses(map_bytes)
    if ("mMpModes" not in names.get(0x80158164, set())
            or "mTitleCheatKeys" not in names.get(0x80158224, set())):
        raise ValueError("TITLE mMpModes MAP owner changed")
    expected = (
        (3, "mMpMainEntries", "iExecuteMpMain", "iChangeMpMain",
         "iModifyMpMain", "iSetupMpMain", "iInitializeMpMain", "iLeaveMpMain"),
        (7, "mMpOptionsEntries", "iExecuteMpOptions", "iChangeMpOptions",
         "iModifyMpOptions", "iSetupMpOptions", "iInitializeMpOptions", "iLeaveMpOptions"),
        (6, "mMpPlayerEntries", "iExecuteMpPlayer", "iChangeMpPlayer",
         "iModifyMpPlayer", "iSetupMpPlayer", "iInitializeMpPlayer", "iLeaveMpPlayer"),
        (6, ("mMpPlayerEntries", 72), "iExecuteMpPlayer", "iChangeMpPlayer",
         "iModifyMpPlayer", "iSetupMpPlayer", "iInitializeMpPlayer", "iLeaveMpPlayer"),
        (9, "mMpControllerEntries", "iExecuteMpControl", "iChangeMpControl",
         "iModifyMpController", None, "iInitializeMpControl", None),
        (9, ("mMpControllerEntries", 108), "iExecuteMpControl", "iChangeMpControl",
         "iModifyMpController", None, "iInitializeMpControl", None),
    )
    symbols = manifest["external_symbols"]
    for row_index, fields in enumerate(expected):
        for column, item in enumerate(fields):
            offset = (row_index * 8 + column) * 4
            prior = int.from_bytes(old[offset:offset + 4], "little")
            retail = int.from_bytes(region[offset:offset + 4], "little")
            if isinstance(item, int) or item is None:
                value = 0 if item is None else item
                if (prior, retail) != (value, value):
                    raise ValueError("TITLE mMpModes count/null slot changed")
                continue
            symbol, delta = item if isinstance(item, tuple) else (item, 0)
            if symbol not in symbols:
                raise ValueError(f"Missing TITLE mMpModes symbol: {symbol}")
            if (symbol not in names.get(prior - delta, set())
                    or retail != int(symbols[symbol], 16) + delta):
                raise ValueError(f"TITLE mMpModes pointer changed: {symbol}")


def verify_title_entry_table(section: dict, region: bytes, prototype: bytes,
                             map_bytes: bytes, manifest: dict) -> None:
    """Check named MP entry owners and relocated typed pointer fields."""
    specs = {
        "mMpMainEntries": (0xB4AC, 0xB4D0, 0xB07C, 0xB0A0,
                           0x80157F3C, "mMpSfxPtr"),
        "mMpOptionsEntries": (0xB4DC, 0xB530, 0xB0AC, 0xB100,
                              0x80157F6C, "mMpPlayerHandicapPtr"),
        "mMpPlayerEntries": (0xB538, 0xB5C8, 0xB108, 0xB198,
                             0x80157FC8, "mMpControllerEntries"),
        "mMpControllerEntries": (0xB5C8, 0xB6A0, 0xB198, 0xB270,
                                 0x80158058, "controllerAssignments"),
        "controllerAssignments": (0xB6A0, 0xB6B0, 0xB270, 0xB280,
                                  0x80158130, "mTitleMpMode"),
    }
    name = section["name"]
    start, end, old_start, old_end, old_address, next_name = specs[name]
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (start, end, old_start, old_end):
        raise ValueError(f"TITLE {name} boundaries changed")
    names = map_symbol_addresses(map_bytes)
    if (name not in names.get(old_address, set())
            or next_name not in names.get(old_address + end - start, set())):
        raise ValueError(f"TITLE {name} MAP owner/extent changed")
    if manifest["symbols"] != {name: f"0x{0x8014B950 + start:08X}"}:
        raise ValueError(f"TITLE {name} retail symbol moved")
    old = prototype[old_start:old_end]
    if len(old) != len(region):
        raise ValueError(f"TITLE {name} prototype/retail size differs")
    if name == "controllerAssignments":
        if old != region or region != b"\xFF" * 16:
            raise ValueError("TITLE controller assignments changed")
        return
    old_bases = {
        "mStrings": (0x801597A8, 0x140),
        "mMpMainHStrings": (0x80159758, 0x50),
        "mMpPlayerHStrings": (0x801596A8, 0xB0),
        "mMpScorePtr": (0x80157F34, 4),
        "mMpSfxPtr": (0x80157F60, 4),
        "mMpMusicPtr": (0x80157F64, 4),
        "mMpVoicePtr": (0x80157F68, 4),
        "mMpPlayerHandicapPtr": (0x80157FC0, 8),
    }
    for symbol, (address, _) in old_bases.items():
        if symbol in manifest["external_symbols"] and symbol not in names.get(address, set()):
            raise ValueError(f"TITLE {name} external MAP symbol moved: {symbol}")
    for offset in range(0, len(region), 12):
        if old[offset:offset + 4] != region[offset:offset + 4]:
            raise ValueError(f"TITLE {name} record value changed")
        for field in (4, 8):
            prior = int.from_bytes(old[offset + field:offset + field + 4], "little")
            retail = int.from_bytes(region[offset + field:offset + field + 4], "little")
            matches = []
            for symbol, value in manifest["external_symbols"].items():
                old_base, limit = old_bases[symbol]
                delta = prior - old_base
                if 0 <= delta < limit and retail == int(value, 16) + delta:
                    matches.append(symbol)
            if len(matches) != 1:
                raise ValueError(f"TITLE {name} pointer relocation changed")


def verify_title_pointer_group(section: dict, region: bytes, prototype: bytes,
                               map_bytes: bytes, manifest: dict) -> None:
    """Check mapped pointer owners and their relocated BSS targets."""
    specs = {
        "mMpScorePtr_mMpTimePtr": (0xB4A4, 0xB4AC, 0xB074, 0xB07C,
            ("mMpScorePtr", "mMpTimePtr"),
            (("mMpScoreString", 0), ("mMpTimeString", 0))),
        "mMpVolumePtrs": (0xB4D0, 0xB4DC, 0xB0A0, 0xB0AC,
            ("mMpSfxPtr", "mMpMusicPtr", "mMpVoicePtr"),
            (("mMpSfxString", 0), ("mMpMusicString", 0), ("mMpVoiceString", 0))),
        "mMpPlayerHandicapPtr": (0xB530, 0xB538, 0xB100, 0xB108,
            ("mMpPlayerHandicapPtr",),
            (("mMpPlayerHandicapString", 0), ("mMpPlayerHandicapString", 20))),
    }
    name = section["name"]
    start, end, old_start, old_end, owners, targets = specs[name]
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (start, end, old_start, old_end):
        raise ValueError(f"TITLE {name} boundaries changed")
    names = map_symbol_addresses(map_bytes)
    old_owner_base = 0x8014CEC0 + old_start
    retail_owner_base = 0x8014B950 + start
    if len(owners) != len(manifest["symbols"]):
        raise ValueError(f"TITLE {name} owner count changed")
    for index, symbol in enumerate(owners):
        if (symbol not in names.get(old_owner_base + index * 4, set())
                or manifest["symbols"].get(symbol) != f"0x{retail_owner_base + index * 4:08X}"):
            raise ValueError(f"TITLE {name} owner moved: {symbol}")
    old = prototype[old_start:old_end]
    if len(old) != len(region) or len(region) != len(targets) * 4:
        raise ValueError(f"TITLE {name} pointer group length changed")
    for index, (symbol, delta) in enumerate(targets):
        old_target = int.from_bytes(old[index * 4:index * 4 + 4], "little") - delta
        retail_target = int.from_bytes(region[index * 4:index * 4 + 4], "little") - delta
        if (symbol not in names.get(old_target, set())
                or manifest["external_symbols"].get(symbol) != f"0x{retail_target:08X}"):
            raise ValueError(f"TITLE {name} target changed: {symbol}")


def verify_title_mp_model_filenames(section: dict, region: bytes, prototype: bytes,
                                    map_bytes: bytes, retail: bytes, manifest: dict) -> None:
    """Check all 28 mapped pointers against their actual model filenames."""
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0xAC0C, 0xAC7C, 0xA814, 0xA884):
        raise ValueError("TITLE model filename table boundaries changed")
    names = map_symbol_addresses(map_bytes)
    if ("mMpModelFilenames" not in names.get(0x801576D4, set())
            or "mMpArenaNames" not in names.get(0x80157744, set())):
        raise ValueError("TITLE model filename MAP owner or extent changed")
    if (manifest["symbols"] != {"mMpModelFilenames": "0x8015655C"}
            or len(manifest["external_symbols"]) != 28):
        raise ValueError("TITLE model filename linker symbols changed")
    old = prototype[0xA814:0xA884]
    if len(old) != 112 or len(region) != 112:
        raise ValueError("TITLE model filename pointer count changed")
    seen = set()
    for index in range(28):
        old_address = int.from_bytes(old[index * 4:index * 4 + 4], "little")
        new_address = int.from_bytes(region[index * 4:index * 4 + 4], "little")
        old_offset, new_offset = old_address - 0x8014CEC0, new_address - 0x8014B950
        if not (0x28 <= new_offset <= 0xF0 and old_offset == new_offset + 12):
            raise ValueError("TITLE model filename rdata pointer moved unexpectedly")
        old_name = prototype[old_offset:prototype.index(0, old_offset)]
        new_name = retail[new_offset:retail.index(0, new_offset)]
        symbol = f"mMpModelFile_{new_name.decode('ascii')}"
        if (old_name != new_name or symbol in seen
                or manifest["external_symbols"].get(symbol) != f"0x{new_address:08X}"):
            raise ValueError("TITLE model filename string identity changed")
        seen.add(symbol)


def verify_title_card_errors_pointer(section: dict, region: bytes, prototype: bytes,
                                     map_bytes: bytes, manifest: dict) -> None:
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0xAC08, 0xAC0C, 0xA810, 0xA814):
        raise ValueError("TITLE card error pointer bounds changed")
    names = map_symbol_addresses(map_bytes)
    if ("mCardErrors" not in names.get(0x801576D0, set())
            or "mMpModelFilenames" not in names.get(0x801576D4, set())
            or int.from_bytes(prototype[0xA810:0xA814], "little") != 0x801598EC
            or int.from_bytes(region, "little") != 0x801587B4
            or manifest["external_symbols"] != {"mCardErrorArray": "0x801587B4"}):
        raise ValueError("TITLE card error pointer MAP or relocation changed")


def verify_title_mp_setup_globals(section: dict, region: bytes, prototype: bytes,
                                  map_bytes: bytes, manifest: dict) -> None:
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0xAC7C, 0xAC94, 0xA884, 0xA89C):
        raise ValueError("TITLE MP setup global bounds changed")
    names = map_symbol_addresses(map_bytes)
    symbols = ("mMpArenaNames", "mMpModelNames", "mMpArenasLoaded",
               "mMpArenasUnlocked", "mMpPlayersLoaded", "mMpPlayersUnlocked")
    if (any(symbol not in names.get(0x80157744 + index * 4, set())
            for index, symbol in enumerate(symbols))
            or "mTitleModeMovies" not in names.get(0x8015775C, set())):
        raise ValueError("TITLE MP setup global MAP owners changed")
    old = prototype[0xA884:0xA89C]
    if (len(old) != 24 or len(region) != 24
            or [int.from_bytes(old[i:i + 4], "little") for i in (0, 4)]
               != [0x80139BD0, 0x801597D8]
            or [int.from_bytes(region[i:i + 4], "little") for i in (0, 4)]
               != [0x80138630, 0x801586A0]
            or old[8:] != b"\x00" * 16 or region[8:] != b"\x00" * 16
            or manifest["external_symbols"] != {
                "mMpArenaNamesSource": "0x80138630",
                "mMpModelNamesSource": "0x801586A0"}):
        raise ValueError("TITLE MP setup global pointer or counter changed")


def verify_title_filename_letter_pointers(section: dict, region: bytes,
                                          prototype: bytes, map_bytes: bytes) -> None:
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0xB1A8, 0xB1C8, 0xAD98, 0xADB8):
        raise ValueError("TITLE filename letter pointer bounds changed")
    names = map_symbol_addresses(map_bytes)
    if ("mFilenameLettersPointers" not in names.get(0x80157C58, set())
            or "mQueryString" not in names.get(0x80157C78, set())
            or "mFilenameLetters" not in names.get(0x80159410, set())):
        raise ValueError("TITLE filename letter pointer MAP owner changed")
    old = prototype[0xAD98:0xADB8]
    if len(old) != 32 or len(region) != 32:
        raise ValueError("TITLE filename letter pointer count changed")
    for index in range(8):
        prior = int.from_bytes(old[index * 4:index * 4 + 4], "little")
        current = int.from_bytes(region[index * 4:index * 4 + 4], "little")
        if (prior, current) != (0x80159410 + index * 4, 0x801582D8 + index * 4):
            raise ValueError("TITLE filename letter pointer stride changed")


def verify_title_query_namer_state(section: dict, region: bytes, prototype: bytes,
                                   map_bytes: bytes, manifest: dict) -> None:
    if (section["start"], section["end"], section["prototype_start"],
            section["prototype_end"]) != (0xB1C8, 0xB2A4, 0xADB8, 0xAE94):
        raise ValueError("TITLE query/namer state bounds changed")
    names = map_symbol_addresses(map_bytes)
    for symbol, retail_address in manifest["symbols"].items():
        old_address = 0x8014CEC0 + int(retail_address, 16) - 0x8014B950 - 0x410
        if symbol not in names.get(old_address, set()):
            raise ValueError(f"TITLE query/namer MAP owner changed: {symbol}")
    if "mModes" not in names.get(0x80157D54, set()):
        raise ValueError("TITLE query/namer MAP end changed")
    old = prototype[0xADB8:0xAE94]
    expected_changes = {
        0x08: (0x80157C78, 0x80156B18),
        0x28: (0x80159920, 0x801587E8),
        0x40: (0x80159948, 0x80158810),
        0x4C: (0x80157C58, 0x80156AF8),
        0xC4: (14, 15),
    }
    if len(old) != 220 or len(region) != 220:
        raise ValueError("TITLE query/namer state length changed")
    for offset in range(0, 220, 4):
        prior = int.from_bytes(old[offset:offset + 4], "little")
        current = int.from_bytes(region[offset:offset + 4], "little")
        if (prior, current) != expected_changes.get(offset, (prior, prior)):
            raise ValueError(f"TITLE query/namer word changed at {offset:#x}")


def verify_title_storage(data: bytes) -> None:
    """Check the retail directory-call destination, count, record stride and next counter."""
    # +3CF8 forms s0 = mFileList. The call consumes a2 = s0 and stack argument 15.
    instructions = {0x3CB8: 0x3C018015, 0x3CBC: 0xA0207370, 0x3CF4: 0x2402000F,
                    0x3CF8: 0x3C108015, 0x3CFC: 0x26107118, 0x3D00: 0x02003021,
                    0x3D10: 0x0C051287, 0x3D14: 0xAFA20014, 0x3E18: 0x26520028,
                    0x3E48: 0x26100028}
    if (len(data) != 0xCF28 or any(data[0xB7C4:])
            or any(int.from_bytes(data[i:i + 4], "little") != w for i, w in instructions.items())
            or int.from_bytes(data[0xAD6C:0xAD70], "little") != 0x80157118):
        raise ValueError("TITLE mFileList directory buffer evidence changed")


def verify(root: Path, scope: dict) -> dict:
    retail: dict[str, bytes] = {}
    for disc in scope["retail_discs"]:
        for filename, metadata in scope["retail_files"].items():
            relative = f"{disc}/{filename}"
            data = load_verified(root, relative, metadata["sha256"], metadata["size"])
            prior = retail.setdefault(filename, data)
            if data != prior:
                raise ValueError(f"{relative}: differs from the other retail disc")

    references: dict[str, bytes] = {}
    for key, metadata in scope["prototype_references"].items():
        references[key] = load_verified(root, metadata["path"], metadata["sha256"], metadata.get("size"))

    for key in ("dec_21_1999_disc1_map", "jan_2000_map"):
        map_text = references[key].decode("ascii")
        names = map_symbol_addresses(references[key])
        if not any({"mFileList", "_title_bss_obj", "_title_data_objend"} <= labels
                   for labels in names.values()):
            raise ValueError(f"{key}: TITLE mFileList no longer starts BSS")
        for section, expected_length in (("data", 0x1040), ("bss", 0x430)):
            pattern = rf"^\s*[0-9A-F]{{8}}\s+[0-9A-F]{{8}}\s+([0-9A-F]{{8}})\s+.*\bmovie\.{section}\s*$"
            matches = re.findall(pattern, map_text, flags=re.MULTILINE)
            if matches != [f"{expected_length:08X}"]:
                raise ValueError(f"{key}: unexpected movie.{section} MAP length {matches}")

    confirmed_bytes = 0
    occupied: dict[str, list[tuple[int, int]]] = {}
    for section in scope["confirmed_data"]:
        data = retail[section["file"]]
        start, end = section["start"], section["end"]
        if not (0 <= start < end <= len(data)):
            raise ValueError(f"{section['file']}: invalid data range [{start}, {end})")
        intervals = occupied.setdefault(section["file"], [])
        if any(max(start, prior_start) < min(end, prior_end)
               for prior_start, prior_end in intervals):
            raise ValueError(f"{section['file']}: confirmed data ranges overlap")
        intervals.append((start, end))
        region = data[start:end]
        if sha256(region) != section["sha256"]:
            raise ValueError(f"{section['file']}: data region SHA256 mismatch")
        validation = section.get("validation", "exact_prototype")
        if validation == "source_rebuilt_title_entry_table":
            prototype = references[section["prototype_file"]]
            manifest_name = {
                "mMpMainEntries": "title_mp_main_entries_data",
                "mMpOptionsEntries": "title_mp_options_entries_data",
                "mMpPlayerEntries": "title_mp_player_entries_data",
                "mMpControllerEntries": "title_mp_controller_entries_data",
                "controllerAssignments": "title_controller_assignments_data",
            }[section["name"]]
            manifest = json.loads((root / "config" / f"{manifest_name}.json").read_text())
            verify_title_entry_table(section, region, prototype, references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_title_mp_model_filenames":
            prototype = references[section["prototype_file"]]
            manifest = json.loads((root / "config/title_mp_model_filenames_data.json").read_text())
            verify_title_mp_model_filenames(section, region, prototype,
                                            references["jan_2000_map"], data, manifest)
        elif validation == "source_rebuilt_title_card_errors_pointer":
            prototype = references[section["prototype_file"]]
            manifest = json.loads((root / "config/title_card_errors_pointer_data.json").read_text())
            verify_title_card_errors_pointer(section, region, prototype,
                                             references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_title_mp_setup_globals":
            prototype = references[section["prototype_file"]]
            manifest = json.loads((root / "config/title_mp_setup_globals_data.json").read_text())
            verify_title_mp_setup_globals(section, region, prototype,
                                          references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_title_filename_letter_pointers":
            prototype = references[section["prototype_file"]]
            verify_title_filename_letter_pointers(section, region, prototype,
                                                  references["jan_2000_map"])
        elif validation == "source_rebuilt_title_query_namer_state":
            prototype = references[section["prototype_file"]]
            manifest = json.loads((root / "config/title_query_namer_state_data.json").read_text())
            verify_title_query_namer_state(section, region, prototype,
                                           references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_title_pointer_group":
            prototype = references[section["prototype_file"]]
            manifest_name = {
                "mMpScorePtr_mMpTimePtr": "title_mp_score_time_ptrs_data",
                "mMpVolumePtrs": "title_mp_volume_ptrs_data",
                "mMpPlayerHandicapPtr": "title_mp_handicap_ptrs_data",
            }[section["name"]]
            manifest = json.loads((root / "config" / f"{manifest_name}.json").read_text())
            verify_title_pointer_group(section, region, prototype, references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_movie_globals":
            prototype = references[section["prototype_file"]]
            manifest = json.loads((root / "config/movie_data_globals.json").read_text())
            verify_movie_globals(section, region, prototype, references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_title_mp_modes":
            prototype = references[section["prototype_file"]]
            manifest = json.loads((root / "config/title_mp_modes_data.json").read_text())
            verify_title_mp_modes(section, region, prototype, references["jan_2000_map"], manifest)
        elif validation == "source_rebuilt_title_movies":
            if section.get("name") != "mTitleModeMovies" or len(region) != 216:
                raise ValueError("TITLE movie descriptor range changed")
        elif validation in {"source_rebuilt_title_filename_array",
                            "source_rebuilt_title_mp_mode",
                            "source_rebuilt_title_cheat_keys"}:
            prototype = references[section["prototype_file"]]
            verify_title_small_table(section, region, prototype, references["jan_2000_map"])
        elif validation == "exact_prototype":
            prototype = references[section["prototype_file"]]
            p_start, p_end = section["prototype_start"], section["prototype_end"]
            if region != prototype[p_start:p_end]:
                raise ValueError(f"{section['file']}: prototype data comparison failed")
        elif validation == "relocated_title_mode_table":
            prototype = references[section["prototype_file"]]
            verify_relocated_title_modes(section, region, prototype, references["jan_2000_map"])
        else:
            raise ValueError(f"{section['file']}: unknown data validation method")
        confirmed_bytes += len(region)

    verify_title_storage(retail["TITLE.OVL"])
    for section in scope["confirmed_bss"]:
        data = retail[section["file"]]
        start, end = section["start"], section["end"]
        if end != len(data) or not (0 <= start < end):
            raise ValueError(f"{section['file']}: invalid BSS suffix")
        if any(data[start:end]):
            raise ValueError(f"{section['file']}: BSS suffix contains nonzero bytes")
        for data_section in scope["confirmed_data"]:
            if data_section["file"] == section["file"] and data_section["start"] < end and start < data_section["end"]:
                raise ValueError(f"{section['file']}: data scope overlaps BSS")

    rebuilders = {
        "mMpMainEntries": ("config/title_mp_main_entries_data.json", "tools/match_title_mp_main_entries.py"),
        "mMpOptionsEntries": ("config/title_mp_options_entries_data.json", "tools/match_title_mp_options_entries.py"),
        "mMpPlayerEntries": ("config/title_mp_player_entries_data.json", "tools/match_title_mp_player_entries.py"),
        "mMpControllerEntries": ("config/title_mp_controller_entries_data.json", "tools/match_title_mp_controller_entries.py"),
        "controllerAssignments": ("config/title_controller_assignments_data.json", "tools/match_title_controller_assignments.py"),
        "mMpScorePtr_mMpTimePtr": ("config/title_mp_score_time_ptrs_data.json", "tools/match_title_mp_score_time_ptrs.py"),
        "mMpVolumePtrs": ("config/title_mp_volume_ptrs_data.json", "tools/match_title_mp_volume_ptrs.py"),
        "mMpPlayerHandicapPtr": ("config/title_mp_handicap_ptrs_data.json", "tools/match_title_mp_handicap_ptrs.py"),
        "mMpModelFilenames": ("config/title_mp_model_filenames_data.json", "tools/match_title_mp_model_filenames.py"),
        "mCardErrors": ("config/title_card_errors_pointer_data.json", "tools/match_title_card_errors_pointer.py"),
        "mMpSetupGlobals": ("config/title_mp_setup_globals_data.json", "tools/match_title_mp_setup_globals.py"),
        "mFilenameLettersPointers": ("config/title_filename_letter_pointers_data.json", "tools/match_title_filename_letter_pointers.py"),
        "titleQueryNamerState": ("config/title_query_namer_state_data.json", "tools/match_title_query_namer_state.py"),
        "movieGlobals": ("config/movie_data_globals.json", "tools/match_movie_globals.py"),
        "mMpModes": ("config/title_mp_modes_data.json", "tools/match_title_mp_modes.py"),
        "mModes": ("config/title_modes_data.json", "tools/match_title_modes.py"),
        "mTitleModeMovies": ("config/title_movies_data.json", "tools/match_title_movies.py"),
        "mFilenameArray": ("config/title_filename_array_data.json", "tools/match_title_filename_array.py"),
        "mTitleMpMode_mMpPositions": ("config/title_mp_mode_data.json", "tools/match_title_mp_mode.py"),
        "mTitleCheatKeys": ("config/title_cheat_keys_data.json", "tools/match_title_cheat_keys.py"),
    }
    rebuilt = [section for section in scope["confirmed_data"]
               if section.get("name") in rebuilders]
    expected_matched = sum(section["end"] - section["start"] for section in rebuilt)
    if scope["matched_data_bytes"] != expected_matched:
        raise ValueError("Matched data bytes differ from source-backed sections")
    for section in rebuilt:
        manifest_path, builder_path = rebuilders[section["name"]]
        manifest = json.loads((root / manifest_path).read_text(encoding="utf-8"))
        if (manifest["file"] != f"BIN/{section['file']}"
                or int(manifest["file_offset"], 16) != section["start"]
                or manifest["size"] != section["end"] - section["start"]
                or manifest["target_sha256"] != section["sha256"]):
            raise ValueError("Source-built TITLE data manifest differs from scope")
        subprocess.run([sys.executable, builder_path, "--verify"],
                       cwd=root, check=True, capture_output=True)

    return {
        "version": scope["retail_version"],
        "confirmed_data_scope_bytes": confirmed_bytes,
        "matched_data_bytes": scope["matched_data_bytes"],
        "unresolved_file_count": len({item["file"] for item in scope["unresolved"]}),
        "disc_count": len(scope["retail_discs"]),
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--scope", type=Path, default=Path(__file__).resolve().parents[1] / "config/overlay_data_scope.json")
    args = parser.parse_args()
    scope = json.loads(args.scope.read_text(encoding="utf-8"))
    print(json.dumps(verify(args.root, scope), indent=2))


if __name__ == "__main__":
    main()
