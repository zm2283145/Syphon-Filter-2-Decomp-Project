"""Continental PAL code bindings. All candidates require an exact regional rebuild."""

from pathlib import Path

import english

BUILDS = {"pal-g", "pal-f-1.0", "pal-f-1.1", "pal-i-1.0", "pal-i-1.1", "pal-s-1.0", "pal-s-1.1"}
ROOT = Path(__file__).resolve().parents[1]

# Use the same reviewed US literal operands as English. These shifts were
# recovered from calls, paired loads, GP setup and the localized storage maps.
# The keys identify english.GROUPS, not addresses to add to the operands.
SHIFTS = {0x38: 0x38, 0xD0: 0xD0, 0x8C: -0x1A8, 0xC4: -0x1C0,
          0xCC: -0x1D4, 0x234: -0x6C}
PLACEMENTS = {address & ~3: (address & ~3) + SHIFTS[group]
              for group, addresses in english.GROUPS.items() for address in addresses}

# The joystick array and the saved GP words have several independent users.
# mProbTable is inside MainDataEdgeGrabSound and the edge table is a complete
# unchanged unit. Both are pinned in the carryover ledger.
BINDINGS = {
    "iJoystickSetWeaponSelMode": {"mJoyBtnInfo": 0x8012C920},
    "iJoystickSetDeactivateDirInputMode": {"mJoyBtnInfo": 0x8012C920},
    "TargetInitGobj": {"mProbTable": 0x80113E80},
    "iFriendlyGobjHandleEdges": {"mEdgeDetectionInfo": 0x801154BC},
    "TheirGP": {"gTheirGP": 0x8011DE80, "gMyGP": 0x8011DE7C},
}


GERMAN_SHIFTS = {0x38: 0x38, 0xD0: -0x88, 0x8C: -0x348, 0xC4: -0x364,
                 0xCC: -0x378, 0x234: -0x210}
GERMAN = {a & ~3: (a & ~3) + GERMAN_SHIFTS[group]
          for group, addresses in english.GROUPS.items() for a in addresses}
GERMAN[0x8010C3B4] = 0x8010C054
GERMAN_BINDINGS = {
    "iJoystickSetWeaponSelMode": {"mJoyBtnInfo": 0x8012C77C},
    "iJoystickSetDeactivateDirInputMode": {"mJoyBtnInfo": 0x8012C77C},
    "TargetInitGobj": {"mProbTable": 0x80113CE0},
    "iFriendlyGobjHandleEdges": {"mEdgeDetectionInfo": 0x80115318},
    "TheirGP": {"gTheirGP": 0x8011DCDC, "gMyGP": 0x8011DCD8},
}


def symbolic_assembly(source, build_id):
    if build_id not in BUILDS:
        raise ValueError("Unknown localized assembly layout")
    placements = GERMAN if build_id == "pal-g" else PLACEMENTS
    text, refs = english.symbolic_assembly(source, us=True)
    return text, {k: f"0x{placements[int(v, 16)]:08X}" for k, v in refs.items()}


def bind(row, build_id):
    bindings = GERMAN_BINDINGS if build_id == "pal-g" else BINDINGS
    for symbol, address in bindings.get(row["name"], {}).items():
        if symbol not in row["linker_symbols"]:
            raise ValueError(f"Missing regional symbol {symbol}")
        row["linker_symbols"][symbol] = f"0x{address:08X}"
    if row["source_path"].endswith(".s"):
        _, symbols = symbolic_assembly((ROOT / row["source_path"]).read_text(encoding="utf-8"), build_id)
        if symbols:
            row["localized_asm"] = build_id
            row["linker_symbols"].update(symbols)

# Byte offsets relative to the English UI, text capacities in glyphs and
# localized instruction resource IDs. The first two labels have distinct
# storage lengths. The last one extends to the first marker list.
UI = {
    # HUD, map, font, label 1, label 2, choice, alternate
    "f": (-32, 112, 48, 96, 80, 333, 12),
    "g": (16, 144, 80, 160, 64, 440, 11),
    "i": (320, 80, -32, 400, 96, 375, 11),
    "s": (32, 224, 80, 128, 96, 379, 11),
}


def layout_prefix(row):
    if row["source_path"] != "regional/src/pal_localized.c":
        raise ValueError("Unexpected localized interface owner")
    hud, menu, font, first, second, choice, alt = UI[row["ui_language"]]
    return (f"#define HUD_OFFSET(n) ((n) + ({hud}))\n"
            f"#define MAP_OFFSET(n) ((n) + ({menu}))\n"
            f"#define FONT_OFFSET(n) ((n) + ({font}))\n"
            f"#define LABEL_ONE {first}\n#define LABEL_TWO {second}\n"
            f"#define INSTRUCTION_ID {choice}\n#define ALT_INSTRUCTION_ID {alt}\n")
