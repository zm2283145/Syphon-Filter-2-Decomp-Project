"""Verify separate US mission and BNR links against their retail archive placements."""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass, replace
import json
import os
import shutil
import struct
import subprocess

import combined
import efx_banks
import mission_storage
from bnr_storage import OWNER as RAIN_OWNER, verify_object
from extract_mission_overlays import extract_verified
from overlay_progress import expected_overlay_units, mission_scopes

MISSION_BASE = 0x8014B950
BNR_BASE = 0x80180000
SCEN_DATA = "Obj_ScenData_00BD8"
PARA_DATA = "Obj_ParaData_02A58"
PARA_FIELDS = {"OBJ_PARA_D_2A88": (0x2A88, 16)}
# Each additional root must close in its own ELF. No code or data
# relocation is allowed to borrow a symbol from the other GP domain.
SEPARATE_LINKS = {
    "BNR/OBJ_PARA.BNR": ("OBJ_PARA_20F4", BNR_BASE, "EGSFrameTransformVector", PARA_DATA),
    "BNR/OBJ_RAIN.BNR": ("OBJ_RAIN_0394", combined.GP, "ParticleGroupFree", None),
}
SCEN_FIELDS = {"OBJ_SCEN_D_11E0": (0x11E0, 2), "OBJ_SCEN_D_11E2": (0x11E2, 2)}
SCEN_ACCESSES = (
    mission_storage.GpAccess("OBJ_SCEN_05A0", "OBJ_SCEN_D_11E2", 0x5AC, 0xA6E211E2),
    mission_storage.GpAccess("OBJ_SCEN_05A0", "OBJ_SCEN_D_11E0", 0x5B4, 0xA6E411E0),
    mission_storage.GpAccess("OBJ_SCEN_0000", "OBJ_SCEN_D_11E2", 0x7C, 0xA6E211E2),
    mission_storage.GpAccess("OBJ_SCEN_0000", "OBJ_SCEN_D_11E0", 0x90, 0xA6E411E0),
)


@dataclass(frozen=True)
class Retail:
    images: tuple
    base: int
    bss: tuple | None = None


def read_module(scope):
    bnr = scope["file"].startswith("BNR/")
    paths = [scope["input"]] if bnr else [row["input"] for row in scope["instances"]]
    if not paths or len(paths) != len(set(paths)) or scope["input"] not in paths:
        raise ValueError(f"{scope['file']}: invalid retail instance inventory")
    images = tuple((combined.ROOT / path).read_bytes() for path in paths)
    if any(len(img) != scope["file_size"] or combined.digest(img) != scope["file_sha256"]
           for img in images):
        raise ValueError(f"{scope['file']}: wrong retail archive payload")
    return Retail(images, BNR_BASE if bnr else MISSION_BASE)


def dispatch_storage_references(directory):
    """Anchor MAIN slots at actual writes from the loaded mission images."""
    result = {}
    for filename, owner, symbol, address, width, sites in (
            ("MISSION/AIRBASEX.OVL", "AirBaseLeafObjDispatch", "AirbasexLeafActive", 0x8011F6E4, 1,
             ((0x26C, 0xA022F6E4), (0x294, 0xA020F6E4))),
            ("MISSION/TRAIN.OVL", "SF2Mission_TrainHeliDispatch", "gRotationPitch_8011F710", 0x8011F710, 4,
             ((0xB1C, 0xAC22F710),))):
        scope, = [s for s in mission_scopes() if s["file"] == filename]
        retail = read_module(scope)
        row, = [r for r in combined.config("mission_overlay_functions")["functions"]
                if r["target_file"] == filename and r["name"] == owner]
        (unit, _), = inputs(scope, [], [row], [], directory, retail)
        accesses = [mission_storage.Access(owner, symbol, offset, (0x3C018012, word))
                    for offset, word in sites]
        mission_storage.verify_accesses(filename, retail.images, retail.base, [unit],
                                        {symbol: (address - retail.base, width)}, accesses)
        result[symbol] = unit.references[symbol]
    return result


