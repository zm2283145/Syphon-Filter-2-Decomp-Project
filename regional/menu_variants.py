"""Shared localized MENU source and reviewed PAL language layouts."""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOURCE = "regional/src/pal_menu.c"
HEADER = HERE / "src/pal_menu.h"
LANGUAGES = {"SCES_022.85": "en", "SCES_022.86": "fr", "SCES_022.87": "de",
             "SCES_022.88": "it", "SCES_022.89": "es"}
STUB = "iChangeVertCentering"
VARIANTS = frozenset("""
iMenuSetMenu iSelectWeapon iExecuteWeapon iChangeMain iChangeMap iChangeWeapon
MenuFunction_030C8 sf_func_80145268 iLeaveCentering iLeaveWeapon iMenuSetOption
iMenuVolumeSfx iMenuOptionVolumeChange menu_05098 menu_05284 MenuFunction_05500
menu_05598 menu_06178 menu_06204 iInitializeOption iMenuMoveCursor
iMenuTextFinallyHere menu_07BE0 menu_0805C menu_0852C menu_08980
""".split())
OWNERS = VARIANTS | {STUB}


def layout_prefix(row):
    language = row["menu_language"]
    if language not in LANGUAGES.values() or row["source_path"] != SOURCE:
        raise ValueError("Invalid PAL MENU language or source")
    return f"#define SF_MENU_{language.upper()} 1\n" + HEADER.read_text(encoding="utf-8") + "\n"


def locate(name, offset, anchors, payload, base):
    # Revision 1 and German insert code after iLeaveWeapon. Require two
    # independently unique US routines to agree on each side of that change.
    pair = ((0xF2C, 0x28A8) if offset < 0x3490 else (0x36E4, 0x8494))
    shifts = dict(anchors)
    if base is None or pair[0] not in shifts or shifts[pair[0]] != shifts.get(pair[1]):
        return None
    pos = offset + shifts[pair[0]]
    if name == STUB:
        # A return-zero/empty stub alone would not identify this callback.
        pointer = (base + pos).to_bytes(4, "little")
        if payload.count(pointer) != 1 or payload.find(pointer) & 3:
            return None
    return pos // 4


def validate_manifest(manifest):
    rows = [r for r in manifest["functions"] if r["name"] in OWNERS
            or r.get("source_path") == SOURCE or "menu_language" in r]
    if not rows:
        return False
    version = manifest["version"]
    builds = json.loads((HERE / "versions.json").read_text(encoding="utf-8"))["builds"]
    build = next((b for b in builds if b["version"] == version), None)
    if (not build or build["executable"] not in LANGUAGES
            or manifest.get("executable") != build["executable"]
            or manifest.get("target_executable_sha256") != build["executable_sha256"]):
        raise ValueError(f"{version}: invalid MENU build")
    scope = json.loads((HERE / "scopes" / f"{version}.json").read_text(encoding="utf-8"))
    menu = scope["overlays"]["MENU"]
    path = HERE.parent / "config/overlay_functions.json"
    originals = {r["name"]: r for r in json.loads(path.read_text(encoding="utf-8"))["functions"]}
    aliases = {}
    for row in rows:
        name = row["name"]
        if name not in OWNERS:
            raise ValueError(f"Unexpected localized MENU source: {name}")
        original = originals[name]
        start = int(row["target_file_offset"], 16)
        symbols = row["linker_symbols"]
        if (row.get("scope") != "menu_overlay" or row.get("target_file") != menu["file"]
                or row.get("target_file_sha256") != menu["file_sha256"]
                or row.get("us_manifest") != "overlay_functions"
                or row.get("us_address") != original["address"]
                or any(row.get(k) != original.get(k) for k in
                       ("size", "compiler", "assembler_flags", "unowned_alignment_pad"))
                or start & 3 or not int(menu["code_start"], 16) <= start < start + row["size"] <= int(menu["code_end"], 16)
                or symbols.keys() != original.get("linker_symbols", {}).keys()
                or symbols.get("_gp", build["startup_gp"]) != build["startup_gp"]):
            raise ValueError(f"{version}: invalid MENU owner or payload: {name}")
        if name == STUB:
            if row.get("source_path") != original["source_path"] or "regional_variant" in row or "menu_language" in row:
                raise ValueError(f"{version}: invalid MENU callback")
        elif (row.get("source_path") != SOURCE or row.get("regional_variant") is not True
              or row.get("menu_language") != LANGUAGES[build["executable"]]):
            raise ValueError(f"{version}: invalid MENU language: {name}")
        for key, address in symbols.items():
            us = original["linker_symbols"][key]
            if aliases.setdefault(us, address) != address:
                raise ValueError(f"{version}: inconsistent MENU symbol: {key}")
    return True
