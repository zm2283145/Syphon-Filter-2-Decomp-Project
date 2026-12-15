"""US MAIN direct mission calls and their resident bank selectors."""
import struct

import combined as c


# Caller offsets are relative to the function's own verified text section.
# Each tuple records the flag load, branch, JAL and its argument delay slot.
ARENA = {
    ("PLAYERObjDispatch", "func_8014BA1C"): ("MultiPlayerTrashTalk", 0x8014BA1C, 528,
                                             ((0x134, 0x1040002B, 0x16C, 0x2405000A),)),
    ("PLAYERObjDispatch", "func_8014C49C"): ("MultiPlayerHandleDeath", 0x8014C49C, 140,
                                             ((0x804, 0x14400005, 0x828, 0x02402021),)),
    ("PickupObjectTake", "pickupNotifyNetwork"): ("MultiPlayerTrashTalk", 0x8014BA1C, 528,
                                                   ((0x558, 0x10400003, 0x56C, 0x24050008),)),
    ("iPlayerShoot", "func_8014BA1C"): ("MultiPlayerTrashTalk", 0x8014BA1C, 528,
                                         ((0x474, 0x1040002F, 0x508, 0x00002821),)),
    ("DamageExplosion", "MultiPlayerDamageRadius"): ("MultiPlayerDamageRadius", 0x8014C528, 892,
                                                      ((0x120, 0x10400011, 0x164, 0xAFA20018),)),
    ("sf_func_800644AC", "func_8014C8A4"): ("MultiPlayerWpnSnd", 0x8014C8A4, 148,
                                            ((0x98, 0x10400005, 0xAC, 0x02002021),
                                             (0x2C4, 0x10400005, 0x2D8, 0x02002021))),
}
GARAGE = {("ParticleUpdate", "func_8014C64C"): ("SF2Mission_GarageNearAction", 0x8014C64C, 164,
                                                ((0x26C, 0x1462000F, 0x280, 0x27A40020),))}


def check_selection(levels):
    if len(levels) != 43 or {r["level"] for r in levels} != set(range(43)):
        raise ValueError("Incomplete retail level selections")
    arena = {r["level"] for r in levels if r["players"] == 2}
    garage = {r["level"] for r in levels if r["bank"] == "GARAGE"}
    if (len(arena) != 20 or arena != {r["level"] for r in levels if r["bank"] == "ARENA1"}
            or garage != {20} or 20 in arena):
        raise ValueError("Invalid arena or garage selection")


def check_owner(module, name, address, size):
    units, images, base = module
    u, = [u for u in units if u.name == name]
    obj = c.read_elf(u.path)
    sym, = [s for s in obj["symbols"] if s["binding"] and s["name"] == name]
    pos = address - base
    if (u.definitions.get(name) != address or tuple(u.parts[".text"][:2]) != (address, size)
            or sym["type"] != 2 or sym["size"] != size or sym["value"] != 0
            or obj["sections"][sym["section"]]["name"] != ".text" or not images or pos < 0
            or any(c.digest(img[pos:pos + size]) != u.parts[".text"][2] for img in images)):
        raise ValueError(f"Invalid mission provider {name}")


def verify(main, init, witnesses, modules):
    """Pass the result of the checked level/dispatch inventory as witnesses."""
    check_selection(witnesses["levels"])
    units, images, base = main
    if base != 0x8000F800 or len(images) != 2:
        raise ValueError("Expected both US MAIN images")
    result = []
    for bank, imports in (("ARENA1", ARENA), ("GARAGE", GARAGE)):
        module = modules[f"MISSION/{bank}.OVL"]
        for (caller, label), (owner, address, size, sites) in imports.items():
            check_owner(module, owner, address, size)
            u, = [u for u in units if u.name == caller]
            start, length, fingerprint = u.parts[".text"]
            pos = start - base
            if (u.references.get(label) != address or u.definitions.get(caller) != start or pos < 0
                    or any(c.digest(img[pos:pos + length]) != fingerprint for img in images)):
                raise ValueError(f"Invalid mission caller {caller}")
            elf = c.read_elf(u.path)
            rel = [(off, info & 255, elf["symbols"][info >> 8]["name"])
                   for sec in elf["sections"] if sec["name"] == ".rel.text"
                   for off, info in struct.iter_unpack("<II", sec["data"])]
            if [(off, kind) for off, kind, sym in rel if sym == label] != [(s[2], 4) for s in sites]:
                raise ValueError(f"Unexpected mission calls from {caller}")
            for guard, branch, call, delay in sites:
                if bank == "GARAGE":
                    field, location = "gSysInfo", 0x8012B02C
                    words = (0x3C038013, 0x8463B02C, 0x24020014, branch)
                else:
                    field = "pickupMultiplayer" if caller == "PickupObjectTake" else "gMultiPlayerFlag"
                    location = 0x8011F624
                    words = (0x3C028012, 0x9042F624, 0, branch)
                target = guard + 16 + (branch & 0xFFFF) * 4
                if (u.references.get(field) != location or rel.count((guard, 5, field)) != 1
                        or rel.count((guard + 4, 6, field)) != 1 or call + 8 > length
                        or (target != call if branch == 0x14400005 else target < call + 8)):
                    raise ValueError(f"Wrong selection guard for {caller}")
                for img in images:
                    if (struct.unpack_from("<4I", img, pos + guard) != words
                            or struct.unpack_from("<2I", img, pos + call) !=
                            (0x0C000000 | ((address >> 2) & 0x03FFFFFF), delay)):
                        raise ValueError(f"Retail mission call differs in {caller}")
                result.append(dict(bank=bank, caller=caller, symbol=label, offset=call, provider=owner))
    return result