def efx_counter_reference(directory):
    scope, = [s for s in mission_scopes() if s["file"] == efx_banks.MODULE]
    retail = read_module(scope)
    row, = [r for r in combined.config("mission_overlay_functions")["functions"]
            if r["target_file"] == scope["file"]]
    (unit, _), = inputs(scope, [], [row], [], directory, retail)
    load = (0x3C028012, 0x8C42F70C)
    store = (0x3C018012, 0xAC22F70C)
    clear = (0x3C018012, 0xAC20F70C)
    accesses = [mission_storage.Access(efx_banks.ROOT, efx_banks.COUNTER, offset, words)
                for offset, words in ((0x108, load), (0x128, load), (0x138, store),
                                      (0x180, load), (0x190, store), (0x1A8, clear), (0x22C, clear))]
    mission_storage.verify_accesses(scope["file"], retail.images, retail.base, [unit],
                                    {efx_banks.COUNTER: (efx_banks.COUNTER_ADDRESS - retail.base, 4)},
                                    accesses)
    return efx_banks.COUNTER, unit.references[efx_banks.COUNTER]


def arena_main_references(directory, origin, options):
    """Anchor ARENA1's vector stores and win-limit read within MAIN's two existing objects."""
    filename = "MISSION/ARENA1.OVL"
    scope, = [s for s in mission_scopes() if s["file"] == filename]
    retail = read_module(scope)
    damage, death = "MultiPlayerDamageRadius", "MultiPlayerDoDeath"
    rows = [r for r in combined.config("mission_overlay_functions")["functions"]
            if r["target_file"] == filename and r["name"] in (damage, death)]
    if sorted(r["name"] for r in rows) != [damage, death]:
        raise ValueError("Incomplete ARENA1 storage consumers")
    units = [u for u, _ in inputs(scope, [], rows, [], directory, retail)]
    accesses = (
        mission_storage.Access(damage, "D_8011FA4C", 0xCA8, (0x3C018012, 0xAC22FA4C)),
        mission_storage.Access(damage, "D_8011FA50", 0xCB0, (0x3C018012, 0xAC23FA50)),
        mission_storage.Access(damage, "D_8011FA54", 0xCB8, (0x3C018012, 0xAC24FA54)),
        mission_storage.Access(death, "arenaWinLimit", 0x7E4, (0x3C028013, 0x9042A541)),
    )
    fields = {"D_8011FA4C": (origin - retail.base, 4), "D_8011FA50": (origin + 4 - retail.base, 4),
              "D_8011FA54": (origin + 8 - retail.base, 4), "arenaWinLimit": (options + 137 - retail.base, 1)}
    mission_storage.verify_accesses(filename, retail.images, retail.base, units, fields, accesses)
    by_name = {u.name: u for u in units}
    return {a.symbol: by_name[a.owner].references[a.symbol] for a in accesses}


def para_list_references(directory):
    """Read both absolute MAIN list heads from the four OBJ_PARA consumers."""
    filename = "BNR/OBJ_PARA.BNR"
    scope, = [s for s in mission_scopes() if s["file"] == filename]
    retail = read_module(scope)
    idle, active = "D_8011F644", "D_8011F67C"
    accesses = (
        mission_storage.Access("OBJ_PARA_01BC", active, 0x1BC, (0x3C018012, 0xAC20F67C)),
        mission_storage.Access("OBJ_PARA_01BC", idle, 0x1C4, (0x3C018012, 0xAC20F644)),
        mission_storage.Access("OBJ_PARA_01D4", idle, 0x230, (0x3C048012, 0x2484F644)),
        mission_storage.Access("OBJ_PARA_1B74", idle, 0x1BA8, (0x3C048012, 0x8C84F644)),
        mission_storage.Access("OBJ_PARA_1B74", idle, 0x1C58, (0x3C048012, 0x2484F644)),
        mission_storage.Access("OBJ_PARA_1B74", active, 0x1C6C, (0x3C048012, 0x2484F67C)),
        mission_storage.Access("OBJ_PARA_1F8C", active, 0x1F9C, (0x3C118012, 0x2631F67C)),
        mission_storage.Access("OBJ_PARA_1F8C", idle, 0x1FC8, (0x3C048012, 0x2484F644)),
    )
    owners = {access.owner for access in accesses}
    rows = [r for r in combined.config("mission_overlay_functions")["functions"]
            if r["target_file"] == filename and r["name"] in owners]
    if len(rows) != len(owners) or {r["name"] for r in rows} != owners:
        raise ValueError("Incomplete OBJ_PARA list consumers")
    units = [u for u, _ in inputs(scope, [], rows, [], directory, retail)]
    reset, = [u for u in units if u.name == "OBJ_PARA_01BC"]
    addresses = {symbol: reset.references[symbol] for symbol in (idle, active)}
    fields = {symbol: (address - retail.base, 4) for symbol, address in addresses.items()}
    mission_storage.verify_accesses(filename, retail.images, retail.base, units, fields, accesses)
    return addresses


