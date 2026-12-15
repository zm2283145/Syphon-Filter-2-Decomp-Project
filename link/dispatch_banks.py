"""US mission dispatch evidence. No provider is credited by these checks.

The class table is static. A class may have a recorded callback even if no
retail world declares a model of that class. Keep those identities separate
from placed objects, and from the resident class-113 scenery routine.
"""
from dataclasses import dataclass
from functools import lru_cache
import struct

import combined
from extract_mission_overlays import fog_entry, bnr_entries
from level_script_asm import assemble
from level_script_progress import level_script_source, level_scripts
from overlay_progress import mission_scopes


BASE = 0x8014B950
TABLE = 0x8010C3D4
# Class, selected mission, full source provider, offset, models, placed objects.
SLOTS = (
    (8, "DISCO", "TGTDISCOObjDispatch", 0x81C, 1, 1),
    (102, "SLUMS", "DOORSLUMSObjDispatch", 0x30, 1, 1),
    (104, "COLO", "SF2Mission_ColoFireDispatch", 0x304, 0, 0),
    (105, "DISCO", "FLOORDISCOObjDispatch", 0x10C, 0, 0),
    (106, "TRAIN", "SF2Mission_TrainHeliDispatch", 0x954, 1, 1),
    (109, "COLO", "SF2Mission_ColoFireDispatch", 0x304, 1, 1),
    (111, "SLUMS2", "iSlums2Empty_220", 0x220, 0, 0),
    (112, "COLO", "SF2Mission_ColoScheduleDispatch", 0x7F0, 2, 17),
    (115, "SLUMS2", "iSlums2DoorObjDispatch_228", 0x228, 1, 1),
    (116, "DISCO", "SPEAKERObjDispatch", 0xD04, 1, 2),
    (117, "DISCO", "SPEAKERObjDispatch", 0xD04, 1, 4),
    (118, "DISCO", "TGTDISCOObjDispatch", 0x81C, 1, 1),
    (126, "AIRBASEX", "AirBaseLeafObjDispatch", 0x48, 1, 1),
)


@dataclass(frozen=True)
class Witness:
    disc: int
    fog: str
    bank: str
    script: str
    extent: int
    models: tuple
    placed: tuple
    variants: tuple
    bnr: tuple = ()


@lru_cache(maxsize=1)
def _inventory():
    missions = [(s, i) for s in mission_scopes() if s["file"].startswith("MISSION/")
                for i in s["instances"]]
    scripts = [(s, i) for s in level_scripts() for i in s["instances"]]
    by_mission = {(i["disc"], i["fog"]): (s, i) for s, i in missions}
    by_script = {(i["disc"], i["fog"]): (s, i) for s, i in scripts}
    if (len(missions) != 43 or len(scripts) != 43 or len(by_mission) != 43
            or by_mission.keys() != by_script.keys()):
        raise ValueError("Expected matching US mission and script inventories")
    return {key: (*value, *by_script[key]) for key, value in by_mission.items()}


def _member(fog, name, placement=None):
    entry = fog_entry(fog, name.encode("ascii"))
    if not entry or placement and entry != (placement["start_sector"], placement["sector_count"]):
        raise ValueError(f"Missing or moved FOG member: {name}")
    start, count = entry
    if start < 1 or count < 1 or (start + count) * 2048 > len(fog):
        raise ValueError(f"Invalid FOG member extent: {name}")
    return fog[start * 2048:(start + count) * 2048]


def _world(data):
    if len(data) < 0x30:
        raise ValueError("Truncated world header")
    version, _, objects, models, generators, _, _, model, obj, end, gen = struct.unpack_from("<11I", data)
    if (version != 0x00990318 or not 0x30 <= model < obj < end <= len(data)
            or model + 20 * models > obj or obj + 76 * objects > end
            or generators and not 0x30 <= gen < gen + 16 * generators <= len(data)):
        raise ValueError("Invalid world object/model layout")
    classes = tuple(struct.unpack_from("<H", data, model + i * 20)[0] for i in range(models))
    if any(c >= 132 for c in classes):
        raise ValueError("Invalid model dispatch class")
    indices = [struct.unpack_from("<I", data, obj + i * 76)[0] for i in range(objects)]
    variants = []
    for i in range(generators):
        row = gen + i * 16
        count = data[row + 5]
        start, = struct.unpack_from("<I", data, row + 12)
        if not count or not 0x30 <= start < start + count <= len(data):
            raise ValueError("Invalid generator model list")
        variants.extend(data[start:start + count])
    if any(i >= models for i in indices + variants):
        raise ValueError("Unknown world model index")
    return classes, tuple(classes[i] for i in indices), tuple(classes[i] for i in variants)


