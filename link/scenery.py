"""Distinguish the resident scenery handler from the inherited TRAIN payload."""
from dispatch_banks import _calls, _sites, _unit


FILE = "BNR/OBJ_SCEN.BNR"
HANDLER = "RELOC_OBJ_SCEN"
# One conflicting external per inherited function with calls.
INTERIORS = (
    ("OBJ_SCEN_0000", 0xFC, "sf_func_80026660", 0x80026660, "EGSFileClose"),
    ("OBJ_SCEN_0390", 0x49C, "scenCallee_80013640", 0x80013640, "EGSDisplayQueueInterrupt"),
    ("OBJ_SCEN_05C0", 0x924, "scenCallee_80012CE4", 0x80012CE4, "EGSDisplayAddAnim"),
)


def verify_placements(report, witnesses):
    row = witnesses["scenery"]
    trains = {(r["disc"], r["fog"]) for r in witnesses["levels"] if r["bank"] in {"TRAIN", "TRAIN2"}}
    if (report["file"] != FILE or row["index"] != 113 or row["bank"] != "MAIN"
            or row["provider"] != HANDLER or row["status"] != "resident" or row["placed"] != 12
            or len(trains) != 2 or report["placements"] != 2 or len(report["bnr_placements"]) != 2
            or {(r["disc"], r["fog"]) for r in report["bnr_placements"]} != trains):
        raise ValueError("Changed scenery dispatch or inherited placements")
    blocked = {"OBJ_SCEN_0560", *(r[0] for r in INTERIORS)}
    if blocked.intersection(report["closed_objects"]):
        raise ValueError("Incompatible inherited scenery imports received native credit")


def verify(main, context, witnesses):
    report, retail, local = context
    verify_placements(report, witnesses)
    module = (local, retail.images, retail.base)
    for caller, site, name, target, owner in INTERIORS:
        _calls(module, caller, name, target, [site])
        _, start, size = _unit(main, owner)
        if not main[2] + start < target < main[2] + start + size:
            raise ValueError(f"{caller}: recheck {owner} interior")
    # Two further calls land in the excluded animation archive.
    _, start, size = _unit(main, "UpdateScenery")
    end = next(u for u in main[0] if u.name == "gCASDat").definitions["gCASDat"]
    for caller, pos, name, address in (
            ("OBJ_SCEN_0000", 0x1D0, "sf_func_800DB0A0", 0x800DB0A0),
            ("OBJ_SCEN_05C0", 0x6EC, "scenCallee_800DB100", 0x800DB100)):
        _calls(module, caller, name, address, [pos])
        if not main[2] + start + size <= address < end:
            raise ValueError(f"{caller}: recheck archive extent")

    _calls(main, HANDLER, "RegisterScenery", 0x800C2CD4, [0xB332C])
    _calls(main, HANDLER, "UpdateScenery", 0x800C2EBC, [0xB32BC])
    _calls(main, "RegisterScenery", "EGSDisplayQueueInterrupt", 0x80013610, [0xB35B8])
    _calls(main, "UpdateScenery", "EGSDisplayAddAnim", 0x80012CD4, [0xB39AC])
    _calls(main, "UpdateScenery", "InitScenery", 0x800C2E6C, [0xB373C])
    runtime, = [u for u in main[0] if u.name == "runtime"]
    player = runtime.definitions["gPlayerInfo"]
    pool, length, _ = runtime.parts[".bss.D_8012FC9C"]
    inherited = 0x80131728
    if length != 120 * 116 or inherited != pool + 58 * 116 + 68 or pool <= player < pool + length:
        raise ValueError("Unexpected scenery pointer or particle extent")
    # Same pointer walk, different inputs. The BNR address falls inside a particle.
    for group, name, base, symbol, address, load in (
            (module, "OBJ_SCEN_0560", 0x560, "D_80131728", inherited, 0x8C421728),
            (main, "InitScenery", 0xB366C, "gPlayerInfoFar", player, 0x8C42A574)):
        words = (0x3C028013, load, 0, 0x8C420008, 0, 0x8C42000C, 0, 0x8C420014)
        _sites(group, name, {base + 4 * i: w for i, w in enumerate(words)},
               [(symbol, address, base, base + 4)])
