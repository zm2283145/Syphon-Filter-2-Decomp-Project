"""Link closed English PAL object groups and check them against both discs."""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

import combined as c
import completion
import embedded

sys.path.insert(0, str(c.ROOT / "regional"))
import english
import english_data
import english_main
import english_overlays
import english_sdk
import mission_matches
import regional
import verify
from data_carryover import read_pair
from match_overlay_data import assemble_object, parts_of
from overlay_inventory import image_path


LEGACY = {"OBJ_SCEN_0000", "OBJ_SCEN_0390", "OBJ_SCEN_0560", "OBJ_SCEN_05C0"}
MAIN = "MAIN"
INIT = "BIN/INIT.OVL"


def bank(row):
    return row.get("target_file", MAIN)


def layout(build, inventory):
    manifest = regional.load_json(regional.manifest_path(build))
    if (manifest["version"] != build["version"]
            or manifest["target_executable_sha256"] != build["executable_sha256"]):
        raise ValueError("Wrong English PAL manifest")
    main, _, tracked = english_main.layout(build)
    tracked = [r for r in tracked if r["section"] != "script"]
    pins = {r["name"]: r["target_sha256"] for r in tracked}
    data = []
    for obj in main:
        parts = [dict(p, target_sha256=pins[p["unit"]]) for p in parts_of(obj)]
        data.append(dict(obj, parts=parts) if "parts" in obj else
                    dict(obj, target_sha256=parts[0]["target_sha256"]))
    extra, gaps = english_overlays.layout(build, inventory)
    rows = manifest["functions"] + mission_matches.full_rows(build, inventory) + extra
    code = [r for r in rows if "section" not in r]
    movie, frames, tail = english_data.layout(build, inventory)
    for row in rows:
        if "section" not in row:
            continue
        tracked.append(dict(row, address=int(row["address"], 16) if isinstance(row["address"], str)
                            else row["address"]))
        if row["name"] == "movieFrameLimits":
            if row["target_sha256"] != frames["sha256"]:
                raise ValueError("Wrong MOVIE frame limits")
            data.append(dict(movie, target_file=english_data.FILE))
            tracked.append(dict(tail, address=int(movie["address"], 16) + frames["size"]))
        elif "owner" not in row:
            data.append(row)
    names = [r["name"] for r in code + data]
    if len(names) != len(set(names)) or not LEGACY <= set(names):
        raise ValueError("Duplicate owner or missing legacy scenery")
    return code, data, gaps, tracked


def origins(code):
    bases = {MAIN: 0x80010000 - 0x800}
    for row in code:
        if bank(row) != MAIN:
            base = int(row["address"], 16) - int(row["target_file_offset"], 16)
            if bases.setdefault(bank(row), base) != base:
                raise ValueError(f"Inconsistent load base: {bank(row)}")
    return bases


def code_parts(row, obj, image, base, tables):
    parts = {".text": row}
    if "rdata_address" in row:
        sections = c.read_elf(obj)["sections"]
        section, = [s for s in sections if s["name"] == ".rodata"]
        offset = int(row["rdata_address"], 16) - base
        # Only the manifest hash can distinguish the table from assembler fill.
        sizes = [n for n in range(section["size"], max(0, section["size"] - 16), -4)
                 if offset >= 0 and len(image) >= offset + n
                 and c.digest(image[offset:offset + n]) == row["rdata_sha256"]]
        if len(sizes) != 1 or sizes[0] != row.get("rdata_size", sizes[0]):
            raise ValueError(f"Unverified compiler table: {row['name']}")
        parts[".rodata"] = dict(address=row["rdata_address"], size=sizes[0],
                                target_sha256=row["rdata_sha256"])
        # An individual match can include zero fill belonging to the next
        # declaration. Use the shorter pin only for a complete pointer table.
        table = tables.get((bank(row), base + offset))
        if table and table["size"] < sizes[0]:
            size = table["size"]
            entries = [(pos, info & 255) for s in sections if s["name"] == ".rel.rodata"
                       for pos, info in struct.iter_unpack("<II", s["data"])]
            if (sorted(entries) == [(pos, 2) for pos in range(0, size, 4)]
                    and c.digest(image[offset:offset + size]) == table["target_sha256"]):
                c.text_overrun(section["data"], size)
                parts[".rodata"].update(size=size, target_sha256=table["target_sha256"])
    return parts