def relocation_kinds(path):
    return Counter(info & 255
                   for sec in combined.read_elf(path)["sections"]
                   if sec["type"] == 9 and sec["name"] != ".rel.pdr"
                   for _, info in struct.iter_unpack("<II", sec["data"]))


def data_view(directory, row, base, module, owner_offset, size, fields, *, garage=False):
    path = directory / f"{module}_view.o"
    subprocess.run([*combined.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                    "-ffreestanding", "-fno-zero-initialized-in-bss", "-include",
                    os.path.relpath(combined.ROOT / row["source_path"]), "-c",
                    os.path.relpath(combined.ROOT / "link" / ("garage_view.c" if garage else f"bnr_{module}_view.c")),
                    "-o", path], check=True)
    elf = combined.read_elf(path)
    section, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".data"]
    symbols = {s["name"]: s for s in elf["symbols"] if s["section"] == section and s["binding"]}
    start = int(row["file_offset"], 16)
    owner = symbols["slumsBossPath" if garage else f"D_{owner_offset:08X}"]
    if owner["type"] != 1 or owner["value"] != owner_offset - start or owner["size"] != size:
        raise ValueError(f"Unexpected {module} initialized owner")
    views = {}
    for symbol, (offset, width) in fields.items():
        sym = symbols[symbol]
        if (sym["type"] != 1 or sym["value"] != offset - start or sym["size"] != width
                or not owner["value"] <= sym["value"] <= owner["value"] + owner["size"] - width):
            raise ValueError(f"{symbol}: invalid {module} initialized view")
        views[symbol] = hex(base + offset)
    return path, dict(row, symbols=row["symbols"] | views)


def inputs(scope, plan, functions, data, directory, retail):
    filename, base = scope["file"], retail.base
    bnr = base == BNR_BASE
    switches = {u["owner"]: u for u in plan if "owner" in u}
    for row in functions:
        name = row["name"]
        if (row["target_file_sha256"] != scope["file_sha256"]
                or int(row["address"], 16) != base + int(row["target_file_offset"], 16)):
            raise ValueError(f"{name}: inconsistent module identity")
        path = combined.BUILD / "mission_overlay_functions" / combined.unit_dir(name) / "function.o"
        parts = {".text": row}
        if name in switches:
            table = switches.pop(name)
            parts[".rodata"] = dict(address=hex(table["address"]), size=table["size"],
                                    target_sha256=table["target_sha256"])
        gp = int(row.get("linker_symbols", {}).get("_gp", hex(combined.GP)), 16)
        if gp != combined.GP and (not bnr or gp != base):
            raise ValueError(f"{name}: unexpected module GP")
        yield combined.prepare(row, path, parts, directory / f"u{row['name']}.o", base,
                               gp=gp, pic_size=scope["file_size"] if bnr else 0), gp
    if switches:
        raise ValueError(f"{filename}: missing switch owner")
    for row in data:
        name = row["name"]
        path = combined.BUILD / "overlay_data" / name / (name + ".o")
        # BNR data was independently linked at offset zero, unlike the text ledger.
        delta = base if bnr else 0
        address = int(row["address"], 16) + delta
        if address != base + int(row["file_offset"], 16):
            raise ValueError(f"{name}: inconsistent data offset")
        row = dict(row, address=hex(address),
                   symbols={s: hex(int(v, 16) + delta) for s, v in row["symbols"].items()})
        if filename == "MISSION/GARAGE.OVL" and name == "GarageBossPath":
            fields = {"garagePathValue2": (0xFB2, 2), "garagePathValue4": (0xFB4, 2),
                      "garagePointX": (0xFBC, 2), "garagePointY": (0xFBE, 2), "garagePointZ": (0xFC0, 2)}
            path, row = data_view(directory, row, base, "garage", 0xFB0, 24, fields, garage=True)
        if filename == "BNR/OBJ_SCEN.BNR" and name == SCEN_DATA:
            path, row = data_view(directory, row, base, "scen", 0x11CC, 60, SCEN_FIELDS)
        if filename == "BNR/OBJ_PARA.BNR" and name == PARA_DATA:
            path, row = data_view(directory, row, base, "para", 0x2A58, 72, PARA_FIELDS)
        section = ".rodata" if row["section"] == "rdata" else "." + row["section"]
        yield combined.prepare(row, path, {section: row}, directory / f"u{name}.o", base), combined.GP


