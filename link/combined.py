"""Audit and link US source objects without per-function address assignments."""
import argparse
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from bootstrap_matching import unit_dir
from elf32 import read_elf, write_text_elf
from match_sdk import library_routines, load_manifest
from match_shared import rdata_bytes, rdata_matches, text_overrun

BUILD = ROOT / "local/build"
GP = 0x8011EC64
BSS = (0x8011F48C, 0x80142150)
TARGETS = ("MAIN", "INIT", "MENU", "MOVIE", "TITLE")
LD = ([str(Path(os.environ["SF_LINK_ZIG"]).resolve()), "ld.lld"]
      if "SF_LINK_ZIG" in os.environ else ["ld.lld"]) + ["-m", "elf32ltsmip"]


def config(name):
    return json.loads((ROOT / "config" / (name + ".json")).read_bytes())


def digest(data):
    return hashlib.sha256(data).hexdigest()


@dataclass
class Unit:
    name: str
    path: Path
    parts: dict
    definitions: dict
    references: dict
    padding: int


def inputs(target):
    main = target == "MAIN"
    filename = None if main else f"BIN/{target}.OVL"
    # The old shared INIT trial is also in overlay_functions at its runtime base.
    manifests = (("shared_functions", "sf2_functions") if main else
                 ("overlay_functions", "movie_sdk_c", "movie_sdk_asm"))
    for manifest in manifests:
        for row in config(manifest)["functions"]:
            if row.get("target_file") != filename:
                continue
            path = BUILD / manifest / unit_dir(row["name"]) / "function.o"
            parts = {".text": row}
            if "rdata_address" in row:
                table = rdata_matches(rdata_bytes(path.with_suffix(".elf")), row["rdata_sha256"])
                if not table:
                    raise ValueError(f"Stale switch table: {row['name']}")
                parts[".rodata"] = dict(address=row["rdata_address"], size=len(table),
                                        target_sha256=row["rdata_sha256"])
            yield row, path, parts
    group = "main_data" if main else "overlay_data"
    for row in config(group + "_objects")["objects"]:
        if row.get("file") == filename:
            parts = {".rodata" if p["section"] == "rdata" else "." + p["section"]: p
                     for p in row.get("parts", [row])}
            yield row, BUILD / group / row["name"] / (row["name"] + ".o"), parts


def sdk_objects(directory):
    """Translate complete relocation-free PsyQ symbol spans, never match_sdk's linked ELFs."""
    lib = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "local/inputs/psyq44/LIB"))
    table = library_routines(lib)
    if not table:
        raise ValueError("Set SF_PSYQ_LIB to the supplied PsyQ 4.4 LIB directory")
    result, pending = [], []
    for row in load_manifest()["functions"]:
        key = row["library"], row["module"], row["symbol"]
        routine = table.get(key)
        if not routine or routine[1] or len(routine[0]) != row["size"]:
            pending.append(row["name"])
            continue
        code = routine[0]
        if digest(code) != row["target_sha256"] or row["name"] != row["symbol"]:
            raise ValueError(f"Unverified SDK export: {key}")
        # With section VMA, entry and symbol value all zero, only e_type
        # differs between the existing ELF wrapper and a relocatable object.
        path = directory / f"sdk{len(result)}.o"
        write_text_elf(path, code, 0, row["symbol"])
        data = bytearray(path.read_bytes())
        struct.pack_into("<H", data, 16, 1)
        path.write_bytes(data)
        result.append(prepare(row, path, {".text": row}, path, 0))
    return result, pending


def trim_fill(data, index, size):
    # Only shorten the ELF section header in the working copy. Do not rewrite
    # instructions, relocations or symbol offsets to force a placement.
    offset, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    struct.pack_into("<I", data, offset + index * stride + 20, size)


