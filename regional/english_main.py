"""PAL MAIN data and script owners. Each revision is verified independently."""

from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import struct
import subprocess

from bootstrap_matching import ROOT, unit_dir
from elf32 import write_data_elf
from level_script_asm import assemble, disassemble
from level_script_progress import level_scripts, level_script_categories
from main_data_progress import main_data_categories, main_data_membership, main_data_objects, retail_slice
from match_overlay_data import assemble_object, link_object, parts_of
from match_shared import rdata_bytes, rdata_matches, sha
import english
import localized
import localized_main
from english_overlays import summarize
from mission_matches import digest, load
import overlay_report

HERE = Path(__file__).resolve().parent
OUT = ROOT / "local/build/english-main"
PINS = HERE / "english_main.json"
PREFIX = "EnglishData_"
# Two three-byte alignment gaps follow the long and short level-name strings.
ALIGNMENT = ((0x80109221, 0x80109224), (0x8011F115, 0x8011F118))
VARIANTS = {
    "MainData_8011BD98": ("cd_data", 32),
    "MainData_8011E014": ("stack_data", -32),
    "MainSdata_8011EC64": ("gp_data", 8),
    "MainSdata_8011F04C": ("sdata_8011F04C", 0),
    "MainSdata_8011F11C": ("sdata_8011F11C", 0),
}
# Runtime storage follows the startup clear and the overlay load maps. Keep
# ranges narrow. No symbol is resolved by looking at the table being built.
RUNTIME = {
    0xCC: (0x8011F904, 0x8011FA4C, 0x80120604),
    0x234: (0x8012E18C, 0x8012E29C, 0x8012E34C, 0x80136028, 0x80141A10),
    0x230: (0x8014B980, 0x8014B998, 0x8014BA5C, 0x8014BB70, 0x8014BB78,
            0x8014BC54, 0x8014C140, 0x8014C16C, 0x8014C2A4, 0x8014C654),
    0x240: (0x80163008,),
}
EXTERNALS = {old: old + delta for delta, group in RUNTIME.items() for old in group}


def placement(address):
    """Map US initialized symbols, including the two moved GP boundaries."""
    if 0x8001D170 <= address < 0x8001D17C:
        return address + 0x38
    if 0x80099780 <= address < 0x80099788:
        return address + 0xD0
    if 0x800BE254 <= address < 0x800BE3D4 or 0x800ECA5C <= address < 0x800EFC6C:
        return address + 0x8C
    if 0x801087DC <= address < 0x8011F48C:
        # Eight counter words moved from after _ramsize to before the video mode.
        if 0x8011E01C <= address < 0x8011E03C:
            return 0x8011CFFC + (address - 0x8011E01C)
        if 0x8011CF38 <= address < 0x8011E01C:
            return address + 0xE4
        if address >= 0x8011EE74:
            return address + 0xCC
        if address >= 0x8011EE1C:
            return address + 0xC8
        return address + 0xC4
    raise ValueError(f"Unknown MAIN data location {address:#x}")


def resolver(functions, shift=lambda x: x):
    routines = {int(row["us_address"], 16): row for row in functions
                if row.get("us_address") and not row.get("target_file")}

    def resolve(value):
        address = int(value, 16)
        if address in EXTERNALS:
            return shift(EXTERNALS[address])
        if address == 0x800E8000:  # Packed SPU constant, not a relocation.
            return address
        if address >= 0x801087DC or 0x800ECA5C <= address < 0x800EFC6C:
            return shift(placement(address))
        if address in routines:
            return int(routines[address]["address"], 16)
        # Interior switch labels in the same rebuilt routine. The variant
        # MainLoop table is taken directly from the PAL compiler output.
        start, = [a for a, r in routines.items() if a < address < a + r["size"]]
        return int(routines[start]["address"], 16) + address - start

    return resolve


def relocate(row, resolve):
    name = row["name"]
    obj = dict(row)
    if "parts" in row:
        obj["parts"] = [dict(p, address=hex(placement(int(p["address"], 16)))) for p in row["parts"]]
    else:
        obj["address"] = hex(placement(int(row["address"], 16)))
    if name in VARIANTS:
        source, delta = VARIANTS[name]
        obj["source_path"] = f"regional/src/english_{source}.c"
        obj["size"] += delta
    obj["symbols"] = {k: hex(placement(int(x, 16))) for k, x in row["symbols"].items()}
    if name == "MainData_8011BD98":
        obj["symbols"].update(palCounterRegisters="0x8011cffc", sf_video_mode_word="0x8011d01c",
                              palVideoReserved="0x8011d020")
    if name == "MainSdata_8011EC64":
        obj["symbols"].update(palGpWord_8011EEE0="0x8011eee0", palMatrixWords="0x8011eee4",
                              palGpWord_8011EF3C="0x8011ef3c")
    obj["external_symbols"] = {k: hex(resolve(x)) for k, x in row["external_symbols"].items()}
    return obj