def observe_fog(disc, fog_name, fog):
    """Pass this observer the intact FOG from extract_verified, before any linking."""
    entry = _inventory().get((disc, fog_name))
    if entry is None:
        return None
    scope, mission, script, slot = entry
    if (len(fog) != mission["fog_size"] or len(fog) != slot["fog_size"]
            or slot["fog_lba"] != mission["fog_lba"]):
        raise ValueError(f"{fog_name}: changed archive extent")
    bank = scope["id"]
    image = _member(fog, bank + ".OVL", mission)
    if len(image) != scope["file_size"] or combined.digest(image) != scope["file_sha256"]:
        raise ValueError(f"{fog_name}: mission mismatch")
    source = level_script_source(script)
    if source is None:
        raise ValueError(f"{fog_name}: missing script source")
    content = assemble(source.read_text(encoding="latin-1"))
    if (len(content) != script["size"] or combined.digest(content) != script["sha256"]
            or _member(fog, slot["entry"], slot) != content + b"\xcd" * (-len(content) % 2048)):
        raise ValueError(f"{fog_name}: changed script or placement")
    dlf = _member(fog, "DLF.RFF")
    end, = struct.unpack_from("<I", dlf)
    world, ovl, size = struct.unpack_from("<I4xII", dlf, 12)
    if (not 0xB8 <= ovl < ovl + size <= world < end <= len(dlf)
            or dlf[ovl:ovl + size] != image[:size]):
        raise ValueError(f"{fog_name}: DLF mission or world mismatch")
    return Witness(disc, fog_name, bank, slot["entry"], size, *_world(dlf[world:end]), tuple(bnr_entries(fog)))


def _relocations(unit, section):
    elf = combined.read_elf(unit.path)
    if elf["type"] != 1:
        raise ValueError(f"{unit.name}: expected source ET_REL")
    result = {}
    for sec in elf["sections"]:
        if sec["name"] != ".rel" + section:
            continue
        for offset, info in struct.iter_unpack("<II", sec["data"]):
            if offset in result:
                raise ValueError(f"{unit.name}: duplicate relocation")
            result[offset] = (info & 255, elf["symbols"][info >> 8]["name"])
    return result


def _unit(group, name, section=".text"):
    units, images, base = group
    unit, = [u for u in units if u.name == name]
    address, size, digest = unit.parts[section]
    offset = address - base
    if (not images or size <= 0 or offset < 0
            or any(offset + size > len(img) or combined.digest(img[offset:offset + size]) != digest
                   for img in images)):
        raise ValueError(f"{name}: source section does not describe this US image")
    if section == ".text" and unit.definitions.get(name) != address:
        raise ValueError(f"{name}: not a function entry")
    return unit, offset, size


def _sites(group, name, words, pairs):
    unit, start, size = _unit(group, name)
    rel = _relocations(unit, ".text")
    for off, word in words.items():
        if (not start <= off <= start + size - 4
                or any(struct.unpack_from("<I", image, off)[0] != word for image in group[1])):
            raise ValueError(f"{name}: changed retail instruction at {off:#x}")
    for symbol, address, hi, lo in pairs:
        if (unit.references.get(symbol) != address or rel.get(hi - start) != (5, symbol)
                or rel.get(lo - start) != (6, symbol)):
            raise ValueError(f"{name}: missing live reference to {symbol}")