def select(local, support, targets):
    candidates = local + support
    owners, duplicates, conflicts, aliases, missing = c.resolve(candidates)
    if duplicates:
        raise ValueError(f"Duplicate definitions: {duplicates}")
    if any(targets[u.name] == INIT for u in local):
        selected, aliases = c.joint_group([u for u in local if targets[u.name] == MAIN],
                                          [u for u in local if targets[u.name] == INIT])
    else:
        selected = c.select_group(candidates, owners, conflicts, aliases, missing)
    names = {u.name for u in local}
    roots = [u for u in selected if u.name in names]
    group = embedded.support_closure(roots, selected, owners, aliases)
    if c.layout_overlaps(group):
        raise ValueError("Overlapping English PAL allocations")
    return roots, group, aliases, conflicts, missing


def driver_storage(uses, archives):
    light, = uses["GsLIGHTWSMATRIX"]
    draw, = uses["GsDRAWENV"]
    scratch = light + 32
    gpu = archives["LIBGPU.LIB"]["SYS"]
    if (scratch + 336 + 6144 + 32 + 36 != draw or gpu.sections[0xF006].bss != 336
            or gpu.sections[0xF006].data):
        raise ValueError("Unexpected PAL GPU storage")
    uses["gpuScratch"].add(scratch)
    uses["_que"].add(scratch + 336)
    first, = uses["syncResult"]
    if uses["readyResult"] != {first + 8} or uses["endResult"] != {first + 16}:
        raise ValueError("Unexpected PAL CD result buffers")
    for i, name in enumerate(("cdWaitStart", "cdWaitLimit", "cdWaitCount")):
        uses[name].add(first + 24 + 4 * i)


def storage(out, file, bounds, users, archives):
    """Retain only compiled storage with a unique PAL relocation witness."""
    stem = "runtime" if file == MAIN else Path(file).stem.lower() + "_runtime"
    obj = out / (stem + ".o")
    subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-ffreestanding",
                    "-g0", "-fno-common", "-fdata-sections", "-Iinclude", "-DSF_ENGLISH_PAL", "-c",
                    f"link/{stem}.c", "-o", verify.rel(obj)], cwd=c.ROOT, check=True)
    uses = defaultdict(set)
    for unit in users:
        for name, address in unit.references.items():
            uses[name].add(address)
    if file == MAIN:
        driver_storage(uses, archives)
        queue, = uses["mMovementTeleportRequestList"]
        if uses["gWeaponInfo"] != {queue - 0x4C8, queue - 0x4B8}:
            raise ValueError("Unexpected PAL item table views")
        uses["npcItemView"].add(queue - 0x4B8)
        uses["gWeaponInfo"].remove(queue - 0x4B8)
    elf = c.read_elf(obj)
    parts, definitions, remove = {}, {}, []
    for i, section in enumerate(elf["sections"]):
        key, size = section["name"], section["size"]
        if not size or key in (".reginfo", ".MIPS.abiflags"):
            continue
        if section["type"] in (4, 9):
            raise ValueError(f"{stem}: unexpected storage relocation")
        if not section["flags"] & 2:
            continue
        if not key.startswith(".bss.") or section["type"] != 8:
            raise ValueError(f"{stem}: not uninitialized storage: {key}")
        owner = key.removeprefix(".bss.")
        symbols = [s for s in elf["symbols"] if s["section"] == i and s["binding"]]
        if not any(s["name"] == owner and s["value"] == 0 and s["size"] == size for s in symbols):
            raise ValueError(f"Missing storage owner: {owner}")
        if len(uses[owner]) != 1 or None in uses[owner]:
            remove.append(key)
            continue
        address, = uses[owner]
        if (not bounds[0] <= address < address + size <= bounds[1]
                or any(s["value"] + s["size"] > size or uses[s["name"]] != {address + s["value"]}
                       for s in symbols)):
            remove.append(key)
            continue
        parts[key] = (address, size, None)
        definitions.update({s["name"]: address + s["value"] for s in symbols})
    unit = c.Unit(stem, obj, parts, definitions, {}, 0)
    if not parts or c.layout_overlaps([unit]):
        raise ValueError(f"{stem}: empty or overlapping storage")
    if remove:
        subprocess.run(["mipsel-linux-gnu-objcopy", *["-R" + key for key in remove],
                        verify.rel(obj)], cwd=c.ROOT, check=True)
    return unit


