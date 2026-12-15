"""Rebuild complete BNR payloads from verified ELF sections in their own GP domains."""
from collections import defaultdict
import json
import struct

import bnr_storage
import combined as c
import efx_banks
import overlay_files
import scenery
from embedded import BNR_BASE, SCEN_DATA
from overlay_progress import expected_overlay_units


def index(elf):
    if elf["type"] != 2 or any(s["type"] in (4, 9) and s["size"] for s in elf["sections"]):
        raise ValueError("Incomplete BNR link")
    symbols = defaultdict(list)
    for symbol in elf["symbols"]:
        if symbol["binding"]:
            symbols[symbol["name"]].append(symbol)
    return elf, symbols


def section(proof, name, unit, key):
    """Require a source definition within the named final section."""
    elf, symbols = proof
    address, size, digest = unit["parts"][key]
    owners = set()
    for label, value in unit["definitions"].items():
        entries = symbols.get(label, ())
        if len(entries) != 1:
            continue
        symbol, = entries
        idx = symbol["section"]
        if (not 0 < idx < len(elf["sections"]) or symbol["value"] != value
                or not address <= value < address + size):
            continue
        if key == ".text" and (label != name or symbol["type"] != 2
                               or (value, symbol["size"]) != (address, size)):
            continue
        if elf["sections"][idx]["name"].startswith(key + "."):
            owners.add(idx)
    if len(owners) != 1:
        raise ValueError(f"{name}: missing or ambiguous BNR section owner")
    part = elf["sections"][owners.pop()]
    if (part["type"] != 1 or not part["flags"] & 2 or bool(part["flags"] & 4) != (key == ".text")
            or (part["address"], part["size"]) != (address, size) or c.digest(part["data"]) != digest):
        raise ValueError(f"{name}: invalid linked BNR allocation")
    if key != ".text" and part["name"] != f"{key}.u{name}":
        raise ValueError(f"{name}: unexpected BNR declaration")
    if name == bnr_storage.OWNER:
        bnr_storage.verify_object(elf, part["data"], section_name=part["name"])
    return address, part["data"], "code" if key == ".text" else "data"


def proofs(report, directory, shared, audit):
    filename = report["file"]
    if filename == efx_banks.MODULE:
        if ({b["file"] for b in report["bank_proofs"] if b["linked"]} != {b.file for b in efx_banks.BANKS}
                or report["closed_objects"] != [efx_banks.ROOT]):
            raise ValueError("Missing EFX bank proof")
        for bank in efx_banks.BANKS:
            yield index(c.read_elf(directory / bank.name / "closed.elf")), [efx_banks.ROOT]
        return

    primary = set(report["closed_objects"])
    if filename in audit["images"]:
        objects = set(audit["images"][filename]["objects"])
        if not set(report["bank_additions"]) <= objects:
            raise ValueError(f"{filename}: inconsistent shared providers")
        primary -= set(report["bank_additions"])
        yield shared, objects
    for label in ("module_link", "vehicle_link", "separate_link"):
        if label in report:
            link = report[label]
            roots = link["roots"] if "roots" in link else [link["root"]]
            if not set(roots) <= primary:
                raise ValueError(f"{filename}: duplicate GP proof")
            primary -= set(roots)
            yield index(c.read_elf(directory / link["image"])), roots
    if "primary_objects" in report and set(report["primary_objects"]) != primary:
        raise ValueError(f"{filename}: inconsistent primary link")
    if primary:
        yield index(c.read_elf(directory / "closed.elf")), primary


def isolated(directory, name, address, size, digest):
    """Take only the named compiled text, never the target ELF or assembler padding."""
    path = directory / c.unit_dir(name) / "function.elf"
    elf, symbols = index(c.read_elf(path))
    symbol, = symbols[name]
    (idx, text), = [(i, part) for i, part in enumerate(elf["sections"])
                    if part["size"] and part["flags"] & 2]
    data = text["data"][:size]
    if (text["name"] != ".text" or text["type"] != 1 or text["flags"] != 6
            or (symbol["section"], symbol["type"], symbol["value"], symbol["size"])
            != (idx, 2, address, size) or text["address"] != address
            or len(data) != size or c.digest(data) != digest
            or text["size"] != ((size + 15) & ~15) or any(text["data"][size:])):
        raise ValueError(f"Incorrect isolated scenery body: {name}")
    return address, data, "code"


