"""Verify the two image-qualified mission imports in OBJ_EFX."""

from dataclasses import dataclass, replace
import struct

import bnr_banks
import combined
from extract_mission_overlays import fog_entry


MODULE = "BNR/OBJ_EFX.BNR"
ROOT = "OBJ_EFX_0000"
IMPORT = "EfxMissionCallback"
SLOT = 0x8014B978
COUNTER = "D_8011F70C"
COUNTER_ADDRESS = 0x8011F70C


@dataclass(frozen=True)
class Bank:
    level: int
    name: str
    call: int
    export: str

    @property
    def file(self):
        return f"MISSION/{self.name}.OVL"

    @property
    def fog(self):
        return f"FOG/{self.name}.FOG"


BANKS = (
    Bank(16, "LABS1", 0x1F4, "LABS1DelouseSmokeAction"),
    Bank(19, "SLUMS2", 0x20C, "iSlums2ParticleTimerCallback"),
)


def verify_tables(main, init):
    for shared, table in ((main, 0x8010C874), (init, 0x80168770)):
        _, images, base = shared
        if len(images) != 2:
            raise ValueError("Both retail level-name tables are required")
        for img in images:
            for bank in BANKS:
                ptr, = struct.unpack_from("<I", img, table - base + 4 * bank.level)
                name = bank.name.encode("ascii") + b"\0"
                if ptr < base or img[ptr - base:ptr - base + len(name)] != name:
                    raise ValueError(f"{bank.name}: changed retail level-name binding")
            if table == 0x8010C874:
                stub, = struct.unpack_from("<I", img, 0x8010C3D4 - base + 79 * 4)
                if (stub != 0x80108C2C or img[stub - base + 24:stub - base + 32] != b"OBJ_EFX\0"
                        or struct.unpack_from("<III", img, stub - base) !=
                        (0x3C088001, 0x35080000, 0x01002809)):
                    raise ValueError("Changed MAIN class-79 BNR dispatch stub")
            else:
                # iLevelLoadDatFile uses the same level word, the name table and the copy destination.
                sites = {0x3104: 0x3C118013, 0x3108: 0x2631B02C, 0x3184: 0x3C018017,
                         0x318C: 0x8C268770, 0x31A4: 0x3C058015, 0x31A8: 0x24A5B950,
                         0x31AC: 0x0C00AD31}
                if (img[0x80158AE0 - base:0x80158AE0 - base + 7] != b"%s.OVL\0"
                        or any(struct.unpack_from("<I", img, pos)[0] != word
                               for pos, word in sites.items())):
                    raise ValueError("Changed INIT mission loading context")


def verify_fog(bank, fog):
    mission_entry = fog_entry(fog, bank.name.encode("ascii") + b".OVL")
    dlf_entry = fog_entry(fog, b"DLF.RFF")
    if not mission_entry or not dlf_entry:
        raise ValueError(f"{bank.name}: missing mission or DLF member")
    sec, count = mission_entry
    mission = fog[sec * 2048:(sec + count) * 2048]
    sec, count = dlf_entry
    dlf = fog[sec * 2048:(sec + count) * 2048]
    world_end, = struct.unpack_from("<I", dlf)
    world_begin, ovl, ovl_size = struct.unpack_from("<I4xII", dlf, 0x0C)
    if not 0xB8 <= ovl < ovl + ovl_size <= world_begin < world_end <= len(dlf):
        raise ValueError(f"{bank.name}: invalid DLF mission or world extent")
    if ovl_size > len(mission) or mission[:ovl_size] != dlf[ovl:ovl + ovl_size]:
        raise ValueError(f"{bank.name}: DLF mission differs from the FOG member")
    world = dlf[world_begin:world_end]
    if len(world) < 0x30:
        raise ValueError(f"{bank.name}: truncated world header")
    version, = struct.unpack_from("<I", world)
    object_count, model_count = struct.unpack_from("<II", world, 0x08)
    models, objects, end = struct.unpack_from("<III", world, 0x1C)
    if (version != 0x00990318 or not 0x28 <= models < objects < end <= len(world)
            or models + 0x14 * model_count > objects or objects + 0x4C * object_count > end):
        raise ValueError(f"{bank.name}: unexpected world model layout")
    count = 0
    for pos in range(objects, objects + 0x4C * object_count, 0x4C):
        model, = struct.unpack_from("<I", world, pos)
        if model >= model_count:
            raise ValueError(f"{bank.name}: invalid model index")
        row = models + model * 0x14
        count += struct.unpack_from("<H", world, row)[0] == 79
    if not count:
        raise ValueError(f"{bank.name}: no placed class-79 object")
    return count


def qualify(unit, image, bank, support, *, pal_shift=None):
    provider, retail = support[bank.export]
    address, length, _ = provider.parts[".text"]
    slot = pal_shift(0x8014BBA8) if pal_shift else SLOT
    level = pal_shift(0x8012B260) if pal_shift else 0x8012B02C
    if (provider.definitions.get(bank.export) != slot or address != slot
            or retail.base + 0x28 != slot or not length):
        raise ValueError(f"{bank.name}: expected its verified EFX callback body")
    # Both JALs encode the resident slot. Only the matching level's branch can reach it.
    guards = {
        0x1D8: 0x24020010, 0x1DC: 0x3C118013, 0x1E0: 0x26310000 | (level & 0xffff),
        0x1E4: 0x86230000, 0x1EC: 0x14620005, 0x1F4: bnr_banks.jal(slot),
        0x1FC: 0x86230000, 0x200: 0x24020013, 0x204: 0x1462000D, 0x20C: bnr_banks.jal(slot),
    }
    if any(struct.unpack_from("<I", image, pos)[0] != word for pos, word in guards.items()):
        raise ValueError("OBJ_EFX: changed mission call guards")
    elf = combined.read_elf(unit.path)
    rel, = [sec["data"] for sec in elf["sections"] if sec["name"] == ".rel.text"]
    actual = {(pos, info & 255, elf["symbols"][info >> 8]["name"])
              for pos, info in struct.iter_unpack("<II", rel)}
    expected = {(0x1DC, 5, "sf2_level_index"), (0x1E0, 6, "sf2_level_index")}
    expected.update((row.call, 4, IMPORT) for row in BANKS)
    if (not expected <= actual or {pos for pos, _, name in actual if name == IMPORT} !=
            {row.call for row in BANKS} or unit.references.get(IMPORT) != slot
            or unit.references.get("sf2_level_index") != level):
        raise ValueError("OBJ_EFX: missing live mission or level-index relocation")
    combined.rename_symbols(unit.path, {IMPORT: bank.export})
    refs = {name: addr for name, addr in unit.references.items() if name != IMPORT}
    return replace(unit, references=refs | {bank.export: slot})