def sdk_objects(build, out, resident, movie, base, lib, archives):
    sdk = regional.sdk_manifest(build)
    routines = c.library_routines(lib)
    offset = c.normal_table_offset(lib, resident)
    definitions = {name: address for u in resident for name, address in u.definitions.items()}
    definitions.update({r["name"]: int(r["address"], 16) for r in sdk["functions"]})
    fields = defaultdict(dict)
    for archive, name, symbol, displacement, length in (
            ("LIBGTE.LIB", "MTX_006", "D_801178A8", 0, 784),
            ("LIBC.LIB", "SPRINTF", "D_80117898", 0, 16),
            ("LIBETC.LIB", "VSYNC", "D_80117D70", 16, 24),
            ("LIBETC.LIB", "INTR_VB", "gRevRamUse", 40, 48),
            ("LIBETC.LIB", "INTR_DMA", "gRevRamUse", 88, 48),
            ("LIBETC.LIB", "VMODE", "sf_video_mode_word", 0, 16),
            ("LIBGPU.LIB", "SYS", "GEnv", 0, 296),
            ("LIBCD.LIB", "SYS", "D_8011CEB8", 0, 128),
            ("LIBCD.LIB", "BIOS", "CD_intstr", 32, 540),
            ("LIBCD.LIB", "BIOS", "CD_intstr", 596, 32)):
        module = archives[archive][name]
        owner, = [u for u in resident if symbol in u.definitions]
        fields[archive, name].update(c.sdk_data_refs(module, owner, symbol, displacement, length))
    etc = archives["LIBETC.LIB"]
    for name, ranges in (("VSYNC", [("D_8010BA6C", 16)]),
                         ("INTR", [("D_8010BA7C", 52), ("D_8010BAB0", 56), ("D_8010BAE8", 4)]),
                         ("INTR_DMA", [("D_8010BE84", 44), ("D_8010BEB0", 4)])):
        fields["LIBETC.LIB", name].update(c.diagnostic_refs(name, etc[name].sections, resident, ranges))
    intr, = [r for r in sdk["functions"] if r["name"] == "SetIntrMask"]
    intr_labels = c.interrupt_refs(etc, resident, intr, fields["LIBETC.LIB", "INTR"], regional=True)
    gpu = archives["LIBGPU.LIB"]["SYS"]
    gpu_refs = fields["LIBGPU.LIB", "SYS"]
    gpu_labels = c.gpu_refs(gpu, resident, sdk["functions"], definitions, gpu_refs, regional=True)
    c.common_bindings((lib / "LIBGPU.LIB").read_bytes(), gpu.xdefs, {"_que": (definitions["_que"], 6144)})
    original = sum(len(gpu.sections[k].data) for k in (0xF001, 0xF002, 0xF003))
    for pos in (0, 40, 72):
        expr = ("secbase", 0xF006)
        if pos:
            expr = (("op", 44), ("const", pos), expr)
        gpu_refs[expr] = ("gpuScratch", pos, original + pos)
    fields["LIBCD.LIB", "BIOS"].update(c.bios_refs(archives["LIBCD.LIB"]["BIOS"], resident, definitions))
    english_sdk.load_modules(lib)
    movie_rows = []
    for row in sdk["movie"]:
        name = row["symbol"]
        archive, module, pos, lo, _, _ = next(r for r in c.movie_sdk.RANGES if name in r[5].split())
        start = int(row["target_file_offset"], 16)
        routine = routines.get((archive, module, name))
        if routine and not any(n == name and off == lo + start - english_sdk.BIAS - pos
                               for n, _, off in routine[3].values()):
            raise ValueError(f"Wrong MOVIE SDK offset: {name}")
        movie_rows.append(dict(name=name, symbol=name, size=row["size"], target_sha256=row["target_sha256"],
                               address=hex(base + start), library=archive, module=module,
                               target_file=english_data.FILE))
    exports, pending = [], []
    for i, row in enumerate(sdk["functions"] + movie_rows):
        name = row["name"]
        if i == len(sdk["functions"]):
            definitions.update({n: a for u in movie for n, a in u.definitions.items()})
            definitions.update({r["name"]: int(r["address"], 16) for r in movie_rows})
        routine = routines.get((row["library"], row["module"], name))
        if (name != row["symbol"] or not routine or len(routine[0]) != row["size"]
                or (name == "MemCardCallback" and bank(row) != MAIN)):
            pending.append(name if bank(row) == MAIN else "MovieSDK_" + name)
            continue
        key = row["library"], row["module"]
        refs, labels = fields.get(key, {}), {}
        if name == "sprintf":
            refs, labels = c.sdk_switch(row, archives[key[0]][key[1]], resident, definitions, refs,
                                        ("jtbl_8010B744", 40, 180, 224), regional=True)
        if name == "SetIntrMask":
            labels = intr_labels
        if name == "SetDrawEnv":
            labels = gpu_labels
            code, patches, imports, symbols = routine
            index, = [i for i, entry in symbols.items() if entry == ("_que", 0xF006, None)]
            if index in imports:
                raise ValueError("Conflicting GPU queue import")
            routine = code, patches, imports | {index: "_que"}, symbols
        end = len(gpu.sections[0xF002].data) if key == ("LIBGPU.LIB", "SYS") else None
        asm = c.sdk_assembly(name, routine, definitions, offset, refs, labels, end) if routine[1] else None
        if routine[1] and not asm:
            pending.append(name if bank(row) == MAIN else "MovieSDK_" + name)
            continue
        exports.append((i, row, routine[0], asm))

    def assemble(export):
        i, row, code, asm = export
        if asm:
            return row, c.translated_export(out, i, row, asm)
        return row, c.plain_export(out, i, row, code)

    with ThreadPoolExecutor(verify.JOBS) as pool:
        units = list(pool.map(assemble, exports))
    return units, pending