def providers(main, init):
    main_units, main_images, main_base = main
    _, init_images, init_base = init
    init_bss = combined.overlay_storage("INIT", init_images, init_base)
    pool = {u.name: (u, Retail(tuple(main_images), main_base, combined.BSS))
            for u in main_units}
    for u in init[0]:
        if u.name in pool:
            original = pool[u.name][0]
            if u.parts != original.parts or u.definitions != original.definitions:
                raise ValueError(f"Ambiguous shared import: {u.name}")
        elif any(a < init_base for a, _, _ in u.parts.values()):
            raise ValueError(f"Unverified MAIN dependency in INIT: {u.name}")
        else:
            pool[u.name] = (u, Retail(tuple(init_images), init_base, init_bss))
    return pool


def support_closure(roots, selected, owners, aliases):
    by_name = {u.name: u for u in selected}
    required = {u.name for u in roots}
    pending = list(roots)
    while pending:
        for symbol in pending.pop().references:
            owner, = owners[aliases.get(symbol, symbol)]
            if owner not in required:
                required.add(owner)
                pending.append(by_name[owner])
    return [u for u in selected if u.name in required]


def compatible_group(local, domains, support, support_gp, base, size, gp, *, rename=False):
    eligible = [u for u in local if domains.get(u.name, gp) == gp]
    names = {u.name for u in local}
    candidates = [u for name, (u, _) in support.items()
                  if name not in names and (gp == combined.GP or not support_gp[name])
                  and not any(a < base + size and base < a + n for a, n, _ in u.parts.values())]
    if rename:
        _, _, initial, _, _ = combined.resolve(eligible + candidates)
        combined.disambiguate(eligible, initial)
    owners, duplicates, conflicts, aliases, missing = combined.resolve(eligible + candidates)
    if duplicates:
        raise ValueError(f"{base:#x}: duplicate dependency definitions")
    selected = combined.select_group(eligible + candidates, owners, conflicts, aliases, missing)
    roots = [u for u in selected if u.name in names]
    selected = support_closure(roots, selected, owners, aliases)
    return roots, selected, conflicts, aliases, missing


def verify_para_vector(root, retail):
    """The four loads use a copy of S7 as the module base, not the game GP."""
    start, size, _ = root.parts[".text"]
    offset = start - retail.base
    if (offset != 0x20F4 or size < 0x3C or not retail.images
            or root.references.get("OBJ_PARA_D_2A88") != retail.base + 0x2A88
            or any(len(img) < offset + size or struct.unpack_from("<9I", img, offset + 0x18) != (
                0x02E02821, 0x24A52A88, 0x8CA20000, 0x8CA30004, 0x8CA40008,
                0xAFA20010, 0xAFA30014, 0xAFA40018, 0x8CA2000C) for img in retail.images)):
        raise ValueError("Unexpected PARA vector access")
    elf = combined.read_elf(root.path)
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    sites = [(pos, elf["symbols"][info >> 8]["name"]) for pos, info in struct.iter_unpack("<II", rel)
             if info & 255 == 7]
    text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    if (sites != [(0x1C, "OBJ_PARA_D_2A88")] or len(text) < 0x20
            or struct.unpack_from("<I", text, 0x1C)[0] != 0x24A50000):
        raise ValueError("Unexpected PARA vector relocation")