def script_keys(row):
    return [({1: 1, 3: 2}[x["disc"]], x["fog"], x["entry"]) for x in row["instances"]]


def scripts(build, pins):
    variants = {"AIRBASEX", "CHINBOSS"}
    if build["id"] == "pal-e-1.1":
        variants.update(("TRAIN", "TRAIN2"))
    for row in level_scripts():
        name = row["id"]
        variant = name in variants
        target = pins[name] if variant else row
        folder = "regional/scripts/english" if variant else "src/scripts"
        yield dict(name="Script_" + name, size=target["size"], target_sha256=target["sha256"],
                   section="script", source_path=f"{folder}/{name}.ss", keys=script_keys(row))


def layout(build):
    local = localized_main.Layout(build) if build["id"] in localized.BUILDS else None
    shift = local.shift if local else lambda x: x
    version = build["version"]
    pins = load(PINS)
    functions = load(HERE / f"{version}.json")["functions"]
    sdk = load(HERE / "sdk" / f"{version}.json")["functions"]
    resolve = resolver(functions + sdk, shift)
    loop, = [f for f in functions if f["name"] == "MainLoop"]
    objects, rows = [], []
    for row in load(ROOT / "config/main_data_objects.json")["objects"]:
        if local and row["name"] == "MainRdataJtbl_8010AD98":
            # The old triple switch is replaced by two consecutive compiler tables.
            for name, size in zip(localized_main.TEXT_TABLES, (880, 336), strict=True):
                f, = [f for f in functions if f["name"] == name]
                rows.append(dict(name="MainRdata_" + name, address=int(f["rdata_address"], 16),
                                 source_path=f["source_path"], section="rdata", size=size,
                                 target_sha256=f["rdata_sha256"]))
            continue
        if row["name"] == "MainRdataJtbl_80108AB8":
            obj = dict(row, address=hex(placement(int(row["address"], 16))),
                       source_path=loop["source_path"])
        else:
            obj = relocate(row, resolve)
            objects.append(obj)
        if local:
            local.relocate(obj)
        for p in parts_of(obj):
            target = (local.pins if local else pins["main"]).get(p["unit"], p["target_sha256"])
            rows.append(dict(name=p["unit"], source_path=obj["source_path"], section=p["section"],
                             address=int(p["address"], 16), size=p["size"], target_sha256=target))
    scope = load(HERE / "scopes" / f"{version}.json")["main"]
    for tag in main_data_objects():
        if tag["section"] != "sdk":
            continue
        old = int(tag["address"], 16)
        export, = [r for r in sdk if int(r.get("us_address", "0"), 16) == old + 8]
        address = int(export["address"], 16) - 8
        record, = [q for q in scope["exclusions"] if int(q["start"], 16) == address]
        if (record["size"], record["sha256"]) != (8, tag["target_sha256"]):
            raise ValueError("SDK signature differs from reviewed exclusion")
        rows.append(dict(tag, address=address))
    check_scope(rows, scope, local)
    rows.extend(local.scripts(version, level_scripts(), script_keys) if local else scripts(build, pins["scripts"]))
    return objects, loop, rows


def check_scope(rows, scope, local=None):
    """Cover all initialized ranges exactly once and never claim alignment."""
    exclusions = [(int(r["start"], 16), int(r["end"], 16)) for r in scope["exclusions"]]
    spans = alignment(local)
    embedded = []
    for row in rows:
        start = row["address"]
        end = start + row["size"]
        if start < int(scope["end"], 16):
            if not any(a <= start < end <= b for a, b in exclusions):
                raise ValueError(f"MAIN data overlaps code: {row['name']}")
            embedded.append((start, end))
        else:
            spans.append((start, end))
    cursor = int(scope["end"], 16)
    for start, end in sorted(spans):
        if start != cursor or end <= start:
            raise ValueError(f"Gap or overlap in MAIN data at {cursor:#x}")
        cursor = end
    end = local.shift(0x8011F558) if local else 0x8011F558
    size = 106606 - (108 + 4 * local.german if local else 0)
    if cursor != end or len(rows) != 186 + bool(local) or sum(r["size"] for r in rows) != size:
        raise ValueError("Incorrect initialized MAIN extent")
    cursor = 0
    for start, end in sorted(embedded):
        if start < cursor:
            raise ValueError("Overlapping embedded MAIN data")
        cursor = end