def covered_data(tracked, linked, targets, files, bases):
    spans = defaultdict(list)
    for unit in linked:
        for key, (start, size, digest) in unit.parts.items():
            if digest and key != ".text":
                spans[targets[unit.name]].append((start, start + size, "data"))
    names = set()
    for file, ranges in spans.items():
        plan = [dict(name=r["name"], address=r["address"], size=r["size"], kind="data",
                     target_sha256=r["target_sha256"], recovered=True) for r in tracked if bank(r) == file]
        if plan:
            names.update(completion.covered(plan, ranges, files[file], bases[file]))
    return {r["name"]: r["size"] for r in tracked if r["name"] in names}


def run(build, images):
    if build["id"] not in english.BUILDS:
        raise ValueError("Expected an English PAL release")
    version = build["version"]
    out = Path(os.path.relpath(c.BUILD / "english-link" / version))
    out.mkdir(parents=True, exist_ok=True)
    audit = out / "audit.json"
    audit.unlink(missing_ok=True)
    inventory = regional.overlay_inventory(build)
    exe, files, _ = read_pair([image_path(images, build, d) for d in (1, 2)], build, inventory)
    code, data, gaps, tracked = layout(build, inventory)
    english_overlays.check_zeros(gaps, files)
    files[MAIN] = exe
    bases = origins(code)
    gp = int(build["startup_gp"], 16)
    for compiler in {r.get("compiler", "gcc-2.7.2-cdk") for r in code}:
        if c.digest((c.ROOT / "local/toolchain" / compiler / "cc1").read_bytes()) != mission_matches.COMPILERS[compiler]:
            raise ValueError(f"Compiler differs: {compiler}")
    rows = {r["name"]: r for r in data + code}
    tables = {(bank(r), r["address"]): r for r in tracked if r["name"].startswith("MainRdataJtbl_")}
    targets = {name: bank(row) for name, row in rows.items()}
    deferred = LEGACY | {english.PARTICLE}

    def prepare(item):
        i, row = item
        file = bank(row)
        base = bases[file]
        if "section" in row or "parts" in row:
            view = {"MainData_8011D13C": "cd_view", "MainData_8011BD98": "callback_view"}.get(row["name"])
            if view:
                obj = out / (view + ".o")
                subprocess.run([*c.CC, "-march=mips1", "-mno-abicalls", "-fno-pic", "-g0",
                                "-ffreestanding", "-fno-zero-initialized-in-bss", "-DSF_ENGLISH_PAL",
                                "-include", row["source_path"], "-c", f"link/{view}.c", "-o", obj], check=True)
            else:
                _, obj = assemble_object(row, out.resolve() / "data")
            parts = {".rodata" if p["section"] == "rdata" else "." + p["section"]: p
                     for p in parts_of(row)}
        else:
            obj = verify.compile_object(row)
            parts = code_parts(row, obj, files[file], base, tables)
        domain = int(row.get("linker_symbols", {}).get("_gp", hex(gp)), 16)
        module = file.startswith("BNR/")
        if domain != gp and not (module and domain == base == embedded.BNR_BASE):
            raise ValueError(f"Unexpected GP: {row['name']}")
        unit = c.prepare(row, obj, parts, out / f"u{i}.o", base, gp=domain,
                         pic_size=len(files[file]) if module else 0)
        return file, domain, unit, module and 7 in embedded.relocation_kinds(unit.path)

    groups = defaultdict(list)
    independent = defaultdict(list)
    with ThreadPoolExecutor(verify.JOBS) as pool:
        for file, domain, unit, uses_gp in pool.map(prepare, enumerate(
                r for r in rows.values() if r["name"] not in deferred)):
            file = MAIN if file == INIT else file
            groups[file, domain if uses_gp else gp].append(unit)
            if file.startswith("BNR/") and not uses_gp:
                independent[file].append(unit)

    bounds = {MAIN: (0x8011F558, bases["BIN/MENU.OVL"])}
    if any(exe[bounds[MAIN][0] - bases[MAIN]:bounds[MAIN][1] - bases[MAIN]]):
        raise ValueError("Nonzero MAIN BSS")
    for file in (INIT, "BIN/MENU.OVL", "BIN/MOVIE.OVL", "BIN/TITLE.OVL"):
        start, stop = gaps[file][-1]
        if stop != len(files[file]):
            raise ValueError(f"Unverified zero suffix: {file}")
        bounds[file] = bases[file] + start, bases[file] + stop
    users = [u for units in groups.values() for u in units]
    lib = Path(os.environ.get("SF_PSYQ_LIB", c.ROOT / "local/inputs/psyq44/LIB"))
    archives = {name: {m.name: m.obj for m in c.psyq_lib.parse_lib((lib / name).read_bytes())}
                for name in ("LIBGTE.LIB", "LIBC.LIB", "LIBGPU.LIB", "LIBETC.LIB", "LIBCD.LIB")}
    for file, span in bounds.items():
        runtime = storage(out, file, span, users, archives)
        targets[runtime.name] = file
        groups[MAIN if file == INIT else file, gp].append(runtime)
    resident = groups[MAIN, gp]
    sdk, pending = sdk_objects(build, out, resident, groups[english_data.FILE, gp], bases[english_data.FILE],
                               lib, archives)
    parent, = [u for u in resident if u.name == "MainData_8011BD98"]
    resident.remove(parent)
    for first, stop in (("D_8011BD98", "__heapbase"), ("D_8011CE58", "D_8011CE98"),
                        ("D_8011CE98", "D_8011CEB8"), ("D_8011CEB8", "D_8011CF9C"), ("D_8011CFBC", None)):
        fragment = c.independent_data(out, parent, rows[parent.name], first, stop)
        resident.append(fragment)
        targets[fragment.name] = MAIN
    deferred.add(parent.name)
    for row, unit in sdk:
        targets[unit.name] = bank(row)
        groups[bank(row), gp].append(unit)
        code.append(row)
    deferred.update(pending)
    results = {}
    covered = {}
    support = []
    for file, domain in sorted(groups, key=lambda key: key[0] != MAIN):
        local = groups[file, domain]
        c.share_constants(local)
        c.disambiguate(local, c.resolve(local)[2])
        imports = support if domain == gp else independent[file] + independent[MAIN]
        roots, group, aliases, conflicts, missing = select(local, imports, targets)
        label = f"{Path(file).stem}_{domain:x}"
        measured = {u.name for u in roots}

        def inputs(name):
            target = targets[name]
            return (files[target],), bases[target], bounds.get(target), name in measured

        if roots:
            status, expected = c.link(out, group, aliases, label, gp=domain, pack_runs=True)
            if status:
                raise ValueError(f"Joint link failed: {out / (label + '.log')}")
            c.verify_sections(out / (label + ".elf"), expected, inputs)
            covered.update(covered_data(tracked, roots, targets, files, bases))
        if file == MAIN:
            support = roots
            independent[MAIN] = [u for u in roots if 7 not in embedded.relocation_kinds(u.path)]
        results[label] = dict(linked=sorted(measured), dependencies=sorted(
            u.name for u in group if u.name not in measured), conflicts=conflicts, missing=missing,
            blocked=sorted(u.name for u in local if u.name not in measured))
    linked = {name for group in results.values() for name in group["linked"]}
    totals = {}
    for scope in (MAIN, "overlays"):
        functions = [r for r in code if r["name"] in linked and (bank(r) == MAIN) == (scope == MAIN)]
        size = sum(r["size"] if not bank(r).startswith("BNR/") else sum(
            hi - lo for lo, hi in mission_matches.allocation(r)) for r in functions)
        initialized = sum(covered[r["name"]] for r in tracked if r["name"] in covered
                          and (bank(r) == MAIN) == (scope == MAIN))
        totals[scope] = dict(functions=len(functions), code=size, data=initialized)
    report = dict(version=version, executable_sha256=c.digest(exe), totals=totals,
                  deferred=sorted(deferred), groups=results, linked_data=covered)
    audit.write_text(json.dumps(report, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(version, totals, flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", choices=sorted(english.BUILDS))
    parser.add_argument("--images", type=Path, default=c.BUILD / "pal-overlay-images")
    args = parser.parse_args()
    for release in [args.build] if args.build else sorted(english.BUILDS):
        run(regional.build_entry(release), args.images)