def separate_link(directory, report, local, domains, support, support_gp, retail):
    """Link a disjoint routine under its required GP and reverify every dependency."""
    root, gp, callee, data = SEPARATE_LINKS[report["file"]]
    credited = set(report["closed_objects"])
    if gp == report["gp"] or root in credited or (data and data not in credited):
        raise ValueError(f"{root}: invalid primary GP coverage")
    members = {root, data} if data else {root}
    inputs = [u for u in local if u.name in members]
    eligible, selected, _, aliases, _ = compatible_group(
        inputs, domains, support, support_gp, retail.base, len(retail.images[0]), gp)
    if {u.name for u in eligible} != members or combined.layout_overlaps(selected):
        raise ValueError(f"{root}: incomplete separate link")
    unit, = [u for u in eligible if u.name == root]
    imports = {u.name for u in selected} - members
    if (callee not in imports or support[callee][1].bss != combined.BSS
            or support[callee][0].parts[".text"][0] != unit.references.get(callee)
            or support[callee][0].definitions.get(callee) != unit.references.get(callee)):
        raise ValueError(f"{root}: missing MAIN provider")
    if data == PARA_DATA:
        verify_para_vector(unit, retail)
    copies = []
    for i, u in enumerate(selected):
        if u.name in members:
            copies.append(u)
        else:
            path = directory / f"extra_support{i}.o"
            shutil.copyfile(u.path, path)
            copies.append(replace(u, path=path))
    status, expected = combined.link(directory, copies, aliases, "separate", gp=gp)
    if status:
        raise ValueError(f"{root}: separate link failed")

    def input_for(name):
        source = support[name][1] if name in imports else retail
        return source.images, source.base, source.bss, name == root

    path = directory / "separate.elf"
    if [s["value"] for s in combined.read_elf(path)["symbols"] if s["name"] == "_gp"] != [gp]:
        raise ValueError(f"{root}: incorrect separate GP")
    counts = combined.verify_sections(path, expected, input_for)
    if counts != {".text": unit.parts[".text"][1]}:
        raise ValueError(f"{root}: unexpected separate coverage")
    report["primary_objects"] = list(report["closed_objects"])
    report["separate_link"] = dict(
        gp=gp, root=root, image="separate.elf", sections=counts,
        support=sorted(u.name for u in selected if u.name != root),
        objects_by_name={u.name: dict(parts=u.parts, definitions=u.definitions,
                                      references=u.references) for u in selected})
    report["closed_objects"].append(root)
    report["closed_sections"] = dict(Counter(report["closed_sections"]) + Counter(counts))
    report["closed_relocations"].update(relocation_kinds(unit.path))
    report["blocked_gp_objects"] = sorted(set(report["blocked_gp_objects"]) - {root})


