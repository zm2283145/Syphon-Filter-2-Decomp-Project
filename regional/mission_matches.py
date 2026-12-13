"""Regional source matches for embedded missions and BNR modules.

Rows inherit the pinned US source, flags and exact allocation. Regional binding
uses a per-payload-set linker map and separate per-function hashes. No US load
address or masked comparison grants credit. Use --retail before report staging.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "tools"))
import bnr_storage
from bootstrap_matching import unit_dir
from elf32 import function_bytes, read_elf, write_text_elf
from match_shared import (alignment_pad_ok, compile_function, linker_script, rdata_address,
                          relative, sha, source_body, text_bytes)
from overlay_progress import mission_functions
import overlay_report
import mission_data
import standalone_data

LEDGER = HERE / "mission_matches.json"
OUTPUT = ROOT / "local/build/regional-mission"


def digest(value):
    return sha(json.dumps(value, sort_keys=True, separators=(",", ":")).encode())


def load(path):
    def unique(pairs):
        obj = dict(pairs)
        if len(obj) != len(pairs):
            raise ValueError("Duplicate mission ledger key")
        return obj
    return json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique)


def placements(inventory, version):
    """Bind every occurrence to one logical payload per module name."""
    m = inventory["mission"]
    out = {}
    for disc, layout in enumerate(m["discs"][version], 1):
        for path, key in m["layouts"][layout].items():
            for member, ref in m["fogs"][key].items():
                kind, name = member.split("/", 1)
                if kind == "bnr":
                    file = "BNR/" + name
                elif kind == "fog_overlay" and "BIN/" + name not in inventory["standalone"]:
                    file = "MISSION/" + name
                else:
                    continue
                row = m["placements"][ref]
                payload = row.get("logical_prefix", {}).get("sha256", row["payload"])
                out[disc, path, member] = (file, payload, row["payload"])
    return out


def files_for(inventory, version):
    files = {}
    for file, payload, _ in placements(inventory, version).values():
        if files.setdefault(file, payload) != payload:
            raise ValueError(f"{version}: inconsistent copies of {file}")
    if len(set(files.values())) != len(files):
        raise ValueError(f"{version}: duplicate logical module aliases")
    return files


def allocation(row):
    lo = int(row["target_file_offset"], 16)
    hi = lo + row["size"]
    if row["name"] == bnr_storage.OWNER:
        return [(lo, bnr_storage.START), (bnr_storage.END, hi)]
    return [(lo, hi)]


def family(row):
    return "bnr" if row["target_file"].startswith("BNR/") else "mission"


def coverage(rows, units):
    """A byte must have one physical owner, including both sides of the copy slot."""
    owned = {}
    for row in rows:
        key = family(row), row["target_file_sha256"]
        for lo, hi in allocation(row):
            if not any((f, h, section) == (*key, "code") and off <= lo < hi <= off + size
                       for (f, h, section, off), (size, _) in units.items()):
                raise ValueError(f"Unreviewed regional allocation: {row['name']}")
            old = owned.setdefault(key, [])
            if any(lo < end and start < hi for start, end in old):
                raise ValueError(f"Duplicate regional allocation: {row['name']}")
            old.append((lo, hi))
    # Full coverage is mandatory. Never silently remove an unrebuilt gap.
    if sum(hi - lo for spans in owned.values() for lo, hi in spans) != sum(
            size for (_, _, section, _), (size, _) in units.items() if section == "code"):
        raise ValueError("Incomplete regional mission/BNR coverage")


def expand(build, inventory, ledger=None):
    version = build["version"]
    ledger = load(LEDGER) if ledger is None else ledger
    entry = ledger["builds"][version]
    group = ledger["groups"][entry["group"]]
    files = files_for(inventory, version)
    if (ledger.get("schema_version") != 1 or entry["exe"] != build["executable_sha256"]
            or digest(group) != entry["group"] or digest(files) != group["payloads"]):
        raise ValueError(f"{version}: wrong executable or module group")
    if set(group["tables"]) != {"MultiPlayerWpnSnd"}:
        raise ValueError("Unexpected mission table manifest")
    aliases = {}
    for old, new in group["values"].items():
        if (not re.fullmatch(r"0x[0-9A-Fa-f]{8}", old) or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", new)
                or aliases.setdefault(int(old, 16), int(new, 16)) != int(new, 16)):
            raise ValueError("Invalid or conflicting regional symbol aliases")
    if len(set(aliases.values())) != len(aliases):
        raise ValueError("Distinct symbol addresses collapsed to one regional address")
    us = {row["name"]: row for row in mission_functions()}
    if set(group["hashes"]) != set(ledger["us_rows"]) or not set(group["hashes"]) <= set(us):
        raise ValueError("Missing regional mission rows")
    rows, used = [], set()
    for name, pin in sorted(ledger["us_rows"].items()):
        row = us[name]
        source = source_body(ROOT / row["source_path"], name)
        if (digest(row) != pin["row"] or sha(source.replace("\r\n", "\n").encode()) != pin["source"]
                or not re.fullmatch("[0-9a-f]{64}", group["hashes"][name])):
            raise ValueError(f"{version}: stale source, flags or target: {name}")
        # Omit US declarations with no relocation. Check this against the object.
        unused = pin.get("unused", [])
        symbols = row.get("linker_symbols", {})
        if len(set(unused)) != len(unused) or not set(unused) <= set(symbols) or "_gp" in unused:
            raise ValueError(f"{name}: invalid unused declaration")
        used.update(v for k, v in symbols.items() if k not in unused)
        mapped = {k: group["values"][v] for k, v in symbols.items() if k not in unused}
        base = 0x80180000 if family(row) == "bnr" else int(group["anchor"], 16)
        for key, value in mapped.items():
            old = int(symbols[key], 16)
            if ((family(row) == "bnr" and 0x80180000 <= old < 0x80190000 and value != symbols[key])
                    or (key == "_gp" and old != 0x80180000 and value != build["startup_gp"])):
                raise ValueError(f"{name}: module base or GP moved")
        # US reference notes and run-time address evidence are specific to that build.
        out = {k: row[k] for k in ("name", "source_path", "target_file", "target_file_offset",
                                   "size", "compiler", "compiler_extra_flags", "assembler_flags",
                                   "unowned_alignment_pad") if k in row}
        out.update(address=f"0x{base + int(row['target_file_offset'], 16):08X}",
                   linker_symbols=mapped, target_sha256=group["hashes"][name],
                   target_file_sha256=files[row["target_file"]])
        if "rdata_address" in row:
            address, target = group["tables"][name]
            if (name != "MultiPlayerWpnSnd" or row["target_file"] != "MISSION/ARENA1.OVL"
                    or int(address, 16) != base + 0x40 or not re.fullmatch("[0-9a-f]{64}", target)):
                raise ValueError("Unexpected regional mission table address")
            out.update(rdata_address=address, rdata_sha256=target)
        rows.append(out)
    units, _ = overlay_report.plan(inventory, version)
    if used != set(group["values"]):
        raise ValueError("Unused regional mission symbol addresses")
    arena = files["MISSION/ARENA1.OVL"]
    if units.get(("mission", arena, "data", 0x40)) != (80, group["tables"]["MultiPlayerWpnSnd"][1]):
        raise ValueError("Regional ARENA1 switch table pin differs from reviewed scope")
    coverage(rows, units)
    return rows


def full_rows(build, inventory):
    code = expand(build, inventory)
    plan, _ = overlay_report.plan(inventory, build["version"])
    objects = load(ROOT / "config/overlay_data_objects.json")
    rows = (code + mission_data.expand(code, plan, objects)
            + standalone_data.expand(build, inventory, objects))
    if len({r["name"] for r in rows}) != len(rows):
        raise ValueError("Duplicate regional overlay owner")
    return rows


def retail_files(build, inventory, images, *, include_standalone=False):
    from overlay_inventory import disc_payloads, image_path
    version = build["version"]
    pending = placements(inventory, version)
    files = {}

    def observe(kind, path, name, data, logical=None):
        key = disc, path, kind + "/" + name
        if key not in pending:
            if kind == "bnr" or (kind == "fog_overlay" and "BIN/" + name not in inventory["standalone"]):
                raise ValueError(f"{version}: unexpected module {key}")
            return
        file, payload, whole = pending.pop(key)
        if sha(data) != whole:
            raise ValueError(f"{version}: whole allocation differs: {file}")
        if payload != whole:
            if not logical or not data.startswith(logical):
                raise ValueError(f"{version}: missing logical module prefix: {file}")
            data = logical
        if sha(data) != payload or files.setdefault(file, data) != data:
            raise ValueError(f"{version}: logical payload differs: {file}")

    for disc in (1, 2):
        resident = disc_payloads(image_path(images, build, disc), build, disc, inventory["standalone"], observe)
        if include_standalone:
            for name, data in resident.items():
                if files.setdefault("BIN/" + name, data) != data:
                    raise ValueError(f"{version}: standalone copies differ for {name}")
    if pending:
        raise ValueError(f"{version}: missing mission/BNR copies")
    units, _ = overlay_report.plan(inventory, version)
    by_hash = {sha(data): data for data in files.values()}
    for (kind, key, section, start), (size, pin) in units.items():
        if (include_standalone or kind != "standalone") and sha(by_hash[key][start:start + size]) != pin:
            raise ValueError(f"{version}: reviewed {section} hash differs: {key}")
    if include_standalone:
        standalone_data.verify_retail(build, inventory, files)
    return files


def verify_link(row, elf, obj, target=None):
    """Check linked allocation, alignment, table and every used external."""
    name, size = row["name"], row["size"]
    parsed = read_elf(obj)
    syms = parsed["symbols"]
    ext = {syms[info >> 8]["name"] for sec in parsed["sections"] if sec["type"] == 9
           for _, info in struct.iter_unpack("<II", sec["data"])
           if syms[info >> 8]["section"] == 0} - {""}
    if ext != set(row["linker_symbols"]) - {"_gp"}:
        raise ValueError(f"{name}: external relocation map differs")
    linked = read_elf(elf)
    funcs = [s for s in linked["symbols"] if s["type"] == 2]
    compiled = function_bytes(elf, name)
    if (linked["type"] != 2 or len(funcs) != 1 or funcs[0]["value"] != int(row["address"], 16)
            or len(compiled) != size or sha(compiled) != row["target_sha256"]
            or text_bytes(elf) != compiled + bytes(-size % 16)
            or ("unowned_alignment_pad" in row and not alignment_pad_ok(
                text_bytes(elf), size, row["unowned_alignment_pad"]))):
        raise ValueError(f"{name}: linked code, address or fill differs")
    if name == bnr_storage.OWNER:
        bnr_storage.verify_object(linked, compiled)
    start = int(row["target_file_offset"], 16)
    if target is not None and (sha(target) != row["target_file_sha256"]
                               or target[start:start + size] != compiled):
        raise ValueError(f"{name}: retail allocation differs")
    tables = [sec for sec in linked["sections"] if sec["name"] == ".rdata" and sec["size"]]
    if rdata_address(row) is None and tables:
        raise ValueError(f"{name}: undeclared regional table")
    if rdata_address(row) is not None:
        from build_progress import linked_switch_table
        table = linked_switch_table({
            "owner": name, "name": name + "_rdata", "owner_address": int(row["address"], 16),
            "owner_size": size, "owner_sha256": row["target_sha256"], "address": rdata_address(row),
            "size": 80, "target_sha256": row["rdata_sha256"],
        }, elf)
        if target is not None and target[0x40:0x90] != table:
            raise ValueError(f"{name}: regional table differs")
    return compiled


def link_task(job):
    """Compile the inherited US body once per invocation. Relink each version."""
    rows, targets = job
    obj = asm = None
    for version, row in rows:
        name = row["name"]
        address = int(row["address"], 16)
        directory = OUTPUT / version / unit_dir(name)
        directory.mkdir(parents=True, exist_ok=True)
        c, pp, ld, elf = (directory / ("function." + suffix) for suffix in ("c", "i", "ld", "elf"))
        if obj is None:
            obj, asm = directory / "function.o", directory / "function.s"
            c.write_text('#include "sf/recovered.h"\n' + source_body(ROOT / row["source_path"], name)
                         + "\n", encoding="utf-8")
            subprocess.run(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
                            "-Iinclude", relative(c), "-o", relative(pp)], cwd=ROOT, check=True)
            compile_function(row, pp, asm, ld, obj, elf, address, name)
        else:
            ld.write_text(linker_script(address, name, row["linker_symbols"],
                                         asm.read_text(), rdata_address(row)), encoding="utf-8")
            subprocess.run(["mipsel-linux-gnu-ld", "-T", relative(ld), "-e", name, "-o",
                            relative(elf), relative(obj)], cwd=ROOT, check=True)
        target = targets[version][row["target_file"]] if targets else None
        compiled = verify_link(row, elf, obj, target)
        if target is not None:
            start = int(row["target_file_offset"], 16)
            # The two sides of RAIN's inline writable slot are one function.
            spans = allocation(row)
            new = b"".join(compiled[a - start:b - start] for a, b in spans)
            old = b"".join(target[a:b] for a, b in spans)
            write_text_elf(directory / "base.elf", new, address, name)
            write_text_elf(directory / "target.elf", old, address, name)


COMPILERS = {
    "gcc-2.7.2-cdk": "90db2db7bcfe372244ca4d9785a7bfbf7613d711f69ee3bfe6c91d82a85e611d",
    "gcc-2.7.2-psx": "0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f",
    "gcc-2.8.1-psx": "1a48ec5ac87a146a074a9d66d7a67734a4d1ad56553d02d91e8b71c7fecc2d52",
}


def binding(build, inventory, rows):
    inputs = ("src/data/overlay/mission_ids.h", "regional/standalone_data.py",
              "config/overlay_functions.json", "config/movie_data_globals.json",
              "config/matching_toolchain.json", "tools/maspsx_adapter.py", "tools/match_shared.py",
              "tools/bnr_storage.py", "tools/build_progress.py", "tools/elf32.py",
              "config/mission_overlay_scope.json", "config/overlay_data_objects.json",
              "tools/match_overlay_data.py", "tools/overlay_progress.py", "regional/mission_data.py",
              "include/sf/recovered.h", "include/sf/psx_inline.h", "regional/mission_matches.py")
    paths = [ROOT / path for path in inputs] + sorted((ROOT / "tools/ps1_compat").glob("*.h"))
    paths.extend(ROOT / f"config/title_{stem}_data.json" for stem, _, _ in standalone_data.TITLE_OBJECTS)
    paths.extend(ROOT / r["source_path"] for r in rows if "section" in r and "owner" not in r)
    return {"version": build["version"], "exe": build["executable_sha256"],
            "rows_sha256": digest(rows), "ledger_sha256": digest(load(LEDGER)),
            "inventory_sha256": digest(inventory),
            "tool_inputs_sha256": digest({path.relative_to(ROOT).as_posix(): sha(
                path.read_bytes().replace(b"\r\n", b"\n")) for path in paths})}


def metadata(row):
    category = "regional_overlay_data" if "section" in row else family(row) + "_overlay_code"
    return {"source_path": row["source_path"], "progress_categories": [category]}


def expected(rows):
    """Validate all fields of the staged objdiff output without local retail bytes."""
    units = []
    for row in rows:
        if "section" in row:
            size = str(row["size"])
            totals = {"total_data": size, "matched_data": size}
            units.append({"name": overlay_report.PREFIX + row["name"], "metadata": metadata(row),
                          "measures": overlay_report.measures([{"measures": totals}]),
                          "sections": [{"name": ".data", "size": size, "fuzzy_match_percent": 100.0,
                                        "metadata": {}}]})
            continue
        size = str(sum(b - a for a, b in allocation(row)))
        section = {"name": ".text", "size": size, "fuzzy_match_percent": 100.0, "metadata": {}}
        totals = {"total_code": size, "matched_code": size, "total_functions": 1, "matched_functions": 1}
        units.append({"name": overlay_report.PREFIX + row["name"], "metadata": metadata(row),
                      "measures": overlay_report.measures([{"measures": totals}]),
                      "sections": [section],
                      "functions": [dict(section, name=row["name"], address="0")]})
    return units


def accepted(build, inventory, *, retail):
    """Require a current compiler receipt, plus actual objdiff rows for report staging."""
    rows = full_rows(build, inventory)
    directory = OUTPUT / build["version"]
    receipt = binding(build, inventory, rows)
    options = ["retail.json"] if retail else ["verified.json", "retail.json"]
    if not any((directory / name).is_file() and load(directory / name) == receipt for name in options):
        raise ValueError(f"{build['version']}: run regional/mission_matches.py"
                         + (" --retail" if retail else "") + " to verify mission matches")
    if retail:
        units = load(directory / "report.json")["units"]
        if units != expected(rows):
            raise ValueError("Staged mission objdiff report differs")
        return units


def compare(directory, rows):
    units = [{"name": overlay_report.PREFIX + row["name"], "metadata": metadata(row),
              "base_path": unit_dir(row["name"]) + "/base.elf",
              "target_path": unit_dir(row["name"]) + "/target.elf"} for row in rows]
    (directory / "objdiff.json").write_text(json.dumps({
        "units": units, "progress_categories": overlay_report.CATEGORIES}), encoding="utf-8")
    output = directory / "report.json"
    subprocess.run([ROOT / "local/toolchain/objdiff-cli", "report", "generate", "-p", directory,
                    "-o", output, "-f", "json-pretty"], cwd=ROOT, check=True)
    return load(output)["units"]


def verify(builds, retail=False, images=ROOT / "local/build/pal-overlay-images"):
    inventory = load(HERE / "overlay_inventory.json")
    selected = {b["version"]: full_rows(b, inventory) for b in builds}
    code = {v: [r for r in rows if "section" not in r] for v, rows in selected.items()}
    data = {v: [r for r in rows if "section" in r] for v, rows in selected.items()}
    if not selected or len(selected) != len(builds):
        raise ValueError("Expected distinct registered mission builds")
    for compiler in {row.get("compiler", "gcc-2.7.2-cdk") for row in next(iter(selected.values()))}:
        if sha((ROOT / "local/toolchain" / compiler / "cc1").read_bytes()) != COMPILERS[compiler]:
            raise ValueError(f"{compiler}: compiler differs")
    if retail and sha((ROOT / "local/toolchain/objdiff-cli").read_bytes()) != load(
            ROOT / "config/matching_toolchain.json")["objdiff"]["linux"]["sha256"]:
        raise ValueError("Unexpected regional objdiff tool")
    targets = {b["version"]: retail_files(b, inventory, images, include_standalone=True) for b in builds} if retail else {}
    tasks = [(list(zip(selected, group)), targets) for group in zip(*code.values(), strict=True)]
    with ThreadPoolExecutor(int(os.environ.get("SF_REGIONAL_JOBS", "4"))) as pool:
        list(pool.map(link_task, tasks))
        mission_data.verify(data, targets, OUTPUT, pool)
    for build in builds:
        version = build["version"]
        rows = selected[version]
        directory = OUTPUT / version
        receipt = binding(build, inventory, rows)
        if retail:
            units = compare(directory, rows)
            if units != expected(rows):
                raise ValueError(f"{version}: mission objdiff units differ")
        path = directory / ("retail.json" if retail else "verified.json")
        path.write_text(json.dumps(receipt, indent=2) + "\n", encoding="utf-8")
        print(f"{version}: {len(code[version])} code and {len(data[version])} data allocations verified")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    parser.add_argument("--retail", action="store_true")
    parser.add_argument("--images", type=Path, default=Path("local/build/pal-overlay-images"))
    parser.add_argument("--build", action="append")
    args = parser.parse_args()
    if not args.worker:
        from bootstrap_matching import bootstrap, linux_run
        bootstrap()
        if os.name == "nt":
            linux_run(["python3", "regional/mission_matches.py", "--worker", *sys.argv[1:]])
            return
    builds = load(HERE / "versions.json")["builds"]
    selected = [b for b in builds if not args.build or b["id"] in args.build or b["version"] in args.build]
    if args.build and set(args.build) - {key for b in builds for key in (b["version"], b["id"])}:
        parser.error("unknown regional build")
    verify(selected, args.retail, ROOT / args.images)


if __name__ == "__main__":
    main()
