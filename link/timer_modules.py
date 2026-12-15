"""Check the ELEF and SNKF callbacks against the $s7 loaded by dispatch."""
from dataclasses import replace

import bnr_banks
import combined as c
import embedded
import veh_guard as guard


def verify_local(units, image, base, sites):
    actual = set()
    for u in units:
        if ".text" not in u.parts:
            continue
        start = u.parts[".text"][0] - base
        text, relocs = guard._text(u)
        for pos, kind, symbol in relocs:
            if kind != 7:
                continue
            key = start + pos
            if key not in sites:
                raise ValueError("Unverified timer module GP operand")
            name, offset, target, jal = sites[key]
            if symbol != name or u.references[symbol] != base + offset:
                raise ValueError("Incorrect module-relative reference")
            reg = 5 if target == "InterfaceMessage" else 4
            prefix = (0x02E00021 | reg << 11, 0x24000000 | reg << 21 | reg << 16)
            guard._words(text, pos - 4, *prefix)
            guard._words(image, key - 4, prefix[0], prefix[1] | offset)
            if (jal - start, 4, target) not in relocs:
                raise ValueError("Missing callback registration")
            guard._words(image, jal, 0x0C000000 | ((u.references[target] >> 2) & 0x03FFFFFF))
            actual.add(key)
    if actual != sites.keys():
        raise ValueError("Missing module GP operand")


def qualify(directory, local, images, base, shared, *, witnesses, report):
    bank = report["file"]
    label = bank[4:-4]
    caller = label + "_0000"
    image, = images
    source = {u.name: u for u in local}
    timer = "SysExeTickQueueTimer"
    pal = witnesses.get("pal_shift")
    if label == "OBJ_ELEF":
        names = {"OBJ_ELEF_0000", "OBJ_ELEF_0594"}
        init = dest = "ELEVATORObjInit"
        call = 0x328
        sites = {0x11C: ("OBJ_ELEF_04B0", 0x4B0, timer, 0x12C)}
        placements = {(1, "AIRBASEX")}
        changes = {}
    elif label == "OBJ_SNKF":
        names = set(source)
        init, dest, call = "sf_func_801617A0", "SNEAKFAILObjInit", 0x1AC
        placements = {(1, n) for n in ("AIRBASE", "AIRBASEX", "BRIDGE", "HWAY")} | {
            (2 if pal else 3, n) for n in ("GULAG", "LABS1")}
        sites = {0x290: ("OBJ_SNKF_01C4", 0x1C4, timer, 0x294),
                 0x394: ("OBJ_SNKF_D_04B0", 0x4B0, "InterfaceMessage", 0x398)}
        changes = {"D_8011F5BC": "gLevelAlerted", "D_8011F62C": "gSneakFailObjID",
                   init: dest, "D_8012F634": "npcItemView", "OBJ_SNKF_D_04B0": "D_000004B0"}
        # Indexed item flags are read at +16 in a 36-byte gWeaponInfo record.
        runtime = shared["MAIN"]["runtime"]
        if (runtime.definitions["npcItemView"] != runtime.definitions["gWeaponInfo"] + 16
                or runtime.parts[".bss.gWeaponInfo"][1] != 34 * 36
                or source["Obj_SnkfData_0048C"].definitions["D_000004B0"] != base + 0x4B0
                or image[0x4B0:].find(b"\0") != 42):
            raise ValueError("Unexpected SNKF item or message layout")
        item = pal(0x8012F868) if pal else 0x8012F634
        guard._words(image, 0x3F8, 0x000510C0, 0x00451021, 0x00021080, 0xAFBF0024, 0xAFB00020,
                     0x3C018013, 0x00220821, 0x8C220000 | (item & 0xffff), 0, 0x00021182, 0x30420001)
    else:
        raise ValueError("Unsupported timer module")
    actual = {(r["disc"], r["fog"]) for r in report["bnr_placements"]}
    if (len(actual) != report["placements"] or actual != {(d, f"FOG/{n}.FOG") for d, n in placements}
            or not actual <= {(r["disc"], r["fog"]) for r in witnesses["levels"]}):
        raise ValueError("Unexpected timer module placement")
    verify_local(local, image, base, sites)
    bnr_banks.verify_call(source[caller], init, shared["INIT"][dest], embedded.Retail(images, base),
                          extra=(call, dest))
    output = []
    for name in sorted(names):
        unit = source[name]
        remap = {k: changes[k] for k in changes if k in unit.references}
        refs = {remap.get(k, k): v for k, v in unit.references.items()}
        for key, address in refs.items():
            if key in ("D_000004B0",) or key.startswith(label + "_"):
                providers = local
            elif key == dest:
                providers = [shared["INIT"][dest]]
            else:
                providers = shared["MAIN"].values()
            provider, = [u for u in providers if key in u.definitions]
            if provider.definitions[key] != address:
                raise ValueError(f"Invalid module binding for {key}")
        path = directory / ("q_" + name + ".o")
        path.write_bytes(unit.path.read_bytes())
        if remap:
            c.rename_symbols(path, remap)
        output.append(replace(unit, path=path, references=refs))
    return output