def run_module(scope, plan, functions, data, support, support_gp, *, bnr_placements=None,
               bank=None, exports=None, missions=None, bnrs=None):
    filename = scope["file"]
    retail = read_module(scope)
    directory = combined.BUILD / "embedded" / filename
    if bank:
        directory /= bank.name
    directory.mkdir(parents=True, exist_ok=True)
    for path in ("audit.json", "closed.elf", "separate.elf", "resident.elf", "vehicle.elf"):
        (directory / path).unlink(missing_ok=True)
    prepared = list(inputs(scope, plan, functions, data, directory, retail))
    if bank:
        if filename != efx_banks.MODULE or len(prepared) != 1 or prepared[0][0].name != efx_banks.ROOT:
            raise ValueError(f"{filename}: unexpected EFX bank allocation")
        u, gp = prepared[0]
        prepared = [(efx_banks.qualify(u, retail.images[0], bank, support), gp)]
    local = [u for u, _ in prepared]
    local_names = {u.name for u in local}
    if not local or len(local_names) != len(local) or combined.layout_overlaps(local):
        raise ValueError(f"{filename}: missing, duplicate, or overlapping module allocations")
    if filename == "BNR/OBJ_SCEN.BNR" and SCEN_DATA in local_names:
        mission_storage.verify_accesses(filename, retail.images, retail.base, local,
                                        SCEN_FIELDS, SCEN_ACCESSES)
    storage = None
    bounds = None
    if filename in mission_storage.LAYOUTS:
        storage, bounds = mission_storage.build(filename, retail.images, retail.base, local, directory)
        if combined.layout_overlaps([*local, storage]):
            raise ValueError(f"{filename}: mission storage overlaps a tracked allocation")
    relocations = {u.name: relocation_kinds(u.path) for u in local}
    domains = {u.name: gp for u, gp in prepared if 7 in relocations[u.name]}
    args = (local + ([storage] if storage else []), domains, support, support_gp,
            retail.base, scope["file_size"])
    gps = sorted({combined.GP, *domains.values()}, reverse=True)

    def score(domain):
        roots, *_ = compatible_group(*args, domain)
        return len(roots), sum(n for u in roots for _, n, _ in u.parts.values())

    # One ELF has one _gp. Test each real domain, never rewrite GP relocations.
    gp = max(gps, key=score) if len(gps) > 1 else gps[0]
    roots, selected, conflicts, aliases, missing = compatible_group(*args, gp, rename=True)
    roots = [u for u in roots if u.name in local_names]
    if storage and not any(aliases.get(s, s) in storage.definitions for u in roots for s in u.references):
        selected = [u for u in selected if u is not storage]
    imports = [u for u in selected if u.name not in local_names]
    if bank and roots:
        if not any(u.name == bank.export for u in imports):
            raise ValueError(f"{bank.name}: EFX link did not import its named callback")
        if not any(u.name == "runtime" and u.definitions.get(efx_banks.COUNTER) == efx_banks.COUNTER_ADDRESS
                   and tuple(u.parts.get(f".bss.{efx_banks.COUNTER}", ())) ==
                   (efx_banks.COUNTER_ADDRESS, 4, None)
                   for u in imports):
            raise ValueError("OBJ_EFX: expected the named, checked MAIN counter")
    report = dict(file=filename, image_base=retail.base, gp=gp, objects=len(local),
                  retail_sha256=scope["file_sha256"],
                  placements=len(retail.images) if bnr_placements is None else len(bnr_placements),
                  blocked_gp_objects=sorted(name for name, domain in domains.items() if domain != gp),
                  unresolved={s: a for s, a in missing.items() if any(s in u.references for u in local)},
                  conflicts={s: a for s, a in conflicts.items() if any(s in u.references for u in local)},
                  closed_objects=[u.name for u in roots], support_objects=[u.name for u in imports],
                  closed_relocations=sum((relocations[u.name] for u in roots), Counter()),
                  objects_by_name={u.name: dict(parts=u.parts, definitions=u.definitions,
                                               references=u.references)
                                   for u in [*local, *imports]})
    if bnr_placements is not None:
        report["bnr_placements"] = bnr_placements
    if missions is not None and filename.startswith("MISSION/"):
        report["bss"] = bounds
        candidates = local + ([storage] if storage else [])
        missions[filename] = (report, (local, retail.images, retail.base), candidates, local_names)
    if bnrs is not None and filename.startswith("BNR/"):
        import bnr_banks
        import scenery
        if filename in bnr_banks.IMAGES or filename == scenery.FILE:
            bnrs[filename] = (report, retail, local)
    if roots:
        if combined.layout_overlaps(selected):
            raise ValueError(f"{filename}: overlapping selected support allocations")
        copies = []
        imported = {u.name for u in imports}
        for i, u in enumerate(selected):
            if u.name not in imported or u is storage:
                copies.append(u)
                continue
            path = directory / f"support{i}.o"
            shutil.copyfile(u.path, path)
            copies.append(replace(u, path=path))
        status, expected = combined.link(directory, copies, aliases, "closed", gp=gp)
        if status:
            raise ValueError(f"{filename}: closed link failed; see {directory / 'closed.log'}")

        def input_for(name):
            if storage and name == storage.name:
                return retail.images, retail.base, bounds, False
            source = support[name][1] if name in imported else retail
            return source.images, source.base, source.bss, name not in imported

        path = directory / "closed.elf"
        report["closed_sections"] = combined.verify_sections(path, expected, input_for)
        if exports is not None:
            exports.update((u.name, (u, retail)) for u in roots)
            if storage and storage in selected:
                exports[storage.name] = (storage, Retail(retail.images, retail.base, bounds))
        if RAIN_OWNER in report["closed_objects"]:
            rain = next(u for u in roots if u.name == RAIN_OWNER)
            addr, size, _ = rain.parts[".text"]
            verify_object(combined.read_elf(path), retail.images[0][addr - retail.base:addr - retail.base + size],
                          section_name=f".text.{rain.path.stem}")
    else:
        report["closed_sections"] = {}
    if filename in SEPARATE_LINKS:
        separate_link(directory, report, local, domains, support, support_gp, retail)
    if filename == "BNR/OBJ_VEH.BNR":
        import vehicle_link
        vehicle_link.build(directory, report, local, domains, support, retail)
    (directory / "audit.json").write_text(json.dumps(report, indent=2, sort_keys=True) + "\n")
    print(filename, f"{len(report['closed_objects'])}/{len(local)} linked objects;",
          f"{len(imports)} primary support objects;", report["closed_sections"], flush=True)
    return report, retail.images[0]