def rename_imports(path, changes):
    """Rename undefined symbols in a scratch ET_REL, keeping all relocation indices intact."""
    elf = read_elf(path)
    data = bytearray(path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    stride, = struct.unpack_from("<H", data, 46)
    index, = [i for i, sec in enumerate(elf["sections"]) if sec["type"] == 2]
    table = elf["sections"][index]
    start, = struct.unpack_from("<I", data, shoff + index * stride + 16)
    names = bytearray(elf["sections"][table["link"]]["data"])
    found = set()
    for i, sym in enumerate(elf["symbols"]):
        old = sym["name"]
        if sym["section"] == 0 and old in changes:
            struct.pack_into("<I", data, start + i * table["entry_size"], len(names))
            names.extend(changes[old].encode("ascii") + b"\0")
            found.add(old)
    if found != changes.keys():
        raise ValueError(f"Missing imports: {changes.keys() - found}")
    struct.pack_into("<II", data, shoff + table["link"] * stride + 16, len(data), len(names))
    path.write_bytes(data + names)


def disambiguate(units, conflicts):
    """Use actual unique definitions at the caller's independently recorded destination."""
    by_address = defaultdict(list)
    for u in units:
        for name, address in u.definitions.items():
            by_address[address].append(name)
    renamed = {}
    for u in units:
        changes = {}
        for name in conflicts.keys() & u.references.keys():
            address = u.references[name]
            candidates = by_address[address]
            if len(candidates) == 1 and candidates[0] != name:
                new = candidates[0]
                if new in u.references and u.references[new] != address:
                    continue
                changes[name] = new
        if changes:
            rename_imports(u.path, changes)
            renamed[u.name] = changes
            for old, new in changes.items():
                u.references[new] = u.references.pop(old)
    return renamed


def prepare(row, path, parts, output, base):
    elf = read_elf(path)
    if elf["type"] != 1:
        raise ValueError(f"Expected a relocatable object: {path}")
    name = row["name"]
    data = bytearray(path.read_bytes())
    sections = elf["sections"]
    layout = {}
    padding = 0
    for i, sec in enumerate(sections):
        key = sec["name"]
        if not sec["size"] or not sec["flags"] & 2 or key in (".reginfo", ".MIPS.abiflags"):
            continue
        if key not in parts or key in layout or sec["type"] != 1:
            raise ValueError(f"{name}: unexpected allocated section {key}")
        part = parts[key]
        address, size = int(part["address"], 16), part["size"]
        if key == ".text" and "target_file_offset" in row:
            address = base + int(row["target_file_offset"], 16)
        if not 0 < size <= len(sec["data"]):
            raise ValueError(f"{name}: invalid {key} size")
        padding += text_overrun(sec["data"], size)
        trim_fill(data, i, size)
        layout[key] = (address, size, part["target_sha256"])
    if layout.keys() != parts.keys():
        raise ValueError(f"{name}: missing allocated section")
    definitions, refs = {}, {}
    bindings = row.get("linker_symbols", row.get("external_symbols", {}))
    if "_gp" in bindings and int(bindings["_gp"], 16) != GP:
        raise ValueError(f"{name}: unexpected GP")
    for sym in elf["symbols"]:
        if not sym["section"] or not sym["binding"]:
            continue
        key = sections[sym["section"]]["name"]
        if key not in layout or sym["value"] + sym["size"] > layout[key][1]:
            raise ValueError(f"{name}: unsupported definition {sym['name']}")
        definitions[sym["name"]] = layout[key][0] + sym["value"]
    for sec in sections:
        if sec["type"] != 9 or sec["name"] == ".rel.pdr":
            continue
        key = sec["name"].removeprefix(".rel")
        for offset, info in struct.iter_unpack("<II", sec["data"]):
            if info & 255 not in (2, 4, 5, 6, 7):
                raise ValueError(f"{name}: unsupported MIPS relocation {info & 255}")
            if offset + 4 > layout[key][1]:
                raise ValueError(f"{name}: relocation outside {key}")
            sym = elf["symbols"][info >> 8]
            if sym["section"] == 0 and sym["name"]:
                symbol = sym["name"]
                refs[symbol] = int(bindings[symbol], 16) if symbol in bindings else None
    if ".text" in layout and definitions.get(name) != layout[".text"][0]:
        raise ValueError(f"{name}: function not at section start")
    for symbol, value in row.get("symbols", {}).items():
        if definitions.get(symbol) != int(value, 16):
            raise ValueError(f"{name}: misplaced data symbol {symbol}")
    output.write_bytes(data)
    return Unit(name, output, layout, definitions, refs, padding)


def resolve(units):
    owners, uses, addresses = defaultdict(list), defaultdict(set), defaultdict(list)
    for u in units:
        for symbol, address in u.definitions.items():
            owners[symbol].append(u.name)
            addresses[address].append(symbol)
        for symbol, address in u.references.items():
            uses[symbol].add(address)
    duplicates = {s: rows for s, rows in owners.items() if len(rows) > 1}
    conflicts = {s: sorted(values, key=str) for s, values in uses.items() if len(values) > 1}
    aliases, unresolved = {}, {}
    for symbol, values in uses.items():
        if symbol in conflicts:
            continue
        address, = values
        if symbol in owners:
            if symbol not in addresses[address]:
                conflicts[symbol] = [f"definition differs from {address}"]
            continue
        candidates = addresses[address]
        if len(candidates) == 1 and all(re.fullmatch(r"[a-zA-Z_]\w*", n)
                                        for n in (symbol, candidates[0])):
            aliases[symbol] = candidates[0]
        else:
            unresolved[symbol] = address
    return owners, duplicates, conflicts, aliases, unresolved


def closed_group(units, owners, blocked, aliases, excluded):
    selected = {u.name for u in units} - excluded
    while True:
        remaining = {u.name for u in units if u.name in selected and all(
            s not in blocked and owners[aliases.get(s, s)][0] in selected for s in u.references)}
        if selected == remaining:
            return [u for u in units if u.name in selected]
        selected = remaining


def layout_overlaps(units):
    spans = sorted((a, a + n, u.name, key) for u in units for key, (a, n, _) in u.parts.items())
    result = []
    for i, left in enumerate(spans):
        for right in spans[i + 1:]:
            if right[0] >= left[1]:
                break
            result.append((left, right))
    return result


def select_group(units, owners, conflicts, aliases, missing):
    blocked = conflicts.keys() | missing.keys()
    group = closed_group(units, owners, blocked, aliases, set())
    # Prefer compiler-emitted tables only when their function can actually
    # link. Otherwise keep the independently compiled data object.
    data = {u.name for u in group if ".text" not in u.parts}
    excluded = {s[2] for pair in layout_overlaps(group) for s in pair if s[2] in data}
    return closed_group(group, owners, blocked, aliases, excluded)


def link(directory, units, aliases, label):
    lines = [f"_gp = {GP:#x};", "SECTIONS {"]
    used = {s for u in units for s in u.references}
    lines.extend(f"{s} = {name};" for s, name in sorted(aliases.items()) if s in used)
    expected = {}
    for address, key, name, u in sorted((part[0], k, u.name, u)
                                        for u in units for k, part in u.parts.items()):
        section = f"{key}.{u.path.stem}"
        expected[section] = (name, u.parts[key])
        lines.append(f"{section} {address:#x} : SUBALIGN(1) {{ {u.path.name}({key}) }}")
    # No GOT input sections or GOT relocations are accepted above. LLD emits
    # two reserved GOT words even for a static non-PIC MIPS link.
    lines.extend(["/DISCARD/ : { *(.got .reginfo .MIPS.abiflags .pdr .mdebug* .comment .gnu.attributes) }", "}"])
    (directory / f"{label}.ld").write_text("\n".join(lines) + "\n")
    cmd = [*LD, "-EL", "-T", f"{label}.ld", "-Map", f"{label}.map",
           "-o", f"{label}.elf", *[u.path.name for u in units]]
    with (directory / f"{label}.log").open("w") as log:
        status = subprocess.run(cmd, cwd=directory, stderr=log).returncode
    return status, expected


def check_link(path, expected, images, base):
    elf = read_elf(path)
    if elf["type"] != 2 or len(images) != 2:
        raise ValueError("Expected a final link")
    if any(s["type"] in (4, 9) and s["size"] for s in elf["sections"]):
        raise ValueError("Unexpected relocations after static link")
    sections = {s["name"]: s for s in elf["sections"] if s["flags"] & 2 and s["size"]}
    if sections.keys() != expected.keys():
        raise ValueError(f"Unexpected output sections: {sections.keys() ^ expected.keys()}")
    counts = defaultdict(int)
    for section, (name, (address, size, fingerprint)) in expected.items():
        sec = sections[section]
        offset = address - base
        if (sec["type"] != 1 or sec["address"] != address or sec["size"] != size
                or digest(sec["data"]) != fingerprint
                or offset < 0 or any(img[offset:offset + size] != sec["data"] for img in images)):
            raise ValueError(f"Linked bytes or address differ: {name} {section}")
        counts[section.rsplit(".", 1)[0]] += size
    return dict(counts)


def run(target):
    directory = BUILD / "combined" / target
    directory.mkdir(parents=True, exist_ok=True)
    for artifact in ("audit.json", "closed.elf", "all.elf", "combined.o"):
        (directory / artifact).unlink(missing_ok=True)
    main = target == "MAIN"
    filename = f"BIN/{target}.OVL"
    discs = (("disc1", "SCUS_944.51"), ("disc3", "SCUS_944.92"))
    images = [(ROOT / "analysis" / disc / "extracted" / (exe if main else filename)).read_bytes()
              for disc, exe in discs]
    if main:
        base = 0x80010000 - 0x800
        sha = config("bytematch")["target_executable_sha256"]
    else:
        file = config("overlay_data_objects")["files"][filename]
        base, sha = int(file["load_address"], 16), file["sha256"]
    if any(digest(img) != sha for img in images):
        raise ValueError(f"Wrong retail inputs for {target}")
    units = [prepare(row, path, parts, directory / f"u{i}.o", base)
             for i, (row, path, parts) in enumerate(inputs(target))]
    sdk, pending = sdk_objects(directory) if main else ([], [])
    units.extend(sdk)
    if not units or len({u.name for u in units}) != len(units):
        raise ValueError("Missing or duplicate unit names")
    initial = resolve(units)[2]
    renamed = disambiguate(units, initial)
    owners, duplicates, conflicts, aliases, missing = resolve(units)
    overlaps = layout_overlaps(units)
    audit = dict(target=target, objects=len(units), gp=GP, bss=BSS if main else None,
                 linker=subprocess.check_output([*LD, "--version"], text=True).strip(),
                 retail_sha256=sha, image_base=base,
                 sdk_objects=len(sdk), sdk_pending=pending,
                 bss_references={s: a for s, a in missing.items() if a and BSS[0] <= a < BSS[1]},
                 duplicates=duplicates, original_conflicts=initial, renamed=renamed,
                 conflicts=conflicts, aliases=aliases, unresolved=missing,
                 overlaps=overlaps, objects_by_name={u.name: dict(object=u.path.name, parts=u.parts,
                     definitions=u.definitions, references=u.references, fill=u.padding) for u in units})
    report = directory / "audit.json"
    report.write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
    print(target, len(units), "objects;", len(duplicates), "duplicates;", len(conflicts),
          "conflicts;", len(aliases), "aliases;", len(missing), "missing;", len(overlaps), "overlaps", flush=True)
    subprocess.run([*LD, "-EL", "-r", "-o", "combined.o",
                    *[u.path.name for u in units]], cwd=directory, check=True)
    status, expected = link(directory, units, aliases, "all")
    audit["all_link_exit"] = status
    if status and "undefined symbol:" not in (directory / "all.log").read_text():
        raise ValueError(f"Unexpected all-object link failure: {directory / 'all.log'}")
    if status == 0:
        audit["all_sections"] = check_link(directory / "all.elf", expected, images, base)
    selected = select_group(units, owners, conflicts, aliases, missing)
    if not selected or layout_overlaps(selected):
        raise ValueError("No unambiguous closed group")
    status, expected = link(directory, selected, aliases, "closed")
    if status:
        raise ValueError(f"Closed link failed: {directory / 'closed.log'}")
    audit["closed_sections"] = check_link(directory / "closed.elf", expected, images, base)
    audit["closed_objects"] = [u.name for u in selected]
    report.write_text(json.dumps(audit, indent=2, sort_keys=True) + "\n")
    print(target, "all-object link exit:", audit["all_link_exit"], "closed subset:",
          len(selected), "objects verified on both discs", audit["closed_sections"])
    return audit


def check_status(results):
    """Require the public status labels and evidence to agree with fresh local links."""
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    evidence = (ROOT / "docs/LINKING.md").read_text(encoding="utf-8")
    main, *overlays = results
    for label, rows in [("Main link", [main]), ("Overlay links", overlays)]:
        count = sum(len(r["closed_objects"]) for r in rows)
        total = sum(r["objects"] for r in rows)
        percent = f"{100 * count / total:.1f}"
        badge = f"{label.replace(' ', '%20')}-{count}%2F{total}%20objects%20%28{percent}%25%29-blue"
        if (f"/badge/{badge}" not in readme or f"{count}/{total} objects ({percent}%)" not in readme
                or f"{count:,}/{total:,} objects ({percent}%)" not in evidence):
            raise ValueError(f"Stale link badge: {label}")
    for r in results:
        fields = [r["target"], r["objects"], len(r["closed_objects"]), sum(r["closed_sections"].values()),
                  len(r["unresolved"]), len(r["conflicts"]), len(r["overlaps"])]
        line = "| " + " | ".join(map(str, fields)) + " |"
        if not r["all_link_exit"] or line not in evidence.splitlines():
            raise ValueError(f"Update docs/LINKING.md: {line}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=(*TARGETS, "ALL"))
    parser.add_argument("--partial", action="store_true",
                        help="require the verified closed subset, not a successful all-object link")
    parser.add_argument("--check-status", action="store_true", help="compare ALL results with published labels")
    args = parser.parse_args()
    if args.check_status and args.target != "ALL":
        parser.error("--check-status requires ALL")
    results = [run(target) for target in (TARGETS if args.target == "ALL" else [args.target])]
    if args.check_status:
        check_status(results)
    if not args.partial and any(r["all_link_exit"] for r in results):
        raise SystemExit("All-object link failed; see all.log and audit.json. No complete rebuild.")