def alignment(local):
    return [(local.shift(a), local.shift(b)) for a, b in ALIGNMENT] if local else list(ALIGNMENT)


def binding(build, objects, loop, rows):
    paths = {row["source_path"] for row in rows}
    if build["id"] in localized.BUILDS:
        paths.update(("regional/localized_main.py", "regional/localized_main.json",
                      "regional/localized_scripts.json", "regional/src/english_cd_data.c"))
    paths.update(("regional/english_main.py", "regional/english_main.json",
                  "regional/data_carryover.py", "tools/match_overlay_data.py",
                  "tools/level_script_asm.py", "tools/level_script_progress.py",
                  "tools/maspsx_adapter.py", "config/matching_toolchain.json"))
    return {"version": build["version"], "exe": build["executable_sha256"],
            "layout_sha256": digest([objects, loop, rows]),
            "sources_sha256": digest({p: sha((ROOT / p).read_bytes().replace(b"\r\n", b"\n"))
                                      for p in paths}),
            "main_data_bytes": sum(r["size"] for r in rows if r["section"] != "script"),
            "script_bytes": sum(r["size"] for r in rows if r["section"] == "script"),
            "script_placements": sum(len(r.get("keys", [])) for r in rows)}


def categories():
    return main_data_categories() + level_script_categories()


def expected(rows):
    prefix = localized_main.PREFIX if any(r["name"] == "MainRdata_iTextGetButton" for r in rows) else PREFIX
    units = []
    for row in rows:
        groups = (["level_scripts"] if row["section"] == "script" else
                  main_data_membership(dict(category="main_data", section=row["section"])))
        size = str(row["size"])
        totals = {"total_data": size, "matched_data": size}
        units.append({"name": prefix + row["name"],
                      "metadata": {"source_path": row["source_path"], "progress_categories": groups},
                      "measures": overlay_report.measures([{"measures": totals}]),
                      "sections": [{"name": ".data", "size": size, "fuzzy_match_percent": 100.0,
                                    "metadata": {}}]})
    return units


def compare(directory, rows):
    units = expected(rows)
    plan = []
    for unit, row in zip(units, rows, strict=True):
        path = unit_dir(row["name"])
        plan.append({"name": unit["name"], "metadata": unit["metadata"],
                     "base_path": path + "/base.elf", "target_path": path + "/target.elf"})
    (directory / "objdiff.json").write_text(json.dumps({"units": plan, "progress_categories": categories()}),
                                            encoding="utf-8")
    output = directory / "report.json"
    subprocess.run([ROOT / "local/toolchain/objdiff-cli", "report", "generate", "-p", directory,
                    "-o", output, "-f", "json-pretty"], cwd=ROOT, check=True)
    if load(output)["units"] != units:
        raise ValueError("PAL MAIN or script objdiff verification failed")


def compiled_tables(build):
    """Use the exact same linked functions as the code verifier."""
    tables = {}
    version = build["version"]
    for f in load(HERE / f"{version}.json")["functions"]:
        if f.get("target_file") or "rdata_sha256" not in f:
            continue
        path = ROOT / "local/build" / version / unit_dir(f["name"]) / "function.elf"
        data = rdata_matches(rdata_bytes(path), f["rdata_sha256"])
        if not data:
            raise ValueError(f"Missing MAIN compiler output for {f['name']}")
        tables[f["name"]] = int(f["rdata_address"], 16), data
    return tables


def check_tables(tables, rows, blocks, local=None):
    start, stop = 0x801088A0, 0x8010C2A8
    if local:
        start, stop = local.shift(start), local.shift(stop)
    image = bytearray(stop - start)
    for r in rows:
        if r["section"] == "rdata" and start <= r["address"] < stop:
            offset = r["address"] - start
            image[offset:offset + r["size"]] = blocks[r["name"]]
    for name, (address, table) in tables.items():
        offset = address - start
        if offset < 0 or image[offset:offset + len(table)] != table:
            raise ValueError(f"MAIN code and data builds disagree at {name}")