def run(disc1_archive, disc2_archive, target=None, shared=None, *, missions=None, witnesses=None, bnrs=None):
    banks = {b.fog: b for b in efx_banks.BANKS} if target in (None, efx_banks.MODULE) else {}
    witnessed = {}

    def observe_fog(disc, fog_name, fog):
        if witnesses is not None:
            import dispatch_banks
            record = dispatch_banks.observe_fog(disc, fog_name, fog)
            if record is not None:
                witnesses.append(record)
        if disc == 3 and fog_name in banks:
            witnessed[fog_name] = efx_banks.verify_fog(banks[fog_name], fog)

    bnr_placements = extract_verified(disc1_archive, disc2_archive,
                                      observe_fog=observe_fog if banks else None)
    scopes = {row["file"]: row for row in mission_scopes()}
    if target is not None and target not in scopes:
        raise ValueError(f"Unknown embedded module: {target}")
    if shared is None:
        main_run = combined.run("MAIN")
        main, init = combined.joint_link(main_run, combined.run("INIT", main_run[1]))
    else:
        main, init = shared
    support = providers(main, init)
    support_gp = {name: 7 in relocation_kinds(u.path) for name, (u, _) in support.items()}
    plans, functions, data = defaultdict(list), defaultdict(list), defaultdict(list)
    for row in expected_overlay_units():
        if row["file"] in scopes:
            plans[row["file"]].append(row)
    for row in combined.config("mission_overlay_functions")["functions"]:
        functions[row["target_file"]].append(row)
    for row in combined.config("overlay_data_objects")["objects"]:
        if row["file"] in scopes:
            data[row["file"]].append(row)
    if banks:
        efx_banks.verify_tables(main, init)
        placements = bnr_placements[efx_banks.MODULE]
        if witnessed.keys() != banks.keys() or not banks.keys() <= {
                row["fog"] for row in placements if row["disc"] == 3}:
            raise ValueError("OBJ_EFX: missing authenticated callback bank context")

    results, exports_by_file = {}, {}

    def link_module(f):
        if f not in results:
            exports = exports_by_file.setdefault(f, {}) if any(b.file == f for b in banks.values()) else None
            results[f] = run_module(scopes[f], plans[f], functions[f], data[f], support, support_gp,
                                    bnr_placements=bnr_placements.get(f), exports=exports,
                                    missions=missions, bnrs=bnrs)
        return results[f]

    def link_efx(f):
        directory = combined.BUILD / "embedded" / f
        directory.mkdir(parents=True, exist_ok=True)
        for path in ("closed.elf", "audit.json"):
            (directory / path).unlink(missing_ok=True)
        proofs = []
        for bank in banks.values():
            link_module(bank.file)
            exports = exports_by_file[bank.file]
            if bank.export not in exports or exports.keys() & support.keys():
                raise ValueError(f"{bank.name}: missing or ambiguous closed EFX provider")
            context, image = run_module(
                scopes[f], plans[f], functions[f], data[f], support | exports,
                support_gp | {name: 7 in relocation_kinds(u.path)
                              for name, (u, _) in exports.items()},
                bnr_placements=placements, bank=bank)
            proofs.append(dict(level=bank.level, file=bank.file, fog=bank.fog, call=bank.call,
                               export=bank.export, placed_class79=witnessed[bank.fog],
                               linked=efx_banks.ROOT in context["closed_objects"],
                               unresolved=context["unresolved"]))
        report = dict(context, bank_proofs=proofs)
        if not all(proof["linked"] for proof in proofs):
            report.update(closed_objects=[], closed_sections={}, closed_relocations={})
        (directory / "audit.json").write_text(json.dumps(report, indent=2, sort_keys=True) + "\n")
        return report, image

    return [link_efx(f) if f == efx_banks.MODULE else link_module(f)
            for f in ([target] if target else scopes)]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc1-archive", required=True)
    parser.add_argument("--disc2-archive", required=True)
    parser.add_argument("--module", help="link one scoped MISSION/*.OVL or BNR/*.BNR file")
    args = parser.parse_args()
    run(args.disc1_archive, args.disc2_archive, args.module)
