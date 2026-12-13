"""PAL TITLE layouts, interface line offsets and expanded handicap buffers."""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOURCE = "regional/src/pal_title.c"
LINES = {"SCES_022.85": 0xCC8, "SCES_022.86": 0xCA8, "SCES_022.87": 0xCD8,
         "SCES_022.88": 0xE08, "SCES_022.89": 0xCE8}

# Each range ends with jr ra and its delay slot and starts after the preceding pair.
SPANS = {
    "AnimateMemCardScreen": (0x7E8, 0x9D0),
    "AnimateTwoPlayerScreen": (0x9D0, 0xD78),
    "AnimateTallyScreen": (0xD78, 0x1124),
    "AnimateLevel": (0x1124, 0x1320),
    "title_01718": (0x1720, 0x1A28),
    "iTitleStart": (0x1EC4, 0x2208),
    "title_048A0": (0x48A8, 0x49FC),
    "sf_title_setup_mp_80151228": (0x58E0, 0x5CBC),
    "iMpSpriteLoader": (0x87D8, 0x8D80),
    "iSetupMpMain": (0x9E94, 0x9F58),
    "iSetupMpOptions": (0x9F58, 0xA03C),
    "iSetupMpPlayer": (0xA03C, 0xA084),
    "iInitializeMpPlayer": (0xA348, 0xA468),
}

# The 50-byte player strings replace 20-byte strings. The new multiply
# changes register allocation, so identify references in the PAL routines
# directly. Each entry gives the instruction byte offset and symbol addend.
PLAYER = {
    "iSetupMpPlayer": {
        "titleMpPlayerEntries": (0x1C, 0), "titleMpPlayerSource": (0x28, 0),
        "titleMpPlayerCopy": (0x30, 0),
    },
    "iInitializeMpPlayer": {
        "mTitleMpMode": (0x34, 4), "mMpModes": (0x48, 4), "gMpGameInfo": (0x50, 0),
        "mMpModelNames": (0x60, 0), "mMpPlayerHandicapString": (0x98, 0),
        "mStrings": (0xA4, 61 * 4), "sprintf": (0xAC, 0), "TextReplaceString": (0x78, 0),
        "iModifyMpBool": (0xDC, 0),
    },
}


def fields(name, executable):
    # English retains the US source for these two functions.
    if name not in SPANS or (executable == "SCES_022.85" and name in ("AnimateMemCardScreen", "AnimateLevel")):
        return {}
    result = {"source_path": SOURCE, "regional_variant": True}
    if name.startswith("Animate"):
        result["title_line_offset"] = LINES[executable]
    return result


def locate(name, offset, anchors, payload, base):
    start, end = SPANS[name]
    # Two uniquely located neighbours establish the local US-to-PAL shift.
    pair = ((0x1318, 0x16B8) if start < 0x5CBC else
            (0x8704, 0x9DE4) if start < 0xA084 else (0xA014, 0xA1B0))
    shifts = dict(anchors)
    if base is None or any(shifts.get(i) != start - offset for i in pair):
        return None
    if any(payload[i - 8:i - 4] != bytes.fromhex("0800e003") for i in (start, end)):
        return None
    return start // 4


def player_symbols(name, words, address, gp):
    from mips_align import references
    refs = dict(references(words, address, gp))
    return {key: f"0x{refs[pos // 4] - addend:08X}" for key, (pos, addend) in PLAYER[name].items()}


def validate_manifest(manifest):
    rows = [r for r in manifest["functions"] if r["name"] in SPANS
            or r.get("source_path") == SOURCE or "title_line_offset" in r]
    if not rows:
        return
    version = manifest["version"]
    builds = json.loads((HERE / "versions.json").read_text(encoding="utf-8"))["builds"]
    build = next((b for b in builds if b["version"] == version), None)
    if (not build or manifest.get("executable") != build["executable"]
            or manifest.get("target_executable_sha256") != build["executable_sha256"]):
        raise ValueError(f"{version}: invalid TITLE build")
    scope = json.loads((HERE / "scopes" / f"{version}.json").read_text(encoding="utf-8"))
    title = scope["overlays"]["TITLE"]
    path = HERE.parent / "config/overlay_functions.json"
    originals = {r["name"]: r for r in json.loads(path.read_text(encoding="utf-8"))["functions"]}
    aliases = {}
    for row in rows:
        name = row["name"]
        if name not in SPANS:
            raise ValueError(f"Unexpected localized TITLE source: {name}")
        layout = fields(name, build["executable"])
        original = originals[name]
        start, end = SPANS[name]
        symbols = row["linker_symbols"]
        if (row.get("scope") != "title_overlay" or row.get("target_file") != title["file"]
                or row.get("target_file_sha256") != title["file_sha256"]
                or row.get("us_manifest") != "overlay_functions" or row.get("us_address") != original["address"]
                or int(row["target_file_offset"], 16) != start or row["size"] != end - start
                or row.get("source_path") != layout.get("source_path", original["source_path"])
                or row.get("regional_variant") != layout.get("regional_variant")
                or row.get("title_line_offset") != layout.get("title_line_offset")
                or any(row.get(k) != original.get(k) for k in ("compiler", "assembler_flags", "unowned_alignment_pad"))
                or symbols.keys() != original["linker_symbols"].keys()
                or symbols.get("_gp", build["startup_gp"]) != build["startup_gp"]):
            raise ValueError(f"{version}: invalid TITLE owner or layout: {name}")
        for key, address in symbols.items():
            us = original["linker_symbols"][key]
            if aliases.setdefault(us, address) != address:
                raise ValueError(f"{version}: inconsistent TITLE symbol: {key}")