def verify_hway(main, worlds, modules, bnrs):
    """Class 103 in the HWAY world owns the interaction that sets item 31."""
    import dispatch_banks as db

    # dispatch_banks.verify has already verified the level loader and the
    # transfer from model class to the +42 dispatch byte of every object.
    rows = [(w.disc, w.fog, w.bank, w.models.count(103), w.placed.count(103))
            for w in worlds if 103 in w.models or 103 in w.placed or 103 in w.variants]
    if len(worlds) != 43 or rows != [(1, "FOG/HWAY.FOG", "HWAY", 1, 1)]:
        raise ValueError("Unexpected class 103 placement")
    target = 0x8014BEB0
    owner = "iHwaySetAlarm_560"
    check_owner(modules["MISSION/HWAY.OVL"], owner, target, 280)
    if next(w.extent for w in worlds if w.bank == "HWAY") < 0x560 + 280:
        raise ValueError("HWAY callback outside loaded payload")
    table = list(db._table(main, "MainDataDispatchFunctions", ".data", "gDispatchFunctions", db.TABLE, 132))
    origin = 0x80108F74
    descriptor, start, size = db._unit(main, "MainRdata_80108AF0", ".rodata")
    header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0) + b"OBJ_INTR\0"
    pos = origin - main[2]
    if (table[103] != origin or descriptor.definitions.get("OBJ_INTR_descriptor") != origin
            or not start <= pos <= start + size - len(header)
            or any(img[pos:pos + len(header)] != header for img in main[1])):
        raise ValueError("Wrong interaction bank for class 103")
    report, retail, objects = bnrs["BNR/OBJ_INTR.BNR"]
    if not any(p["fog"] == "FOG/HWAY.FOG" and p["disc"] == 1 for p in report["bnr_placements"]):
        raise ValueError("Missing HWAY interaction module")
    bank = (objects, retail.images, retail.base)
    caller, address = "WeaponFlameThrower", 0x800410D8
    db._sites(bank, "OBJ_INTR_0000", {
        0x70: 0x9052002A, 0xA50: 0x24020067, 0xA54: 0x164200BB, 0xA68: 0x24050001,
        0xA7C: 0x24020067, 0xA80: 0x164200B0, 0xA94: 0x00002821,
    }, [("gameObjectsInfo", 0x8011EEF8, 0x44, 0x48)])
    db._calls(bank, "OBJ_INTR_0000", caller, address, (0xA64, 0xA90))
    # PlayerUseCAS is the other MAIN path. It only cancels the active
    # interaction on action 35, never activates it independently.
    _, use, _ = db._unit(main, "PlayerUseCAS")
    db._sites(main, "PlayerUseCAS", {
        use + 0xC0: 0x8EE30090, use + 0xC4: 0x2402001F, use + 0xC8: 0x1462000D,
        use + 0xD0: 0x24020023, use + 0xD4: 0x16C2000A, use + 0xE4: 0x00002821,
    }, ())
    db._calls(main, "PlayerUseCAS", caller, address, (use + 0xE0,))
    unit, first, length = db._unit(main, caller)
    if (first + main[2] != address or length != 272 or unit.references.get("wpnID") != c.GP + 0x98C
            or [off for off, edge in sorted(db._relocations(unit, ".text").items())
                if edge == (7, "wpnID")] != [0x4C, 0xC4]):
        raise ValueError("Unexpected saved item slot")
    db._sites(main, caller, {
        first + 0x10: 0x30B000FF, first + 0x1C: 0x02002021, first + 0x20: 0x1200001D,
        first + 0x38: 0x8C4300CC, first + 0x3C: 0x2402001F, first + 0x40: 0x1062002D,
        first + 0x48: 0x2405001F, first + 0x4C: 0xAF83098C, first + 0x5C: 0x2405001F,
        first + 0xC4: 0x8F85098C,
    }, ())
    db._calls(main, caller, "WeaponAdd", 0x80063044, (first + 0x50,))
    db._calls(main, caller, "WeaponSelect", 0x80063C50, (first + 0x60, first + 0xC8))
    db._calls(main, caller, "FlamethrowerActivate", target, (first + 0x18,))
    return dict(bank="HWAY", caller=caller, symbol="FlamethrowerActivate", offset=0x18, provider=owner)
