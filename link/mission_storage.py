"""Verify narrow mission and BNR storage from retail code, not just load addresses."""
from dataclasses import dataclass, replace
import os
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


VIEWS = {
    "MISSION/HWAY.OVL": {
        "mHwayLight_1E98": ("mHwayLights_1DE8", 176, 44),
        "mHwayPlayerFrame_1E9C": ("mHwayLights_1DE8", 180, 4),
    },
}


LAYOUTS = {
    "MISSION/ARENA1.OVL": (
        "ARENA1", {"arena1Word_8014C9A8": (0x1058, 4), "mRandXAFlags": (0x105C, 4),
                   "mDeadGobj": (0x1060, 4)},
        (Access("Arena1Init", "arena1Word_8014C9A8", 0x9C, (0x3C018015, 0xAC20C9A8)),
         Access("Arena1Init", "mRandXAFlags", 0xA4, (0x3C018015, 0xAC20C9AC)),
         Access("Arena1Init", "mDeadGobj", 0xAC, (0x3C018015, 0xAC22C9B0)),
         Access("MultiPlayerTrashTalk", "arenaVoiceFlags", 0x1D0, (0x3C038015, 0x8C63C9A8)),
         Access("MultiPlayerFindSpawnPoint", "arenaPreviousSpawn", 0x3E8, (0x3C038015, 0x8C63C9B0)),
         Access("MultiPlayerDoDeath", "arenaDeadActor", 0x694, (0x3C048015, 0x8C84C9AC)),
         Access("MultiPlayerHandleDeath", "arenaDeadActor", 0xB4C, (0x3C028015, 0x8C42C9AC)))),
    "MISSION/TRAIN.OVL": (
        "TRAIN", {"mTrainShake_1BC0": (0x1BC0, 68), "mTrainDropRetries_1C04": (0x1C04, 4)},
        (Access("TrainInit", "mTrainShake_1BC0", 0x194, (0x3C058015, 0x24A5D510)),
         Access("SF2Mission_TrainHeliInit", "mTrainDropRetries_1C04", 0x8A0, (0x3C018015, 0xAC20D554)),
         Access("iTrainHelicopterDrop_300", "mTrainDropRetries_1C04", 0x4A4, (0x3C028015, 0x8C42D554)),
         Access("iTrainHelicopterDrop_300", "mTrainDropRetries_1C04", 0x4B4, (0x3C018015, 0xAC22D554)),
         Access("iTrainHelicopterDrop_300", "mTrainDropRetries_1C04", 0x4E8, (0x3C018015, 0xAC20D554)))),
    "MISSION/TRAIN2.OVL": (
        "TRAIN2", {"mShakeInfo": (0x2C8, 68)},
        (Access("Train2Init", "mShakeInfo", 0x20C, (0x3C058015, 0x24A5BC18)),)),
    "BNR/OBJ_RAIN.BNR": (
        "RAIN", {"OBJ_RAIN_D_0F80": (0xF80, 2), "OBJ_RAIN_D_0F88": (0xF88, 2)},
        (GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F80", 0x144, 0x86E20F80),
         GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F80", 0x160, 0xA6E30F80),
         GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F88", 0x168, 0x86E30F88),
         GpAccess("OBJ_RAIN_0140", "OBJ_RAIN_D_0F88", 0x190, 0xA6E20F88))),
    "MISSION/COLO.OVL": (
        "COLO", {"mColoShake": (0xFD0, 68), "mColoSmokeState": (0x1018, 4),
                 "mColoState_C964": (0x1014, 4), "mColoShakeOrigin": (0xFC0, 16),
                 "colo_fixed_origin": (0x101C, 1), "mColoTimerRunning": (0x101D, 1)},
        (Access("ColoInit", "mColoState_C968", 0x298, (0x3C018015, 0xAC20C968)),
         Access("ColoInit", "mColoState_C964", 0x290, (0x3C018015, 0xAC20C964)),
         Access("SF2Mission_ColoTriggerChain", "mColoState_C964", 0xE14, (0x3C018015, 0xAC22C964)),
         Access("SF2Mission_ColoScheduleDispatch", "mColoShakeOrigin", 0xB44, (0x3C068015, 0x24C6C910)),
         Access("SF2Mission_ColoScheduleDispatch", "colo_fixed_origin", 0xB20, (0x3C028015, 0x9042C96C)),
         Access("ColoInit", "mColoFlag_C96C", 0x2A0, (0x3C018015, 0xA020C96C)),
         Access("ColoInit", "mColoTimerRunning", 0x2A8, (0x3C018015, 0xA020C96D)),
         Access("iColoUseCallback", "mColoTimerRunning", 0x244, (0x3C018015, 0xA022C96D)),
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
        "GARAGE", {"SF2Mission_GarageFlag": (0xFF8, 1),
                   "garageSourceIndex": (0xFC8, 4), "garageByte_8014C920": (0xFD0, 1),
                   "garagePathStart": (0xFD8, 1), "garagePathEnd": (0xFE0, 1),
                   "garagePathData": (0xFE8, 4), "garageModeFlag": (0xFF0, 1),
                   "garageFacingFlag": (0x1000, 1), "garageDamageAmount": (0x1008, 2),
                   "garageDelayCount": (0x1010, 1), "garagePathPose": (0x1018, 16),
                   "garageSecondaryIndex": (0x1028, 4)},
        (Access("GarageInit", "iGarageFinishInit", 0xF68, (0x3C028015, 0x2442C77C), local_callback=True),
         Access("GarageInit", "gLevelSpecificFinishGobjInitCallback", 0xF7C, (0x3C018012, 0xAC22F558)),
         Access("GarageInit", "garageByte_8014C920", 0xF90, (0x3C018015, 0xA020C920)),
         Access("iGarageFinishInit", "garageSourceIndex", 0xE88, (0x3C018015, 0xAC24C918)),
         Access("SF2Mission_GarageNearAction", "garageSourceIndex", 0xCFC, (0x3C028015, 0x8C42C918)),
         Access("iGarageFinishInit", "garageSecondaryIndex", 0xF20, (0x3C018015, 0xAC24C978)),
         Access("SF2Mission_GarageFirstAction", "garagePathIndex", 0x40C, (0x3C048015, 0x8C84C978)),
         Access("iGarageFinishInit", "garageDamageAmount", 0xEBC, (0x3C018015, 0xA422C958)),
         Access("iGarageFinishInit", "garageDelayCount", 0xEC8, (0x3C018015, 0xA020C960)),
         Access("SF2Mission_GarageFirstAction", "garageFacingFlag", 0x560, (0x3C018015, 0xA030C950)),
         Access("SF2Mission_GarageFirstAction", "garageModeFlag", 0x318, (0x3C028015, 0x9042C940)),
         Access("SF2Mission_GarageReferenceAction", "garagePathMode", 0x6E0, (0x3C018015, 0xA022C940)),
         Access("SF2Mission_GarageReferenceAction", "garagePathStart", 0x6BC, (0x3C018015, 0xA022C928)),
         Access("SF2Mission_GarageReferenceAction", "garagePathEnd", 0x6E8, (0x3C018015, 0xA023C930)),
         Access("SF2Mission_GarageReferenceAction", "garagePathData", 0x694, (0x3C018015, 0xAC24C938)),
         Access("SF2Mission_GarageReferenceAction", "garagePathPose", 0x6F0, (0x3C068015, 0x24C6C968)),
         Access("SF2Mission_GarageFirstAction", "SF2Mission_GarageFlag", 0x2D4, (0x3C028015, 0x9042C948)),
         Access("SF2Mission_GarageSetFlagIfZero", "SF2Mission_GarageFlag", 0x5A4, (0x3C018015, 0xA022C948)),
         Access("SF2Mission_GarageReferenceAction", "SF2Mission_GarageFlag", 0x74C, (0x3C018015, 0xA020C948)))),
    "MISSION/HWAY.OVL": (
        "HWAY", {"mHwayFrames_18F8": (0x18F8, 864), "mHwayLights_1C58": (0x1C58, 396),
                 "mHwayLights_1DE8": (0x1DE8, 220), "mHwayFlag_1EC4": (0x1EC4, 1),
                 "mHwayFlag_1EC5": (0x1EC5, 1), "mHwayFrames_1EC8": (0x1EC8, 36),
                 "mHwayLightId_1EF0": (0x1EF0, 36), "mHwayLightState_1F18": (0x1F18, 36),
                 "mHwayDirections_1F40": (0x1F40, 72 * 16), "mHwayPositions_23C0": (0x23C0, 72 * 16),
                 "mHwayPolys_2840": (0x2840, 3456)},
        (Access("iHwaySetup_384", "mHwayPolys_2840", 0x38C, (0x3C108015, 0x2610E190)),
         Access("iHwaySetup_384", "mHwayLightState_1F18", 0x410, (0x3C138015, 0x2673D868)),
         Access("iHwaySetup_384", "mHwayFrames_18F8", 0x41C, (0x3C048015, 0x2484D248)),
         Access("iHwaySetup_384", "mHwayLights_1DE8", 0x45C, (0x3C028015, 0x2442D738)),
         Access("iHwaySetup_384", "mHwayLightId_1EF0", 0x478, (0x3C018015, 0xAC22D840), gap=8),
         Access("iHwaySetup_384", "mHwayLights_1C58", 0x4B4, (0x3C138015, 0x2673D5A8)),
         Access("iHwaySetup_384", "mHwayFrames_1EC8", 0x4BC, (0x3C108015, 0x2610D818)),
         Access("iHwaySetup_384", "mHwayLight_1E98", 0x500, (0x3C048015, 0x2484D7E8)),
         Access("iHwaySetup_384", "mHwayFlag_1EC4", 0x528, (0x3C018015, 0xA020D814)),
         Access("iHwaySetup_384", "mHwayFlag_1EC5", 0x530, (0x3C018015, 0xA020D815)),
         Access("iHwaySetup_384", "mHwayPlayerFrame_1E9C", 0x538, (0x3C018015, 0xAC22D7EC)),
         Access("iHwayRemovePoly_678", "mHwayFlag_1EC4", 0x678, (0x3C028015, 0x9042D814)),
         Access("iHwayRemovePoly_678", "mHwayLightState_1F18", 0x6B8, (0x3C028015, 0x2442D868)),
         Access("iHwayRemovePoly_678", "mHwayLightId_1EF0", 0x6E0, (0x3C018015, 0x8C25D840), gap=8),
         Access("iHwayRemovePoly_678", "mHwayLights_1DE8", 0x770, (0x3C028015, 0x2442D738)),
         Access("iHwayUpdate_8E0", "mHwayPositions_23C0", 0xC3C, (0x3C018015, 0x8C24DD10), gap=8),
         Access("iHwayUpdate_8E0", "mHwayDirections_1F40", 0xD48, (0x3C058015, 0x24A5D890)),
         Access("iHwayUpdate_8E0", "mHwayDirections_1F40", 0xD70, (0x3C018015, 0xAC20D890), gap=8),
         Access("iHwayInterruptA_15EC", "mHwayPositions_23C0", 0x1684, (0x3C058015, 0x24A5DD10)),
         Access("iHwayInterruptA_15EC", "mHwayDirections_1F40", 0x16CC, (0x3C038015, 0x2463D890)),
         Access("iHwayRemovePoly_678", "mHwayPolys_2840", 0x7B8, (0x3C028015, 0x2442E190)))),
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


def verify_train_shake(unit, images, base, access, *, pal_shift=None):
    """Both levels pass their own non-null record to MAIN for a sustained shake."""
    start, size, _ = unit.parts[".text"]
    offset = start - base
    target = unit.references.get("GameCameraShakeStart")
    player = pal_shift(0x8012A7A8) if pal_shift else 0x8012A574
    # A1 is loaded by the relocation pair checked by verify_accesses.
    # A2 = -1 and A3 = 3. The stack holds a vector pointer and two nulls.
    if (not images or size < 0x6C or target is None or offset < 0
            or target & 3 or target >> 28 != start >> 28 or access.offset != offset + 0x38
            or any(offset + 0x6C > len(image)
                   or struct.unpack_from("<10I", image, offset + 0x44) != (
                       0x8C420000 | (player & 0xFFFF), 0x2406FFFF, 0x8C430020, 0x27A20020, 0xAFA20010,
                       0xAFA00014, 0xAFA00018, 0x8C6400E0, 0x0C000000 | (target >> 2 & 0x3FFFFFF),
                       0x24070003) for image in images)):
        raise ValueError(f"{unit.name}: invalid camera shake arguments")
    elf = combined.read_elf(unit.path)
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    calls = [(off, info & 255) for off, info in struct.iter_unpack("<II", rel)
             if elf["symbols"][info >> 8]["name"] == "GameCameraShakeStart"]
    if calls != [(0x64, 4)]:
        raise ValueError(f"{unit.name}: missing camera shake call relocation")


def english_access(access, shift=None):
    if isinstance(access, GpAccess):
        return access
    hi, lo = access.words
    address = ((hi & 0xFFFF) << 16) + signed_low(lo)
    if access.symbol == "gLevelSpecificFinishGobjInitCallback":
        if address != 0x8011F558:
            raise ValueError("Unexpected INIT callback slot")
        address += 0xCC
    elif 0x8014B950 <= address < 0x80158878:
        address += 0x230
    else:
        raise ValueError("Unexpected mission storage domain")
    if shift:
        address = shift(address)
    return replace(access, words=((hi & 0xFFFF0000) | ((address + 0x8000) >> 16),
                                  (lo & 0xFFFF0000) | (address & 0xFFFF)))


def verify(filename, images, base, units, *, pal_shift=None):
    family, fields, accesses = LAYOUTS[filename]
    if pal_shift:
        accesses = tuple(english_access(a, pal_shift) for a in accesses)
    if not images or any(img[start:start + size] != bytes(size)
                         for img in images for start, size in fields.values()):
        raise ValueError(f"{filename}: changed mission storage extent")
    views = {}
    for symbol, (owner, offset, size) in VIEWS.get(filename, {}).items():
        start, extent = fields[owner]
        if symbol in fields or not 0 <= offset < offset + size <= extent:
            raise ValueError(f"{filename}: view leaves its storage owner")
        views[symbol] = (start + offset, size)
    verify_accesses(filename, images, base, units, fields | views, accesses)
    if family in ("TRAIN", "TRAIN2"):
        first = accesses[0]
        init, = [u for u in units if u.name == first.owner]
        verify_train_shake(init, images, base, first, pal_shift=pal_shift)
    return family, {symbol: (base + pos, size) for symbol, (pos, size) in fields.items()}


def build(filename, images, base, units, directory, *, pal_shift=None):
    family, fields = verify(filename, images, base, units, pal_shift=pal_shift)
    views = VIEWS.get(filename, {})
    name = f"{family.lower()}_storage"
    path = directory / (name + ".o")
    subprocess.run([*combined.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-ffreestanding",
                    "-g0", "-fno-common", "-fdata-sections", "-D" + "SF_MISSION_" + family,
                    "-c", os.path.relpath(combined.ROOT / "link" / "mission_storage.c"), "-o", path], check=True)
    elf = combined.read_elf(path)
    if elf["type"] != 1 or any(s["type"] in (4, 9) and s["size"] for s in elf["sections"]):
        raise ValueError(f"{filename}: invalid source storage")
    parts, definitions = {}, {}
    for i, section in enumerate(elf["sections"]):
        key = section["name"]
        if not section["flags"] & 2 or not section["size"] or key in (".reginfo", ".MIPS.abiflags"):
            continue
        symbol = key.removeprefix(".bss.")
        symbols = {s["name"]: s for s in elf["symbols"] if s["binding"] and s["section"] == i}
        section_views = {n: (off, size) for n, (parent, off, size) in views.items() if parent == symbol}
        owner = symbols.get(symbol)
        if (not owner or symbols.keys() != {symbol, *section_views}
                or key == symbol or symbol not in fields or key in parts or section["type"] != 8
                or section["flags"] & 3 != 3 or section["size"] != fields[symbol][1]
                or owner["name"] != symbol or owner["type"] != 1 or owner["value"]
                or owner["size"] != section["size"]):
            raise ValueError(f"{filename}: invalid source storage for {key}")
        pos, size = fields[symbol]
        parts[key] = (pos, size, None)
        definitions[symbol] = pos
        for n, (offset, extent) in section_views.items():
            view = symbols[n]
            if view["type"] != 1 or view["value"] != offset or view["size"] != extent:
                raise ValueError(f"{filename}: invalid source view {n}")
            definitions[n] = pos + offset
    if definitions.keys() != fields.keys() | views.keys():
        raise ValueError(f"{filename}: missing source storage")
    return (combined.Unit(name, path, parts, definitions, {}, 0),
            (min(pos for pos, _ in fields.values()), max(pos + size for pos, size in fields.values())))