def _verify_consumers(main, init):
    _sites(main, "SysPostMessage",
           {0x1B638: 0x3C038012, 0x1B63C: 0x8C63EEF8, 0x1B650: 0x9047002A,
            0x1B658: 0x00071080, 0x1B660: 0x3C018011, 0x1B668: 0x8C23C3D4, 0x1B69C: 0x0060F809},
           [("gameObjectsInfo", 0x8011EEF8, 0x1B638, 0x1B63C),
            ("gDispatchFunctions", TABLE, 0x1B660, 0x1B668)])
    _sites(init, "AllocateGOBJ",
           {0x3E70: 0x8CA30000, 0x3E78: 0x00031080, 0x3E7C: 0x00431021,
            0x3E80: 0x3C038012, 0x3E84: 0x8C63F59C, 0x3E88: 0x00021080,
            0x3E8C: 0x00431021, 0x3E98: 0x94420000, 0x3EA4: 0xA0A2002A},
           [("gameObjectsModelInfo", 0x8011F59C, 0x3E80, 0x3E84)])
    _sites(main, "NPCGenDispatch",
           {0x6952C: 0x3C028012, 0x69530: 0x8C42EEF8, 0x6953C: 0x24020001, 0x69540: 0xA202002A},
           [("gameObjectsInfo", 0x8011EEF8, 0x6952C, 0x69530)])
    _sites(main, "NPCCreateGenerator",
           {0x70EA0: 0x3C028012, 0x70EA4: 0x8C42F59C, 0x70EB8: 0x96030000, 0x70EC0: 0xA223002A},
           [("gameObjectsModelInfo", 0x8011F59C, 0x70EA0, 0x70EA4)])
    _sites(init, "SetupMultiplayer",
           {0x477C: 0x3C108013, 0x4780: 0x2610A574, 0x478C: 0x8E02055C,
            0x4794: 0x10400006, 0x479C: 0x24020001, 0x47A4: 0xA022F624, 0x47B4: 0xA020F624},
           [("gPlayerInfo", 0x8012A574, 0x477C, 0x4780), ("gMultiPlayerFlag", 0x8011F624, 0x47A0, 0x47A4),
            ("gMultiPlayerFlag", 0x8011F624, 0x47B0, 0x47B4)])
    _sites(init, "iLevelLoadDatFile",
           {0x3104: 0x3C118013, 0x3108: 0x2631B02C, 0x3184: 0x3C018017, 0x318C: 0x8C268770,
            0x31A4: 0x3C058015, 0x31A8: 0x24A5B950, 0x31AC: 0x0C00AD31, 0x31B0: 0x24060001},
           [("gSysInfo", 0x8012B02C, 0x3104, 0x3108), ("D_80168770", 0x80168770, 0x3184, 0x318C),
            ("_SN_OVL_title_org", BASE, 0x31A4, 0x31A8)])
    _sites(init, "LevelSpecificInit",
           {0x59A8: 0x3C028013, 0x59AC: 0x8442B02C, 0x59B4: 0x00021080, 0x59B8: 0x3C018016,
            0x59C0: 0x8C228954, 0x59D0: 0x0040F809},
           [("gSysInfo", 0x8012B02C, 0x59A8, 0x59AC), ("D_80158954", 0x80158954, 0x59B8, 0x59C0)])


# Static identity witnesses, independently checked against the December 1999
# and January 2000 maps, executable tables and mission payloads. Each key is
# a digest over instruction bits outside the US source relocation fields.
# These signatures establish identity only. Every US section still requires
# its complete, unmodified retail hash and its own native link.
SIGNATURES = {
    "SF2Mission_ColoFireDispatch": (9088, "1f1bd12ed3611d9c5030aedbbaee55be17b82e489c5347af7a5ea215d315400d"),
    "FLOORDISCOObjDispatch": (678, "a68c2f5819dfff62a4d07938dffa70e0f8f334902f828cc6adbbb59fdd2df4e7"),
    "Slums2Init": (128, "e1b39eb44c06db1577e90678195222c5f8dae5ee8a5469fd509537303c4d8a7b"),
    "iSlums2Empty_220": (64, "6d64edf91449c1b17746c1ef18afa2eb25c70bdf1322ab3df5a2630993b7e2f1"),
    "iSlums2DoorObjDispatch_228": (5190, "a030389f04d3cb0e64fcf2886d61ad0a9840e50e5287dcf0812c7f7a43af45c0"),
}