def inherited_file(report, plan, directory, compiled):
    """Reproduce the obsolete file without adding any provider to the native link."""
    linked = {"OBJ_SCEN_05A0", SCEN_DATA}
    isolated_sizes = {"OBJ_SCEN_0000": 912, "OBJ_SCEN_0390": 464,
                      "OBJ_SCEN_0560": 64, "OBJ_SCEN_05C0": 1560}
    objects = report["objects_by_name"]
    if (report["file"] != scenery.FILE or report["image_base"] != BNR_BASE
            or set(report["closed_objects"]) != linked or objects.keys() != linked | isolated_sizes.keys()
            or {r["name"] for r in plan} != objects.keys()):
        raise ValueError("Changed inherited scenery owners")
    proof = index(c.read_elf(directory / "closed.elf"))
    spans = [section(proof, "OBJ_SCEN_05A0", objects["OBJ_SCEN_05A0"], ".text"),
             section(proof, SCEN_DATA, objects[SCEN_DATA], ".data")]
    for name, size in isolated_sizes.items():
        parts = objects[name]["parts"]
        address, length, digest = parts[".text"]
        if (set(parts) != {".text"} or length != size
                or address != BNR_BASE + int(name[-4:], 16)):
            raise ValueError(f"Unexpected scenery extent: {name}")
        spans.append(isolated(compiled, name, address, size, digest))
    # The unallocated 544-byte file tail is zero. Nothing is copied from disc.
    return overlay_files.emit(spans, plan, BNR_BASE, 4616, 5160, 5160)


def class_modules(proof, files):
    """Resolve the final class table through actual linked __reloc descriptors."""
    elf, symbols = proof

    def owner(symbol):
        if not 0 < symbol["section"] < len(elf["sections"]):
            raise ValueError("Unbacked class table reference")
        return elf["sections"][symbol["section"]]

    table, = symbols["gDispatchFunctions"]
    section = owner(table)
    if (section["type"] != 1 or not section["name"].startswith(".data.")
            or table["value"] != section["address"] or section["size"] != 132 * 4):
        raise ValueError("Invalid linked class table")
    slots = struct.unpack("<132I", section["data"])
    resident, = symbols[scenery.HANDLER]
    body = owner(resident)
    if (resident["type"] != 2 or not body["flags"] & 4 or body["address"] != resident["value"]
            or [i for i, ptr in enumerate(slots) if ptr == resident["value"]] != [113]):
        raise ValueError("Unexpected resident scenery class")

    header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0)
    descriptors = {}
    for label, entries in symbols.items():
        if not label.startswith("OBJ_") or not label.endswith("_descriptor"):
            continue
        symbol, = entries
        address = symbol["value"]
        part = owner(symbol)
        start = address - part["address"]
        module = label.removesuffix("_descriptor")
        expected = header + module.encode("ascii") + b"\0"
        expected += bytes(-len(expected) % 4)
        if (symbol["type"] != 1 or part["type"] != 1 or not part["name"].startswith(".rodata.")
                or start < 0 or symbol["size"] != len(expected) or address in descriptors
                or part["data"][start:start + len(expected)] != expected):
            raise ValueError(f"Invalid linked module descriptor for {module}")
        descriptors[address] = "BNR/" + module + ".BNR"
    classes = {i: descriptors[ptr] for i, ptr in enumerate(slots) if ptr in descriptors}
    if (len(classes) != 104 or len(descriptors) != 37 or 113 in classes
            or set(classes.values()) != set(files) or scenery.FILE in files):
        raise ValueError("Class table and linked BNR files disagree")
    return classes


def check_world(world, classes):
    """One placement serves every instance of its module in the same archive."""
    required = {classes[i] for i in world.placed + world.variants if i in classes}
    packed = {"BNR/" + name for name, _, _ in world.bnr}
    extra = {scenery.FILE} if world.bank in {"TRAIN", "TRAIN2"} else set()
    if (len(packed) != len(world.bnr) or scenery.FILE in required or packed != required | extra):
        raise ValueError(f"{world.fog}: inconsistent class and BNR placement")
    return len(required)


