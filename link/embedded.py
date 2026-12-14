"""Verify separate US mission and BNR links against their retail archive placements."""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass, replace
import json
import shutil
import struct
import subprocess

import combined
import mission_storage
from bnr_storage import OWNER as RAIN_OWNER, verify_object
from extract_mission_overlays import extract_verified
from overlay_progress import expected_overlay_units, mission_scopes

MISSION_BASE = 0x8014B950
BNR_BASE = 0x80180000
SCEN_DATA = "Obj_ScenData_00BD8"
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


def relocation_kinds(path):
    return Counter(info & 255
                   for sec in combined.read_elf(path)["sections"]
                   if sec["type"] == 9 and sec["name"] != ".rel.pdr"
                   for _, info in struct.iter_unpack("<II", sec["data"]))


def scen_view(directory, row, base):
    path = directory / "scen_view.o"
    subprocess.run([*combined.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                    "-ffreestanding", "-fno-zero-initialized-in-bss", "-include",
                    combined.ROOT / row["source_path"], "-c",
                    combined.ROOT / "link" / "bnr_scen_view.c", "-o", path], check=True)
    elf = combined.read_elf(path)
    section, = [i for i, s in enumerate(elf["sections"]) if s["name"] == ".data"]
    symbols = {s["name"]: s for s in elf["symbols"] if s["section"] == section and s["binding"]}
    start = int(row["file_offset"], 16)
    owner = symbols["D_000011CC"]
    if owner["value"] != 0x11CC - start or owner["size"] != 60:
        raise ValueError("Unexpected SCEN initialized owner")
    views = {}
    for symbol, (offset, width) in SCEN_FIELDS.items():
        sym = symbols[symbol]
        if (sym["type"] != 1 or sym["value"] != offset - start or sym["size"] != width
                or not owner["value"] <= sym["value"] <= owner["value"] + owner["size"] - width):
            raise ValueError(f"{symbol}: invalid SCEN initialized view")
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
        if filename == "BNR/OBJ_SCEN.BNR" and name == SCEN_DATA:
            path, row = scen_view(directory, row, base)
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


def run_module(scope, plan, functions, data, support, support_gp, *, bnr_placements=None):
    filename = scope["file"]
    retail = read_module(scope)
    directory = combined.BUILD / "embedded" / filename
    directory.mkdir(parents=True, exist_ok=True)
    for path in ("audit.json", "closed.elf"):
        (directory / path).unlink(missing_ok=True)
    prepared = list(inputs(scope, plan, functions, data, directory, retail))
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
        if RAIN_OWNER in report["closed_objects"]:
            rain = next(u for u in roots if u.name == RAIN_OWNER)
            addr, size, _ = rain.parts[".text"]
            verify_object(combined.read_elf(path), retail.images[0][addr - retail.base:addr - retail.base + size],
                          section_name=f".text.{rain.path.stem}")
    else:
        report["closed_sections"] = {}
    (directory / "audit.json").write_text(json.dumps(report, indent=2, sort_keys=True) + "\n")
    print(filename, f"{len(roots)}/{len(local)} linked objects;",
          f"{len(imports)} support objects;", report["closed_sections"], flush=True)
    return report, retail.images[0]


def run(disc1_archive, disc2_archive, target=None, shared=None):
    bnr_placements = extract_verified(disc1_archive, disc2_archive)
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
    return [run_module(scopes[f], plans[f], functions[f], data[f], support, support_gp,
                       bnr_placements=bnr_placements.get(f))
            for f in ([target] if target else scopes)]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc1-archive", required=True)
    parser.add_argument("--disc2-archive", required=True)
    parser.add_argument("--module", help="link one scoped MISSION/*.OVL or BNR/*.BNR file")
    args = parser.parse_args()
    run(args.disc1_archive, args.disc2_archive, args.module)
