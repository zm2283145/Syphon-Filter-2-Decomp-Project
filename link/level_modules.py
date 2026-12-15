"""Resident camera-shake and light-detector fields, plus the INTR guard."""
import struct

import combined as c
import mission_calls
from mission_storage import Access, verify_accesses


def words(images, off, *expected):
    if not images or any(struct.unpack_from(f"<{len(expected)}I", image, off) != expected for image in images):
        raise ValueError(f"Invalid BNR evidence at {off:#x}")


def verify_shake(images, base, units):
    shake, = [u for u in units if u.name == "GameCameraShakeStart"]
    if len(images) != 2 or shake.parts[".text"][:2] != (base + 0x272AC, 396):
        raise ValueError("Incorrect camera shake provider")
    # A non-null caller record becomes s0. Alternate camera slots have
    # stride 68, with the has-parent word read at +64.
    words(images, 0x272F4, 0x10A00005, 0x00008021, 0x0800DAD7, 0x00A08021)
    words(images, 0x27358, 0x24A50044, 0x24020001, 0xA2020000, 0xAE060004, 0xAE070008)
    words(images, 0x273A4, 0x8E020040)


def references(directory, uses):
    import embedded
    shake = "D_8012C8C4"
    limit, owner, state = "D_8011F66C", "D_8011F678", "D_8011F6A8"
    entry, update = "OBJ_LDET_0000", "OBJ_LDET_01F4"
    probes = {
        "CAT": ({shake: 68}, (
            Access("OBJ_CAT_0378", shake, 0x40C, (0x3C058013, 0x24A5C8C4)),)),
        "LDET": ({limit: 4, owner: 2, state: 1}, (
            Access(entry, state, 0xD4, (0x3C018012, 0xA020F6A8)),
            Access(entry, owner, 0x1B4, (0x3C018012, 0xA431F678)),
            Access(entry, limit, 0x1C4, (0x3C018012, 0xAC30F66C)),
            Access(entry, limit, 0x1D4, (0x3C018012, 0xAC22F66C)),
            Access(update, limit, 0x22C, (0x3C028012, 0x8C42F66C)),
            Access(update, state, 0x244, (0x3C028012, 0x9042F6A8)),
            Access(update, owner, 0x290, (0x3C068012, 0x84C6F678)),
            Access(update, state, 0x2D0, (0x3C018012, 0xA022F6A8)),
            Access(update, state, 0x2E0, (0x3C018012, 0xA020F6A8)))),
    }
    for bank, (sizes, sites) in probes.items():
        path = f"BNR/OBJ_{bank}.BNR"
        scope, = [s for s in embedded.mission_scopes() if s["file"] == path]
        retail = embedded.read_module(scope)
        rows = [r for r in c.config("mission_overlay_functions")["functions"]
                if r["target_file"] == path and r["name"] in {site.owner for site in sites}]
        units = [u for u, _ in embedded.inputs(scope, [], rows, [], directory, retail)]
        fields = {}
        for name, size in sizes.items():
            address, = {u.references[name] for u in units if name in u.references}
            fields[name] = (address - retail.base, size)
            uses[name].add(address)
        verify_accesses(path, retail.images, retail.base, units, fields, sites)
        if bank == "CAT":
            unit, = units
            if (unit.references["GameCameraShakeStart"] != 0x80036AAC
                    or uses["mFlashlightData"] != {unit.references[shake] + 68}):
                raise ValueError("Unexpected CAT camera arguments")
            words(retail.images, 0x40C, 0x3C058013, 0x24A5C8C4, 0x8C42000C, 0x24060014,
                  0xAFA00018, 0xAFA20014, 0x8C6400E0, 0x0C00DAAB, 0x24070001)
        else:
            words(retail.images, 0x1B0, 0x2C422FFF, 0x3C018012, 0xA431F678, 0x10400005,
                  0x24020FA0, 0x3C018012, 0xAC30F66C, 0x04010003, 0, 0x3C018012, 0xAC22F66C)


def verify_interact(context, levels, target, *, pal_shift=None):
    from dispatch_banks import _relocations
    mission_calls.check_selection(levels)
    report, retail, local = context
    root, = [u for u in local if u.name == "OBJ_INTR_0000"]
    sites = {(p["disc"], p["fog"]) for p in report["bnr_placements"]}
    flag, sound = (pal_shift(0x8011F6F0), pal_shift(0x8014CAD4)) if pal_shift else (0x8011F624, 0x8014C8A4)
    if (len(sites) != 10 or report["placements"] != 10
            or not sites <= {(l["disc"], l["fog"]) for l in levels if l["players"] == 1}
            or root.parts[".text"][0] != retail.base
            or root.references["gMultiPlayerFlag"] != flag
            or root.references["func_8014C8A4"] != target.definitions["MultiPlayerWpnSnd"]
            or target.parts[".text"][:2] != (sound, 148)):
        raise ValueError("Invalid INTR bank selection")
    # The call is dormant in all ten single-player placements.
    reloc = _relocations(root, ".text")
    if (reloc.get(0x6A0) != (5, "gMultiPlayerFlag") or reloc.get(0x6A4) != (6, "gMultiPlayerFlag")
            or [(off, kind) for off, (kind, sym) in reloc.items() if sym == "func_8014C8A4"] != [(0x6B4, 4)]):
        raise ValueError("Missing INTR sound guard")
    words(retail.images, 0x6A0, 0x3C028012, 0x90420000 | (flag & 0xffff), 0, 0x10400005, 0x000410C0,
          0x0C000000 | ((sound >> 2) & 0x3ffffff), 0, 0x04010006, 0)
