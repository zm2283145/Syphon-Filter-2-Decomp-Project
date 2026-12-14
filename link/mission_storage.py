"""Verify narrow mission and BNR storage from retail code, not just load addresses."""
from dataclasses import dataclass
import struct
import subprocess

import combined


@dataclass(frozen=True)
class Access:
    owner: str
    symbol: str
    offset: int
    words: tuple
    gap: int = 4
    local_callback: bool = False


@dataclass(frozen=True)
class GpAccess:
    owner: str
    symbol: str
    offset: int
    word: int


LAYOUTS = {
    "MISSION/TRAIN.OVL": (
        "TRAIN", {"mTrainDropRetries_1C04": (0x1C04, 4)},
        (Access("SF2Mission_TrainHeliInit", "mTrainDropRetries_1C04", 0x8A0, (0x3C018015, 0xAC20D554)),
         Access("iTrainHelicopterDrop_300", "mTrainDropRetries_1C04", 0x4A4, (0x3C028015, 0x8C42D554)),
         Access("iTrainHelicopterDrop_300", "mTrainDropRetries_1C04", 0x4B4, (0x3C018015, 0xAC22D554)),
         Access("iTrainHelicopterDrop_300", "mTrainDropRetries_1C04", 0x4E8, (0x3C018015, 0xAC20D554)))),
    "BNR/OBJ_RAIN.BNR": (
        "RAIN", {"OBJ_RAIN_D_0F80": (0xF80, 2), "OBJ_RAIN_D_0F88": (0xF88, 2)},
        (GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F80", 0x144, 0x86E20F80),
         GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F80", 0x160, 0xA6E30F80),
         GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F88", 0x168, 0x86E30F88),
         GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F88", 0x190, 0xA6E20F88))),
    "MISSION/COLO.OVL": (
        "COLO", {"mColoShake": (0xFD0, 68), "mColoSmokeState": (0x1018, 4)},
        (Access("ColoInit", "mColoState_C968", 0x298, (0x3C018015, 0xAC20C968)),
         Access("SF2Mission_ColoSmokeEffect", "mColoSmokeState", 0xF50, (0x3C018015, 0xAC20C968)),
         Access("SF2Mission_ColoSmokeEffect", "mColoShake", 0xF74, (0x3C048015, 0x2484C920)),
         Access("SF2Mission_ColoScheduleDispatch", "mColoShake", 0xB70, (0x3C138015, 0x2673C920)),
         Access("SF2Mission_ColoScheduleDispatch", "mColoSmokeState", 0x90C, (0x3C028015, 0x8C42C968)),
         Access("SF2Mission_ColoScheduleDispatch", "mColoSmokeState", 0x91C, (0x3C018015, 0xAC22C968)),
         Access("SF2Mission_ColoScheduleDispatch", "mColoSmokeState", 0x9AC, (0x3C028015, 0x8C42C968)))),
    "MISSION/DISCO.OVL": (
        "DISCO", {"mDiscoState_1008": (0x1008, 4)},
        (Access("DiscoInit", "iDiscoFinishInit", 0xE4, (0x3C028015, 0x2442C550), local_callback=True),
         Access("DiscoInit", "gLevelSpecificFinishGobjInitCallback", 0xEC, (0x3C018012, 0xAC22F558)),
         Access("DiscoInit", "mDiscoState_1008", 0xF4, (0x3C018015, 0xAC20C958)),
         Access("iDiscoSparks_404", "mDiscoState_1008", 0x404, (0x3C028015, 0x8C42C958)),
         Access("iDiscoSparks_404", "mDiscoState_1008", 0x50C, (0x3C018015, 0xAC23C958)))),
    "MISSION/GARAGE.OVL": (
        "GARAGE", {"SF2Mission_GarageFlag": (0xFF8, 1)},
        (Access("GarageInit", "iGarageFinishInit", 0xF68, (0x3C028015, 0x2442C77C), local_callback=True),
         Access("GarageInit", "gLevelSpecificFinishGobjInitCallback", 0xF7C, (0x3C018012, 0xAC22F558)),
         Access("SF2Mission_GarageFirstAction", "SF2Mission_GarageFlag", 0x2D4, (0x3C028015, 0x9042C948)),
         Access("SF2Mission_GarageSetFlagIfZero", "SF2Mission_GarageFlag", 0x5A4, (0x3C018015, 0xA022C948)),
         Access("SF2Mission_GarageReferenceAction", "SF2Mission_GarageFlag", 0x74C, (0x3C018015, 0xA020C948)))),
    "MISSION/LABS1.OVL": (
        "LABS1", {"mLabs1Tick_258": (0x258, 4), "mLabs1Speed_25C": (0x25C, 2),
                  "mLabs1Size_25E": (0x25E, 2), "mLabs1Shade_260": (0x260, 2), "mLabs1Value_262": (0x262, 2)},
        (Access("Labs1Init", "iLabs1FinishInit", 0x234, (0x3C028015, 0x2442BB4C), local_callback=True),
         Access("Labs1Init", "gLevelSpecificFinishGobjInitCallback", 0x23C, (0x3C018012, 0xAC22F558)),
         Access("Labs1Init", "mLabs1Value_262", 0x22C, (0x3C018015, 0xA422BBB2)),
         Access("LABS1DelouseSmokeAction", "mLabs1Tick_258", 0x64, (0x3C018015, 0xAC23BBA8)),
         Access("LABS1DelouseSmokeAction", "mLabs1Shade_260", 0x8C, (0x3C018015, 0xA422BBB0)),
         Access("LABS1DelouseSmokeAction", "mLabs1Size_25E", 0x9C, (0x3C018015, 0xA422BBAE)),
         Access("LABS1DelouseSmokeAction", "mLabs1Speed_25C", 0xB4, (0x3C018015, 0xA422BBAC)))),
    "MISSION/MOSCOW3.OVL": (
        "MOSCOW3", {"mMoscow3Lights": (0x1128, 32), "moscow3SavedX": (0x1148, 4),
                    "moscow3SavedZ": (0x114C, 4), "numRemainingLights": (0x1150, 2),
                    "mMoscow3ActorIndex": (0x1152, 2), "moscow3MovedTarget": (0x1154, 1)},
        (Access("Moscow3Init", "iMoscow3FinishInit", 0x6F0, (0x3C028015, 0x2442BF50), local_callback=True),
         Access("Moscow3Init", "gLevelSpecificFinishGobjInitCallback", 0x704, (0x3C018012, 0xAC22F558)),
         Access("Moscow3Init", "numRemainingLights", 0x70C, (0x3C018015, 0xA420CAA0)),
         Access("iMoscow3FinishInit", "SF2Mission_Moscow3RestoreLightTarget", 0x610,
                (0x3C058015, 0x24A5BA68), local_callback=True),
         Access("iMoscow3FinishInit", "SF2Mission_Moscow3ChooseLight", 0x618,
                (0x3C068015, 0x24C6BCF0), local_callback=True),
         Access("iMoscow3FinishInit", "mMoscow3ActorIndex", 0x628, (0x3C018015, 0xA424CAA2)),
         Access("iMoscow3FinishInit", "mMoscow3Lights", 0x6A4, (0x3C018015, 0xA424CA78), gap=8),
         Access("SF2Mission_Moscow3ChooseLight", "moscow3SavedX", 0x574, (0x3C018015, 0xAC26CA98)),
         Access("SF2Mission_Moscow3ChooseLight", "moscow3SavedZ", 0x57C, (0x3C018015, 0xAC25CA9C)),
         Access("SF2Mission_Moscow3ChooseLight", "moscow3MovedTarget", 0x56C, (0x3C018015, 0xA022CAA4)))),
}


def signed_low(word):
    return ((word & 0xFFFF) ^ 0x8000) - 0x8000


def verify_accesses(filename, images, base, units, fields, accesses):
    if not images or not fields.keys() <= {access.symbol for access in accesses}:
        raise ValueError(f"{filename}: missing retail field evidence")
    by_name = {u.name: u for u in units}
    for access in accesses:
        u = by_name[access.owner]
        text, extent, _ = u.parts[".text"]
        place = base + access.offset - text
        if isinstance(access, GpAccess):
            if access.word >> 26 not in (0x21, 0x29) or access.word >> 21 & 31 != 23:
                raise ValueError(f"{filename}: invalid module-relative halfword access")
            address = base + signed_low(access.word)
            sites = ((0, 7, access.word),)
        else:
            hi, lo = access.words
            address = ((hi & 0xFFFF) << 16) + signed_low(lo)
            sites = ((0, 5, hi), (access.gap, 6, lo))
        if (any(place + delta < 0 or place + delta + 4 > extent
                or any(struct.unpack_from("<I", img, access.offset + delta)[0] != word for img in images)
                for delta, _, word in sites)
                or u.references.get(access.symbol) != address):
            raise ValueError(f"{filename}: invalid retail reference at {access.offset:#x}")
        elf = combined.read_elf(u.path)
        reloc, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
        active = {(off, info & 255, elf["symbols"][info >> 8]["name"])
                  for off, info in struct.iter_unpack("<II", reloc)}
        if not {(place + delta, kind, access.symbol) for delta, kind, _ in sites} <= active:
            raise ValueError(f"{filename}: missing source relocation at {access.offset:#x}")
        if access.symbol in fields and address != base + fields[access.symbol][0]:
            raise ValueError(f"{filename}: storage reference leaves its owner")
        if isinstance(access, Access) and access.local_callback:
            callback = by_name[access.symbol]
            if callback.definitions.get(access.symbol) != address or callback.parts[".text"][0] != address:
                raise ValueError(f"{filename}: callback not defined in its own image")


def verify(filename, images, base, units):
    family, fields, accesses = LAYOUTS[filename]
    if not images or any(img[start:start + size] != bytes(size)
                         for img in images for start, size in fields.values()):
        raise ValueError(f"{filename}: changed mission storage extent")
    verify_accesses(filename, images, base, units, fields, accesses)
    return family, {symbol: (base + pos, size) for symbol, (pos, size) in fields.items()}


def build(filename, images, base, units, directory):
    family, fields = verify(filename, images, base, units)
    name = f"{family.lower()}_storage"
    path = directory / (name + ".o")
    subprocess.run([*combined.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-ffreestanding",
                    "-g0", "-fno-common", "-fdata-sections", "-D" + "SF_MISSION_" + family,
                    "-c", combined.ROOT / "link" / "mission_storage.c", "-o", path], check=True)
    elf = combined.read_elf(path)
    if elf["type"] != 1 or any(s["type"] in (4, 9) and s["size"] for s in elf["sections"]):
        raise ValueError(f"{filename}: invalid source storage")
    parts, definitions = {}, {}
    for i, section in enumerate(elf["sections"]):
        key = section["name"]
        if not section["flags"] & 2 or not section["size"] or key in (".reginfo", ".MIPS.abiflags"):
            continue
        symbol = key.removeprefix(".bss.")
        owner, = [s for s in elf["symbols"] if s["binding"] and s["section"] == i]
        if (key == symbol or symbol not in fields or key in parts or section["type"] != 8
                or section["flags"] & 3 != 3 or section["size"] != fields[symbol][1]
                or owner["name"] != symbol or owner["type"] != 1 or owner["value"]
                or owner["size"] != section["size"]):
            raise ValueError(f"{filename}: invalid source storage for {key}")
        pos, size = fields[symbol]
        parts[key] = (pos, size, None)
        definitions[symbol] = pos
    if definitions.keys() != fields.keys():
        raise ValueError(f"{filename}: missing source storage")
    return (combined.Unit(name, path, parts, definitions, {}, 0),
            (min(pos for pos, _ in fields.values()), max(pos + size for pos, size in fields.values())))