def _signature(group, name, start):
    unit, off, size = _unit(group, name)
    if off != start or size % 4:
        raise ValueError(f"{name}: noncontiguous dispatch body")
    mask = bytearray(b"\xff" * size)
    for site, (kind, _) in _relocations(unit, ".text").items():
        if kind not in (4, 5, 6, 7) or site % 4 or site + 4 > size:
            raise ValueError(f"{name}: unexpected code relocation")
        struct.pack_into("<I", mask, site, 0xFC000000 if kind == 4 else 0xFFFF0000)
    pattern = bytes(b & m for b, m in zip(group[1][0][off:off + size], mask))
    if (sum(m.bit_count() for m in mask), combined.digest(pattern)) != SIGNATURES[name]:
        raise ValueError(f"{name}: changed dormant callback identity")
    return bytes(mask), pattern


def _dormant(modules):
    # A standalone empty function is ambiguous. Require the entire contiguous
    # run from the selected initializer through the placed class-115 handler.
    runs = (("COLO", 0x304, ("SF2Mission_ColoFireDispatch",)),
            ("DISCO", 0x10C, ("FLOORDISCOObjDispatch",)),
            ("SLUMS2", 0x208, ("Slums2Init", "iSlums2Empty_220", "iSlums2DoorObjDispatch_228")))
    for bank, start, names in runs:
        file = f"MISSION/{bank}.OVL"
        mask, pattern = b"", b""
        for name in names:
            m, p = _signature(modules[file], name, start + len(pattern))
            mask += m
            pattern += p
        matches = []
        for candidate, (_, images, _) in modules.items():
            image = images[0]
            for offset in range(0, len(image) - len(pattern) + 1, 4):
                if all((image[offset + i] & m) == pattern[i] for i, m in enumerate(mask)):
                    matches.append((candidate, offset))
        if matches != [(file, start)]:
            raise ValueError(f"{bank}: ambiguous dormant dispatch sequence")


def _table(group, name, section, symbol, address, count):
    unit, start, size = _unit(group, name, section)
    off = address - group[2] - start
    if unit.definitions.get(symbol) != address or not 0 <= off <= size - 4 * count:
        raise ValueError(f"{name}: invalid table extent")
    rel = _relocations(unit, section)
    for index in range(count):
        pos = off + index * 4
        kind, ref = rel.get(pos, (None, None))
        value, = struct.unpack_from("<I", group[1][0], start + pos)
        if kind != 2 or not ref or unit.references.get(ref) != value:
            raise ValueError(f"{name}: missing pointer relocation at index {index}")
        yield value


def _name(group, table, index):
    _, images, base = group
    address, = struct.unpack_from("<I", images[0], table - base + index * 4)
    start = address - base
    stop = images[0].find(b"\0", start, start + 12)
    if not 0 <= start < stop:
        raise ValueError(f"Invalid level name at index {index}")
    return images[0][start:stop].decode("ascii")


def _calls(group, caller, name, address, sites):
    unit, start, size = _unit(group, caller)
    rel = _relocations(unit, ".text")
    word = 0x0C000000 | ((address >> 2) & 0x03FFFFFF)
    for site in sites:
        if (unit.references.get(name) != address or not start <= site <= start + size - 4
                or rel.get(site - start) != (4, name)
                or any(struct.unpack_from("<I", img, site)[0] != word for img in group[1])):
            raise ValueError(f"{caller}: missing direct call to {name}")


