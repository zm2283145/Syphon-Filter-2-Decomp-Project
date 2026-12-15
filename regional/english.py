"""Bindings shared by the two English retail revisions."""

import re

BUILDS = {"pal-e-1.0", "pal-e-1.1"}
MENU = {"iFlashMapMarkers", "iPreinitializeMap"}
SOURCE = "regional/src/pal_english.c"

# The routine-local search cannot see some negative addends, a second use
# of a register or $gp loaded as data. Use the other joystick and GP owners
# and the complete MAIN data objects for the probability, edge and pan tables.
BINDINGS = {
    "iJoystickSetWeaponSelMode": {"mJoyBtnInfo": 0x8012CBC0},
    "iJoystickSetDeactivateDirInputMode": {"mJoyBtnInfo": 0x8012CBC0},
    "TargetInitGobj": {"mProbTable": 0x80114104},
    "iFriendlyGobjHandleEdges": {"mEdgeDetectionInfo": 0x80115740},
    "TheirGP": {"gTheirGP": 0x8011E104, "gMyGP": 0x8011E100},
    "snd_MakeVolumes": {"sndPanCoefficients": 0x8011E108},
}

# These US hand-written routines use literal addresses instead of linker
# labels. Identify operands by the full US address, never by the low half
# alone. Only these reviewed addresses can become symbolic references.
# Offsets are shared by the whole group in both English builds.
GROUPS = {
    # Display helpers and embedded globals.
    0x38: (0x8001BDEC, 0x8001C754, 0x8001D170, 0x8001D17C, 0x8001D50C,
           0x8001D5EC, 0x8001D898, 0x8001DA84, 0x8001E6AC, 0x8001F264,
           0x8001F2E0, 0x8001F404, 0x8001F498),
    # LOS globals, vector factors and the local VLC helper.
    0xD0: (0x80099604, 0x80099780, 0x80099784),
    0x8C: (0x800BE254, 0x800C1EAC),
    # Initialized data and the initial GP-relative block.
    0xC4: (0x8010C3B4, 0x80116F68, 0x80117040, 0x80117044,
           0x8011EC64, 0x8011EC72, 0x8011EC78, 0x8011EC7C, 0x8011EC90, 0x8011ECBC,
           0x8011ECC8, 0x8011ECCC, 0x8011ECE0, 0x8011ECE4, 0x8011ECE8, 0x8011ECEC,
           0x8011ECF0, 0x8011ECF4, 0x8011ED00, 0x8011ED74, 0x8011ED84, 0x8011ED88,
           0x8011ED8C, 0x8011EDB1, 0x8011EDF4, 0x8011EE04, 0x8011EE08, 0x8011EE0C,
           0x8011EE10, 0x8011EE16, 0x8011EE17, 0x8011EE18),
    # Scratch storage and display matrices.
    0xCC: (0x8011F4D8, 0x8011F4F4, 0x8011F504, 0x8011F92C, 0x8011F948,
           0x801205D8, 0x801208C0, 0x80121340),
    0x234: (0x80135E8C, 0x801360EC, 0x8013CC50, 0x8013CC90, 0x8013E6DC),
}
PLACEMENTS = {old: old + delta for delta, addresses in GROUPS.items() for old in addresses}


