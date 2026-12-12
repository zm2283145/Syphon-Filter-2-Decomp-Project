"""Bind initialized mission objects to PAL payloads and link at their own load addresses."""

from collections import defaultdict

from bootstrap_matching import unit_dir
from build_progress import linked_switch_table
from elf32 import write_data_elf
from match_overlay_data import assemble_object, link_object
from match_shared import sha
from overlay_progress import mission_data_units, mission_scopes, mission_switch_unit, mission_functions


def expand(code, plan, objects):
    """Use the reviewed C ownership and the base established by this build's code."""
    modules = {}
    for row in code:
        file = row["target_file"]
        if file.startswith("MISSION/"):
            base = int(row["address"], 16) - int(row["target_file_offset"], 16)
            binding = base, row["target_file_sha256"]
            if modules.setdefault(file, binding) != binding:
                raise ValueError(f"Inconsistent regional mission binding: {file}")
    targets = {(h, off): value for (family, h, kind, off), value in plan.items()
               if (family, kind) == ("mission", "data")}
    owners = {row["name"]: row for row in objects["objects"]}
    if len(owners) != len(objects["objects"]):
        raise ValueError("Duplicate object name")
    rows = []
    for overlay in mission_scopes():
        if not overlay["data"]:
            continue
        file = overlay["file"]
        base, payload = modules[file]
        units = mission_data_units(overlay, objects)
        if "compiler_rdata" in overlay:
            units.append(mission_switch_unit(overlay, mission_functions()))
        for unit in units:
            name, offset = unit["name"], unit["file_offset"]
            target = targets.pop((payload, offset), None)
            if not unit["recovered"] or not target or target[0] != unit["size"]:
                raise ValueError(f"{name}: missing or misbound regional data")
            address = base + offset
            if "owner" in unit:
                owner, = [r for r in code if r["name"] == unit["owner"] and r["target_file"] == file]
                if (int(owner["rdata_address"], 16) != address or owner["rdata_sha256"] != target[1]
                        or owner["source_path"] != unit["source_path"]):
                    raise ValueError(f"{name}: incorrect switch owner")
                row = dict(name=name, source_path=unit["source_path"], size=unit["size"],
                           owner=owner["name"], owner_address=int(owner["address"], 16),
                           owner_sha256=owner["target_sha256"], owner_size=owner["size"],
                           address=address, section="rdata")
            else:
                obj = owners[name]
                if obj["external_symbols"] or obj.get("gp_size", 0):
                    raise ValueError(f"{name}: unsupported external binding or GP")
                if name not in ("Moscow2Fog", "Moscow3Fog") and target[1] != unit["target_sha256"]:
                    raise ValueError(f"{name}: changed regional constant")
                delta = address - int(obj["address"], 16)
                symbols = {k: hex(int(v, 16) + delta) for k, v in obj["symbols"].items()}
                row = dict(obj, address=hex(address), symbols=symbols)
            rows.append(dict(row, target_file=file, target_file_sha256=payload,
                             target_file_offset=hex(offset), target_sha256=target[1]))
    if targets or len({row["name"] for row in code + rows}) != len(code) + len(rows):
        raise ValueError("Unowned regional mission data or ambiguous source names")
    return rows


def check(row, compiled, directory, files):
    name = row["name"]
    if len(compiled) != row["size"] or sha(compiled) != row["target_sha256"]:
        raise ValueError(f"{name}: linked mission data differs")
    if files is not None:
        blob = files[row["target_file"]]
        start = int(row["target_file_offset"], 16)
        target = blob[start:start + row["size"]]
        if sha(blob) != row["target_file_sha256"] or target != compiled:
            raise ValueError(f"{name}: physical data allocation differs")
        folder = directory / unit_dir(name)
        folder.mkdir(exist_ok=True, parents=True)
        write_data_elf(folder / "base.elf", compiled)
        write_data_elf(folder / "target.elf", target)


def verify(selected, targets, output, pool):
    """Assemble once per source and link once per distinct address within this invocation."""
    jobs = defaultdict(list)
    for version, rows in selected.items():
        for row in rows:
            if "owner" in row:
                directory = output / version
                elf = directory / unit_dir(row["owner"]) / "function.elf"
                check(row, linked_switch_table(row, elf), directory, targets.get(version))
            else:
                jobs[row["source_path"]].append((version, row))

    def task(group):
        folder = output / "data"
        assembly, obj = assemble_object(group[0][1], folder)
        cache = {}
        for version, row in group:
            key = (row["name"], row["address"], row["section"], row["size"],
                   tuple(sorted(row["symbols"].items())),
                   tuple(sorted(row["external_symbols"].items())))
            if key not in cache:
                built = link_object(row, folder / row["address"], assembly, obj)
                cache[key] = built[row["name"]]
            check(row, cache[key], output / version, targets.get(version))

    list(pool.map(task, jobs.values()))