def build(modules, worlds, audit):
    folder = c.BUILD / "embedded"
    output = c.BUILD / "combined/SHARED/bnr"
    output.mkdir(exist_ok=True)
    shared = index(c.read_elf(c.BUILD / "combined/SHARED/closed.elf"))
    inventory = {r["file"]: r for r in c.config("bnr_module_scope")["modules"]}
    plan = defaultdict(list)
    for unit in expected_overlay_units():
        if unit["file"] in inventory:
            plan[unit["file"]].append(unit)
    copies = defaultdict(dict)
    for world in worlds:
        for name, offset, payload in world.bnr:
            key = world.disc, world.fog, offset
            if key in copies["BNR/" + name]:
                raise ValueError(f"Duplicate {name} placement")
            copies["BNR/" + name][key] = payload
    files = {}
    inherited = None
    for report, original in modules:
        filename = report["file"]
        if filename not in inventory:
            continue
        row = inventory[filename]
        placements = {(p["disc"], p["fog"], p["fog_offset"]) for p in report["bnr_placements"]}
        if (report["image_base"] != BNR_BASE or filename in files or placements != copies[filename].keys()
                or not len(placements) == row["identical_instances"] == report["placements"]):
            raise ValueError(f"{filename}: inconsistent placement inventory")
        if filename == scenery.FILE:
            data = inherited_file(report, plan[filename], folder / filename,
                                  c.BUILD / "mission_overlay_functions")
            if (inherited is not None or len(placements) != 2 or len(data) != row["file_size"]
                    or c.digest(data) != row["file_sha256"] or data != original
                    or any(data != img for img in copies[filename].values())):
                raise ValueError("Incorrect inherited scenery reconstruction")
            inherited = data
            continue
        parts = {}
        for proof, names in proofs(report, folder / filename, shared, audit):
            for name in names:
                unit = report["objects_by_name"][name]
                sections = [section(proof, name, unit, key) for key in sorted(unit["parts"])]
                if parts.setdefault(name, sections) != sections:
                    raise ValueError(f"{filename}: inconsistent repeated link of {name}")
        if parts.keys() != set(report["closed_objects"]):
            raise ValueError(f"{filename}: missing verified roots")
        spans = [s for group in parts.values() for s in group]
        size = row["file_size"]
        data = overlay_files.emit(spans, plan[filename], BNR_BASE, size, size, size)
        if (data != original or c.digest(data) != row["file_sha256"]
                or any(data != img for img in copies[filename].values())):
            raise ValueError(f"{filename}: BNR file differs from US placement")
        target = output / (row["id"] + ".BNR")
        target.write_bytes(data)
        if target.read_bytes() != data:
            raise ValueError(f"{filename}: file write failed")
        allocated = sum(len(s[1]) for s in spans)
        excluded = bnr_storage.END - bnr_storage.START if filename == bnr_storage.RAIN else 0
        if allocated - excluded != sum(u["size"] for u in plan[filename]):
            raise ValueError(f"{filename}: inconsistent storage exclusion")
        files[filename] = dict(placements=len(placements), size=size, sha256=c.digest(data),
                               tracked=allocated - excluded, storage=excluded, zero_fill=size - allocated)
    if files.keys() != inventory.keys() - {scenery.FILE}:
        raise ValueError("Incomplete BNR inventory")
    if inherited is None:
        raise ValueError("Missing inherited scenery reconstruction")
    classes = class_modules(shared, files)
    placements = sum(check_world(world, classes) for world in worlds)
    if placements != sum(row["placements"] for row in files.values()):
        raise ValueError("Different class and linked BNR placement totals")
    print(f"Verified {len(classes)} module class slots and {placements} placements in {len(worlds)} levels")
    # Keep the hybrid reconstruction out of the directory and inventory of native links.
    target = output.parent / "inherited" / "OBJ_SCEN.BNR"
    target.parent.mkdir(exist_ok=True)
    target.write_bytes(inherited)
    if target.read_bytes() != inherited:
        raise ValueError("Incorrect inherited scenery output")
    print("Rebuilt inherited OBJ_SCEN.BNR at both TRAIN placements (3,000 isolated code bytes)")
    (output / "audit.json").write_text(json.dumps(files, indent=2, sort_keys=True) + "\n")
    print(f"Verified {len(files)} complete BNR files in {sum(r['placements'] for r in files.values())} placements")