def symbolic_assembly(source, *, us=False):
    """Give GNU as real HI16/LO16 and JAL relocations before assembling.

    The two vector routines index their table between LUI and the load.
    For byte and halfword fields the label names the aligned containing word.
    """
    lines = source.splitlines(keepends=True)
    symbols = {}

    def label(address):
        base = address & ~3
        name = f"ref_{base:08X}"
        value = base if us else PLACEMENTS[address] & ~3
        symbols[name] = f"0x{value:08X}"
        return name if address == base else f"{name}+{address - base}"

    for i, line in enumerate(lines):
        code = line.partition("#")[0].strip()
        call = re.fullmatch(r"jal\s+(0x[\da-fA-F]+)", code)
        if call and int(call[1], 16) in PLACEMENTS:
            lines[i] = line.replace(call[1], label(int(call[1], 16)), 1)
            continue
        upper = re.fullmatch(r"lui\s+(\$\w+),\s*(0x[\da-fA-F]+)", code)
        if not upper or i + 1 == len(lines):
            continue
        j = i + 1
        if upper[1] == "$at" and re.fullmatch(
                r"addu\s+\$at,\s*\$at,\s*\$t4", lines[j].partition("#")[0].strip()):
            j += 1
            if j == len(lines):
                continue
        reg = re.escape(upper[1])
        low = re.fullmatch(
            rf"(?:addiu\s+\$\w+,\s*{reg},\s*(-?\d+)|"
            rf"(?:lw|sw|lh|lb|sb)\s+\$\w+,\s*(-?\d+)\({reg}\))",
            lines[j].partition("#")[0].strip())
        if not low:
            continue
        literal = low[1] or low[2]
        address = (int(upper[2], 16) << 16) + int(literal)
        if address not in PLACEMENTS:
            continue
        symbol = label(address)
        lines[i] = line.replace(upper[2], f"%hi({symbol})", 1)
        lines[j] = lines[j].replace(literal, f"%lo({symbol})", 1)
    return "".join(lines), symbols


def bind(row):
    for name, address in BINDINGS.get(row["name"], {}).items():
        if name not in row["linker_symbols"]:
            raise ValueError(f"Missing English symbol: {name}")
        row["linker_symbols"][name] = f"0x{address:08X}"
    if row["source_path"].endswith(".s"):
        from bootstrap_matching import ROOT
        _, symbols = symbolic_assembly((ROOT / row["source_path"]).read_text(encoding="utf-8"))
        if symbols:
            row["english_asm"] = True
            row["linker_symbols"].update(symbols)


PARTICLE = "ParticleUpdateGlass"
PARTICLE_ADDRESS = 0x800760C4
SLOT = (PARTICLE_ADDRESS + 80, PARTICLE_ADDRESS + 176)
PARTICLE_SHA = "313fd6cc16046c8da0b7cfdb89e2ca48f1fa6abd751274bc219c8fb88156a59a"


def particle_source(text):
    """The pointer and flag moved together by two words from their US GP offsets."""
    for old, new, count in ((1280, 1288, 2), (1284, 1292, 2)):
        operand = f"{old}($gp)"
        if sum(operand in line.partition("#")[0] for line in text.splitlines()) != count:
            raise ValueError("Unexpected particle GP operands")
        text = "".join(code.replace(operand, f"{new}($gp)") + sep + comment
                       for code, sep, comment in (line.partition("#") for line in text.splitlines(True)))
    return text


def particle_view(elf, allocation):
    """Verify the whole linked owner before projecting its two executable spans."""
    from hashlib import sha256
    from particle_storage import OBJECT
    names = (PARTICLE, OBJECT)
    fn, slot = sorted((s for s in elf["symbols"] if s["name"] in names),
                      key=lambda s: s["value"])
    if ((fn["name"], fn["type"], fn["value"], fn["size"]) != (PARTICLE, 2, PARTICLE_ADDRESS, 192)
            or (slot["name"], slot["type"], slot["value"], slot["size"]) != (OBJECT, 1, SLOT[0], 96)
            or not 0 < fn["section"] == slot["section"] < len(elf["sections"])):
        raise ValueError("Incorrect English particle storage layout")
    section = elf["sections"][fn["section"]]
    if (section["name"] != ".text" or section["address"] != PARTICLE_ADDRESS
            or section["data"] != allocation or allocation[80:176] != bytes(96)
            or sha256(allocation).hexdigest() != PARTICLE_SHA):
        raise ValueError("Particle allocation differs from English retail")
    return allocation[:80] + allocation[176:]