def check_placements(rows, files):
    keys = [key for row in rows for key in row.get("keys", [])]
    if len(keys) != 43 or len(set(keys)) != len(keys) or (files is not None and set(keys) != files.keys()):
        raise ValueError("Incomplete or duplicate PAL script placement")


def verify_script(row, files):
    text = (ROOT / row["source_path"]).read_text(encoding="latin-1")
    block = assemble(text)
    if files is not None:
        for key in row["keys"]:
            payload = files[key]
            # Determine logical size independently. Ignore only sector slack.
            _, size = disassemble(payload, key[2])
            if payload[:size] != block:
                raise ValueError(f"Script differs at {key}")
    return block


def verify(build, inventory, retail, images):
    objects, loop, rows = layout(build)
    version = build["version"]
    out = OUT / version
    out.mkdir(parents=True, exist_ok=True)
    local = localized_main.Layout(build) if build["id"] in localized.BUILDS else None
    exe = files = None
    if retail:
        from data_carryover import read_pair
        from overlay_inventory import image_path
        paths = [image_path(images, build, i) for i in (1, 2)]
        exe, _, files = read_pair(paths, build, inventory)
        for start, end in alignment(local):
            if any(retail_slice(exe, start, end - start)):
                raise ValueError("Nonzero PAL level-name alignment")
    check_placements(rows, files)

    def compile_one(obj):
        assembly, code = assemble_object(obj, out)
        return link_object(obj, out, assembly, code)

    with ThreadPoolExecutor(max_workers=6) as pool:
        blocks = {k: b for result in pool.map(compile_one, objects) for k, b in result.items()}
    tables = compiled_tables(build)
    # MainLoop starts with 24 bytes of separately owned strings and constants.
    # Its internal case labels moved relative to the entry point in PAL.
    address, table = tables[loop["name"]]
    expected_address = placement(0x80108AB8)
    if local:
        expected_address = local.shift(expected_address)
        for name in localized_main.TEXT_TABLES:
            blocks["MainRdata_" + name] = tables[name][1]
    if address + 24 != expected_address or len(table) != 80:
        raise ValueError("Unexpected MainLoop table layout")
    blocks["MainRdataJtbl_80108AB8"] = table[24:]
    for row in rows:
        name = row["name"]
        if row["section"] == "script":
            blocks[name] = verify_script(row, files)
        elif row["section"] == "sdk":
            # Original PsyQ signature records, checked against the US tag
            # manifest and the PAL code exclusions. No C credit for these.
            kind = {"SDKTag_A63": 1, "SDKTag_C114": 0, "SDKTag_MSC00": 9}[name]
            blocks[name] = struct.pack("<2sHHH", b"Ps", kind, 0, 0x45)
        block = blocks[name]
        if len(block) != row["size"] or sha(block) != row["target_sha256"]:
            raise ValueError(f"{version}: rebuild differs at {name}")
        if retail:
            target = (files[row["keys"][0]][:row["size"]] if row["section"] == "script" else
                      retail_slice(exe, row["address"], row["size"]))
            if target != block:
                raise ValueError(f"{version}: retail bytes differ at {name}")
            folder = out / unit_dir(name)
            folder.mkdir(exist_ok=True)
            write_data_elf(folder / "base.elf", block)
            write_data_elf(folder / "target.elf", target)
    check_tables(tables, rows, blocks, local)
    if retail:
        compare(out, rows)
    receipt = binding(build, objects, loop, rows)
    path = out / ("retail.json" if retail else "verified.json")
    path.write_text(json.dumps(receipt, indent=2) + "\n", encoding="utf-8")
    print(f"{version}: verified {receipt['main_data_bytes']} MAIN bytes, "
          f"{receipt['script_bytes']} script bytes, {len(tables)} compiler tables")


def project(report, build, *, retail):
    objects, loop, rows = layout(build)
    receipt = binding(build, objects, loop, rows)
    folder = OUT / build["version"]
    paths = ["retail.json"] if retail else ["verified.json", "retail.json"]
    if not any((folder / p).is_file() and load(folder / p) == receipt for p in paths):
        raise ValueError("Run regional/verify.py to verify PAL MAIN and scripts")
    units = expected(rows)
    if retail and load(folder / "report.json")["units"] != units:
        raise ValueError("Stale PAL MAIN or script report")
    return summarize(report, report["units"] + units, report["categories"] + categories())