def _levels(main, init, witnesses, modules):
    inventory = _inventory()
    by_fog = {w.fog: w for w in witnesses}
    if (len(witnesses) != 43 or len(by_fog) != 43
            or {(w.disc, w.fog) for w in witnesses} != inventory.keys()):
        raise ValueError("Expected exactly one witness for each US mission")
    scopes = {s["file"]: s for s, _, _, _ in inventory.values()}
    if len(scopes) != 22 or scopes.keys() != modules.keys():
        raise ValueError("Missing or unexpected US mission bank")
    for file, scope in scopes.items():
        _, images, base = modules[file]
        if (base != BASE or len(images) != len(scope["instances"])
                or any(len(image) != scope["file_size"] or combined.digest(image) != scope["file_sha256"]
                       for image in images)):
            raise ValueError(f"{file}: changed mission bank or placement count")
    variants = tuple(v for w in witnesses for v in w.variants)
    if len(variants) != 52 or set(variants) != {1, 3}:
        raise ValueError("Unexpected generator dispatch classes")
    levels = []
    pointers = _table(init, "InitRdata_00000", ".rodata", "D_80158954", 0x80158954, 43)
    for index, pointer in enumerate(pointers):
        fog = "FOG/" + _name(main, 0x8010C874, index) + ".FOG"
        bank = _name(init, 0x80168770, index)
        row = by_fog.pop(fog, None)
        if row is None:
            raise ValueError(f"Unknown or duplicate level {index}: {fog}")
        scope, _, _, slot = inventory[row.disc, fog]
        if (row.bank != bank or bank != scope["id"] or row.script != slot["entry"]
                or not 0 < row.extent <= scope["file_size"]):
            raise ValueError(f"{fog}: level, mission and script disagree")
        players = row.placed.count(0)
        if (players != (2 if index >= 23 else 1) or (bank == "ARENA1") != (index >= 23)
                or (bank == "GARAGE") != (index == 20)):
            raise ValueError(f"{fog}: unexpected level or player setup")
        group = modules[scope["file"]]
        entry, = [u for u in group[0] if u.parts.get(".text", (None,))[0] == pointer]
        _, start, size = _unit(group, entry.name)
        if start + size > row.extent:
            raise ValueError(f"{fog}: initializer outside mission payload")
        levels.append(dict(level=index, bank=bank, fog=fog, disc=row.disc,
                           players=players, script=row.script, init=entry.name))
    return levels


def verify(main, init, witnesses, modules):
    """Validate before bank qualification, with (units, all US images, base) triples."""
    for group, base, digest in (
            (main, 0x8000F800, "75a360bf7465dfdec85c14f9ba93862aae2531b48d83fd8d82ba8c9fffa13d33"),
            (init, 0x80158878, "94b0089117da794a33b57d3026e3786e288dd9a1e1614bafb41f2ecc091142f7")):
        if (group[2] != base or len(group[1]) != 2
                or any(combined.digest(img) != digest for img in group[1])):
            raise ValueError("Expected both authenticated US images")
    _verify_consumers(main, init)
    _calls(init, "iLevelLoadDatFile", "SysLoadOverlay", 0x8002B4C4, (0x31AC,))
    _sites(init, "InitFunction_037B0", {0x3CC0: 0x9042002A, 0x3D54: 0x9042002A}, ())
    _calls(init, "InitFunction_037B0", "SysPostMessage", 0x8002AC88, (0x3CE8, 0x3D7C))
    modules = {k: v for k, v in modules.items() if k.startswith("MISSION/")}
    levels = _levels(main, init, witnesses, modules)
    table = list(_table(main, "MainDataDispatchFunctions", ".data", "gDispatchFunctions", TABLE, 132))
    if [i for i, ptr in enumerate(table) if BASE <= ptr < init[2]] != [s[0] for s in SLOTS]:
        raise ValueError("Unexpected mission dispatch slots")
    _dormant(modules)
    dispatch = []
    for index, bank, provider, offset, models, placed in SLOTS:
        group = modules[f"MISSION/{bank}.OVL"]
        _, start, size = _unit(group, provider)
        if start != offset or table[index] != BASE + start:
            raise ValueError(f"Class {index}: mission provider mismatch")
        for row in witnesses:
            expected = (models, placed) if row.bank == bank else (0, 0)
            if ((row.models.count(index), row.placed.count(index)) != expected
                    or row.bank == bank and start + size > row.extent):
                raise ValueError(f"Class {index}: inconsistent ownership in {row.fog}")
        dispatch.append(dict(index=index, bank=bank, provider=provider, address=table[index],
                             models=models, placed=placed, status="placed" if placed else "dormant"))
    # Class 113 is a resident implementation. No OBJ_SCEN.BNR ownership follows.
    _, start, size = _unit(main, "RELOC_OBJ_SCEN")
    if table[113] != 0x800C2A24 or table[113] != main[2] + start or size != 688:
        raise ValueError("Resident scenery provider mismatch")
    for row in witnesses:
        expected = 6 if row.bank in {"TRAIN", "TRAIN2"} else 0
        if row.models.count(113) != expected or row.placed.count(113) != expected:
            raise ValueError(f"Class 113: changed scenery in {row.fog}")
    scenery = dict(index=113, bank="MAIN", provider="RELOC_OBJ_SCEN", address=table[113],
                   models=12, placed=12, status="resident")
    return dict(levels=levels, dispatch=dispatch, scenery=scenery)
