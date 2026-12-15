"""Per-build ByteMatch tracking for the other SF2 retail releases.

Each regional build shares US C and assembly where possible and uses
regional variants for code differences. Only bytes reproduced at each
build's address with its symbols count toward the regional report.

  python regional/regional.py derive  --build pal-e-1.0   # local inputs
  python regional/regional.py report  --build pal-e-1.0   # local inputs
  python regional/regional.py sdk     --build pal-e-1.0   # local inputs + PsyQ LIBs
  python regional/regional.py --ci                        # ROM-free

PsyQ library routines (config/sdk_functions.json in US coordinates) are
credited per build from regional/sdk/<version>.json: each routine's .text from
the original LIB object (never committed) is placed at that build's address
and must equal the build's bytes outside relocation fields (tools/match_sdk.py
rules), with calls between listed routines reaching their regional addresses.
"""

import argparse
import json
import os
import shutil
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))
from bootstrap_matching import unit_dir  # noqa: E402
from mips_align import (Index, derive_symbols, exe_payload, sha,  # noqa: E402
                        startup_gp, words)

REGISTRY = HERE / "versions.json"
US_EXE = ROOT / "analysis/disc1/extracted/SCUS_944.51"
US_MANIFESTS = ("shared_functions", "sf2_functions", "overlay_functions")
OVERLAYS = ("INIT", "MENU", "MOVIE", "TITLE")
LOAD = 0x80010000


def load_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def dump_json(path, value):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_bytes((json.dumps(value, indent=2) + "\n").encode("utf-8"))


def registry():
    return load_json(REGISTRY)


def with_scope(build):
    return {**build, "scope": load_json(HERE / "scopes" / f"{build['version']}.json")}


def build_entry(build_id):
    for build in registry()["builds"]:
        if build["id"] == build_id or build["version"] == build_id:
            return with_scope(build)
    raise SystemExit(f"Unknown build {build_id}")


def manifest_path(build):
    return HERE / f"{build['version']}.json"


def input_dir(build, override=None):
    return Path(override) if override else ROOT / build["default_input"]


def source_body_sha(path, name):
    from match_shared import source_body
    if str(path).endswith(".s"):
        # Hand-written assembly: the whole tracked file is the routine's source.
        return sha((ROOT / path).read_text(encoding="utf-8").replace("\r\n", "\n").encode("utf-8"))
    return sha(source_body(ROOT / path, name).replace("\r\n", "\n").encode("utf-8"))

# ---------------------------------------------------------------- derive

def us_functions():
    """US rows by name; a later manifest's row replaces an earlier alias row."""
    rows = {}
    for manifest in US_MANIFESTS:
        for row in load_json(ROOT / "config" / f"{manifest}.json")["functions"]:
            rows[row["name"]] = (manifest, row)
    return list(rows.values())


def overlay_bases(directory, overlay_raw, overlay_index):
    """Regional load base per overlay file from intra-function J/JAL targets,
    plus (US offset, shift) anchors from uniquely located routines."""
    votes, anchors = {}, {}
    for manifest, row in us_functions():
        if row.get("scope", "main_core") in ("main_core", "mission_overlay"):
            continue
        file = row["target_file"]
        if file not in overlay_raw:
            overlay_raw[file] = (directory / file).read_bytes()
            overlay_index[file] = Index(words(overlay_raw[file]))
        us_file = (US_EXE.parent / file).read_bytes()
        offset, size, address = int(row["target_file_offset"], 16), row["size"], int(row["address"], 16)
        pattern = words(us_file[offset:offset + size])
        hits = overlay_index[file].find(pattern)
        if len(hits) != 1:
            continue
        anchors.setdefault(file, []).append((offset, 4 * hits[0] - offset))
        target = words(overlay_raw[file][4 * hits[0]:4 * hits[0] + size])
        for i, (u, r) in enumerate(zip(pattern, target)):
            if u >> 26 in (2, 3):
                t_us = ((address + 4 * i + 4) & 0xF0000000) | ((u & 0x03FFFFFF) << 2)
                t_rg = ((address + 4 * i + 4) & 0xF0000000) | ((r & 0x03FFFFFF) << 2)
                if address <= t_us < address + size:
                    base = t_rg - (t_us - address) - 4 * hits[0]
                    votes.setdefault(file, {}).setdefault(base, 0)
                    votes[file][base] += 1
    bases = {}
    for file, counts in votes.items():
        if len(counts) != 1:
            raise SystemExit(f"{file}: inconsistent regional load bases {counts}")
        bases[file] = next(iter(counts))
    return bases, anchors


def span_mapper(us_raw, rg_raw):
    from compare import compare
    result = compare(us_raw, rg_raw)
    table = [(int(r["us"], 16), r["size"], int(r["other"], 16))
             for r in result["rows"] if r["other"] is not None]

    def expected(address):
        for start, size, other in table:
            if start <= address < start + size:
                return other + (address - start)
        return address
    return expected, result


def locate(index, pattern, expected, base):
    hits = index.find(pattern)
    if not hits:
        return None, 0
    return min(hits, key=lambda h: abs(base + 4 * h - expected)), len(hits)


def derive_rdata(row, us_words, us_addr, us_gp, rg_words, rg_addr, rg_gp, us_payload, rg_payload):
    """This build's jump-table address and fingerprint for a routine with rdata_address.

    The US fingerprint fixes the table length; the build's table address is read
    from the same lui/addiu references in the build's own copy of the routine.
    Returns (fields, None) or (None, problem)."""
    from mips_align import references
    us_table = int(row["rdata_address"], 16)
    start = us_table - LOAD
    length = next((n for n in range(4, 4097, 4)
                   if sha(us_payload[start:start + n]) == row["rdata_sha256"]), None)
    if length is None:
        return None, "us_rdata_fingerprint_not_found"
    us_refs = references(us_words, us_addr, us_gp)
    rg_refs = dict(references(rg_words, rg_addr, rg_gp))
    found = {None if rg_refs.get(i) is None else (rg_refs[i] - (value - us_table)) & 0xFFFFFFFF
             for i, value in us_refs if us_table <= value < us_table + length}
    if len(found) != 1 or None in found:
        return None, "rdata_address_not_derived"
    table = found.pop()
    if table % 4 or not LOAD <= table < LOAD + len(rg_payload) - length:
        return None, "rdata_address_not_derived"
    data = rg_payload[table - LOAD:table - LOAD + length]
    return {"rdata_address": f"0x{table:08X}", "rdata_sha256": sha(data),
            "us_rdata_address": row["rdata_address"]}, None


def derive(build, exe_override=None, only=None):
    import english, menu_variants, title_variants
    english_build = build["id"] in english.BUILDS
    directory = input_dir(build, exe_override)
    rg_raw = (directory / build["executable"]).read_bytes()
    us_raw = US_EXE.read_bytes()
    if sha(rg_raw) != build["executable_sha256"]:
        raise SystemExit("Regional executable fingerprint differs from the registry")
    expected, _ = span_mapper(us_raw, rg_raw)
    _, us_payload = exe_payload(us_raw)
    _, rg_payload = exe_payload(rg_raw)
    usw, rgw = words(us_payload), words(rg_payload)
    us_gp, rg_gp = startup_gp(usw, LOAD), startup_gp(rgw, LOAD)
    main_index = Index(rgw)
    overlay_index, overlay_raw = {}, {}
    bases, anchors = overlay_bases(directory, overlay_raw, overlay_index)

    def overlay_expected(file, offset):
        near = sorted(anchors.get(file, []), key=lambda a: abs(a[0] - offset))
        return offset + (near[0][1] if near else 0)
    candidates, missing = [], []
    for manifest, row in us_functions():
        name = row["name"]
        if only and name not in only:
            continue
        scope = row.get("scope", "main_core")
        if scope == "mission_overlay":
            continue
        size, address = row["size"], int(row["address"], 16)
        miss = {"name": name, "us_address": row["address"], "size": size,
                "manifest": manifest, "scope": scope}
        if name == "ParticleUpdateGlass":
            # 80-byte head, 96-byte runtime slot, 16-byte return path.
            # English uses the reviewed split allocation retained by cmd_derive.
            missing.append({**miss, "status": "mixed_code_and_runtime_storage"})
            continue
        if scope == "main_core":
            pattern = usw[(address - LOAD) // 4:(address - LOAD + size) // 4]
            hit, count = locate(main_index, pattern, expected(address), LOAD)
            if count > 1 and LOAD + 4 * hit != expected(address):
                missing.append({**miss, "status": "ambiguous_main_entry"})
                continue
            if hit is not None:
                new_address = LOAD + 4 * hit
                target = rg_payload[4 * hit:4 * hit + size]
        else:
            file = row["target_file"]
            if file not in overlay_raw:
                overlay_raw[file] = (directory / file).read_bytes()
                overlay_index[file] = Index(words(overlay_raw[file]))
            us_file = (US_EXE.parent / file).read_bytes()
            offset = int(row["target_file_offset"], 16)
            pattern = words(us_file[offset:offset + size])
            title = title_variants.fields(name, build["executable"]) if scope == "title_overlay" else {}
            if title:
                hit = title_variants.locate(name, offset, anchors.get(file, []), overlay_raw[file], bases.get(file))
                lo, hi = title_variants.SPANS[name]
                size, count = hi - lo, 1
            elif scope == "menu_overlay" and (name in menu_variants.OWNERS
                                               or (english_build and name in english.MENU)):
                hit = menu_variants.locate(name, offset, anchors.get(file, []), overlay_raw[file], bases.get(file))
                count = 1
            else:
                hit, count = locate(overlay_index[file], pattern, overlay_expected(file, offset), 0)
            if hit is not None:
                us_base = address - offset
                new_address = bases.get(file, us_base) + 4 * hit
                target = overlay_raw[file][4 * hit:4 * hit + size]
        if hit is None:
            missing.append({**miss, "status": "not_found_relocation_masked"})
            continue
        if scope == "title_overlay" and name in title_variants.PLAYER:
            symbols = title_variants.player_symbols(name, words(target), new_address, rg_gp)
            problems = []
        else:
            symbols, problems = derive_symbols(pattern, address, us_gp, words(target),
                                               new_address, rg_gp, row.get("linker_symbols", {}))
        if problems:
            missing.append({**miss, "status": "symbol_not_derived", "symbols": problems})
            continue
        new = {key: value for key, value in row.items()
               if key not in ("evidence", "proof", "authorship", "bounded_effects",
                              "native_reference")}
        new.update({"address": f"0x{new_address:08X}", "target_sha256": sha(target),
                    "linker_symbols": symbols, "us_manifest": manifest,
                    "us_address": row["address"]})
        if "rdata_address" in row:
            if scope == "main_core":
                tables, problem = derive_rdata(row, pattern, address, us_gp, words(target),
                                               new_address, rg_gp, us_payload, rg_payload)
            else:
                from overlay_rdata import derive as derive_overlay_table
                tables, problem = derive_overlay_table(row, us_file, overlay_raw[file], new_address,
                                                       new_address - 4 * hit, us_gp, rg_gp, symbols)
            if problem:
                missing.append({**miss, "status": problem})
                continue
            new.update(tables)
        if ((scope == "menu_overlay" and name in menu_variants.OWNERS)
                or (scope == "title_overlay" and title)):
            new["address_role"] = (f"inferred_runtime_address_from_static_evidence; regional base "
                                   f"0x{bases[file]:08X} from intra-function J/JAL targets; "
                                   "retail identity is target_file plus offset and SHA-256")
            if scope == "title_overlay":
                new.update(size=size, **title)
            elif name in menu_variants.VARIANTS:
                new.update(source_path=menu_variants.SOURCE, regional_variant=True,
                           menu_language=menu_variants.LANGUAGES[build["executable"]])
        if english_build and name in english.MENU:
            new.update(source_path=english.SOURCE, regional_variant=True,
                       address_role=f"English MENU base 0x{bases[file]:08X} from internal jumps")
        if count > 1:
            new["masked_candidates"] = count
        if scope != "main_core":
            new["target_file_offset"] = f"0x{4 * hit:X}"
            new["target_file_sha256"] = sha(overlay_raw[file])
        candidates.append(new)
    add_variants(build, rg_payload, usw, us_gp, rg_gp, expected, candidates, missing, only)
    if english_build:
        for row in candidates:
            english.bind(row)
    import localized
    if build["id"] in localized.BUILDS:
        for row in candidates:
            localized.bind(row, build["id"])
    # Identical tiny routines can match elsewhere; never credit overlapping spans.
    spans = {}
    for row in candidates:
        key = row.get("target_file", "main")
        start = int(row["target_file_offset"], 16) if "target_file" in row else int(row["address"], 16)
        spans.setdefault(key, []).append((start, start + row["size"], row["name"]))
    clash = set()
    for items in spans.values():
        items.sort()
        for a, b in zip(items, items[1:]):
            if b[0] < a[1]:
                clash.update((a[2], b[2]))
    for row in [r for r in candidates if r["name"] in clash]:
        candidates.remove(row)
        missing.append({"name": row["name"], "us_address": row["us_address"], "size": row["size"],
                        "manifest": row["us_manifest"], "scope": row.get("scope", "main_core"),
                        "status": "ambiguous_location_overlaps_another_routine"})
    return candidates, missing


def add_variants(build, rg_payload, usw, us_gp, rg_gp, expected, candidates, missing, only):
    """Region-specific C for published US main routines (regional/variants.json)."""
    from mips_align import references
    path = HERE / "variants.json"
    if not path.exists():
        return
    us_rows = {row["name"]: (manifest, row) for manifest, row in us_functions()}
    _, us_payload = exe_payload(US_EXE.read_bytes())
    import english
    variants = load_json(path)["variants"]
    # snd_MakeVolumes reuses a register for the second pan-table access.
    # Try the established entry and bind it to the independently matched table.
    if build["id"] in english.BUILDS:
        sound = us_rows["snd_MakeVolumes"][1]
        variants.append(dict(name=sound["name"], size=sound["size"], builds=english.BUILDS,
                             source_path=sound["source_path"]))
    for variant in variants:
        name = variant["name"]
        if build["id"] not in variant["builds"] or (only and name not in only):
            continue
        manifest, row = us_rows[name]
        if row.get("scope", "main_core") != "main_core":
            continue
        us_address, size = int(row["address"], 16), variant["size"]
        address = expected(us_address)
        target = rg_payload[address - LOAD:address - LOAD + size]
        symbols = {}
        if size == row["size"]:
            pattern = usw[(us_address - LOAD) // 4:(us_address - LOAD + size) // 4]
            symbols, problems = derive_symbols(pattern, us_address, us_gp, words(target), address,
                                               rg_gp, row.get("linker_symbols", {}))
            if problems:
                continue
        tables = {}
        if "rdata_address" in row:
            if size != row["size"]:
                continue
            tables, problem = derive_rdata(row, pattern, us_address, us_gp, words(target),
                                           address, rg_gp, us_payload, rg_payload)
            if problem:
                continue
        refs = dict(references(words(target), address, rg_gp))
        for symbol, (index, addend) in variant.get("extra_symbols", {}).items():
            symbols[symbol] = f"0x{(refs[index] - addend) & 0xFFFFFFFF:08X}"
        new = {key: value for key, value in row.items()
               if key not in ("evidence", "proof", "authorship", "bounded_effects", "native_reference")}
        new.update({"address": f"0x{address:08X}", "size": size, "target_sha256": sha(target),
                    "source_path": variant["source_path"], "linker_symbols": symbols,
                    "us_manifest": manifest, "us_address": row["address"],
                    **tables})
        if variant["source_path"] != row["source_path"]:
            new["regional_variant"] = True
        candidates[:] = [c for c in candidates if c["name"] != name]
        missing[:] = [m for m in missing if m["name"] != name]
        candidates.append(new)


def run_match(manifest, directory, version):
    # Keep checkout-relative paths for Windows -> WSL, including linked inputs.
    directory = Path(directory).absolute().relative_to(ROOT).as_posix()
    subprocess.run([sys.executable, "regional/verify.py", "--manifest",
                    manifest.relative_to(ROOT).as_posix(), "--input", directory,
                    "--version", version, "--retail"], cwd=ROOT, check=True)
    return load_json(ROOT / "local/build" / version / "build.json")


def order(row):
    return (row.get("scope", "main_core") != "main_core", row.get("scope", ""),
            int(row.get("address", row.get("us_address")), 16))


def cmd_derive(args):
    build = build_entry(args.build)
    directory = input_dir(build, args.input)
    only = set(args.only or []) or None
    path = manifest_path(build)
    old = load_json(path) if path.exists() else {"functions": [], "not_verified": []}
    if args.remaining:
        done = {row["name"] for row in old["functions"]}
        only = {row["name"] for _, row in us_functions()} - done
        if not only:
            return
    # These regional layouts have no same-size US search pattern, or no
    # corresponding US game entry. Rebuild their reviewed placements too.
    import english
    import localized
    pinned = []
    if build["id"] in localized.BUILDS:
        pinned = [row for row in old["functions"] if only is None or row["name"] in only]
    if build["id"] in english.BUILDS:
        pinned = [row for row in old["functions"] if (only is None or row["name"] in only)
                  and (row.get("english_particle") or row.get("us_manifest") in ("movie_sdk_c", "movie_sdk_asm")
                       or row["source_path"] in ("regional/src/pal_english_game.c", "regional/src/pal_timing.c"))]
    candidates, missing = derive(build, args.input, only)
    if pinned:
        names = {row["name"] for row in pinned}
        candidates = [row for row in candidates if row["name"] not in names] + pinned
        missing = [row for row in missing if row["name"] not in names]
    scratch = ROOT / "local/regional" / f"{build['version']}.json"
    dump_json(scratch, {"version": build["version"], "executable": build["executable"],
                        "target_executable_sha256": build["executable_sha256"],
                        "functions": candidates})
    result = run_match(scratch, directory, build["version"]) if candidates else {"functions": []}
    exact = {row["name"] for row in result["functions"] if row["exact"]}
    sizes = {row["name"]: row["compiled_size"] for row in result["functions"]}
    verified = [row for row in candidates if row["name"] in exact]
    if any(row["name"] not in exact for row in pinned):
        raise SystemExit("A reviewed PAL allocation failed to rebuild")
    changed = [{"name": row["name"], "us_address": row["us_address"], "size": row["size"],
                "manifest": row["us_manifest"], "scope": row.get("scope", "main_core"),
                "address": row["address"], "compiled_size": sizes.get(row["name"]),
                "status": "same_c_not_exact_at_regional_address"}
               for row in candidates if row["name"] not in exact]
    if args.remaining:
        # Preserve US provenance through us_manifest/us_address. US-only
        # prototype contexts and call-site addresses do not describe PAL.
        fields = set("""name scope address size source_path compiler compiler_extra_flags
            assembler_flags linker_symbols absolute_symbols absolute_symbol_evidence
            unowned_alignment_pad target_sha256 target_file target_file_offset
            target_file_sha256 address_role us_manifest us_address masked_candidates
            hand_written_assembly hand_written_evidence english_asm localized_asm english_particle regional_variant ui_language
            rdata_address rdata_sha256 us_rdata_address rdata_file_offset rdata_size
            menu_language title_line_offset""".split())
        verified = [{k: v for k, v in row.items() if k in fields} for row in verified]
    touched = {row["name"] for row in candidates} | {row["name"] for row in missing}
    if only is None:
        keep_v, keep_n = [], []
    else:
        keep_v = [r for r in old["functions"] if r["name"] not in touched]
        keep_n = [r for r in old["not_verified"] if r["name"] not in touched]
    verified = sorted(keep_v + verified, key=order)
    not_verified = sorted(keep_n + missing + changed, key=order)
    updated = dict(version=build["version"], executable=build["executable"],
                   target_executable_sha256=build["executable_sha256"],
                   method=("Tracked US and regional C and assembly linked with this build's "
                           "symbols and compared byte-for-byte with retail."),
                   functions=verified, not_verified=not_verified)
    # Include retained rows and SDK allocations in the overlap check.
    planned_units(build, updated)
    dump_json(path, updated)
    print(f"{build['version']}: {len(verified)} verified in total; this run "
          f"{len(exact)} exact, {len(changed)} same-C nonmatching, {len(missing)} not located")

# ---------------------------------------------------------------- report

def jal_targets(payload, start, end):
    out = set()
    for offset in range(start - LOAD, end - LOAD, 4):
        word = struct.unpack_from("<I", payload, offset)[0]
        if word >> 26 == 3:
            target = ((LOAD + offset + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
            if start <= target < end:
                out.add(target)
    return sorted(out)


def partition(functions, start, end, entries, prefix, excluded=()):
    units, cursor = [], start

    def gap(lo, hi):
        for low, high in excluded:
            if low < hi and lo < high:
                if lo < low:
                    gap(lo, low)
                if high < hi:
                    gap(high, hi)
                return
        points = [lo] + [a for a in entries if lo < a < hi]
        units.append({"name": f"{prefix}Unrecovered_{lo:08X}_{hi:08X}", "start": lo,
                      "size": hi - lo, "recovered": False,
                      "symbols": [{"name": f"Unknown_{a:08X}", "offset": a - lo, "size": b - a}
                                  for a, b in zip(points, points[1:] + [hi])]})
    for f in sorted(functions, key=lambda r: r["start"]):
        overlaps = [(lo, hi) for lo, hi in excluded
                    if max(lo, f["start"]) < min(hi, f["start"] + f.get("allocation_size", f["size"]))]
        expected = [(f["start"] + 80, f["start"] + 176)] if "allocation_size" in f else []
        if overlaps != expected:
            raise ValueError(f"Function {f['name']} lies in an excluded non-code range")
        if f["start"] < cursor or f["start"] + f.get("allocation_size", f["size"]) > end:
            raise ValueError(f"Overlapping or out-of-scope function {f['name']}")
        if cursor < f["start"]:
            gap(cursor, f["start"])
        units.append({**f, "recovered": True,
                      "symbols": [{"name": f["name"], "offset": 0, "size": f["size"]}]})
        cursor = f["start"] + f.get("allocation_size", f["size"])
    if cursor < end:
        gap(cursor, end)
    return units


def main_exclusions(scope):
    """Non-code ranges inside main .text left out of main_code (see docs/BYTEMATCH.md)."""
    return [(int(r["start"], 16), int(r["end"], 16)) for r in scope["main"].get("exclusions", [])]


def sdk_path(build):
    return HERE / "sdk" / f"{build['version']}.json"


def sdk_manifest(build):
    path = sdk_path(build)
    if not path.exists():
        return None
    sdk = load_json(path)
    if (sdk["version"] != build["version"]
            or sdk["target_executable_sha256"] != build["executable_sha256"]):
        raise ValueError(f"{build['version']}: SDK manifest identity differs")
    return sdk


def planned_units(build, manifest):
    """Deterministic unit plan from tracked metadata only."""
    from overlay_rdata import validate_layout
    scope = build["scope"]
    validate_layout(manifest, scope)
    from menu_variants import validate_manifest
    validate_manifest(manifest)
    import title_variants
    title_variants.validate_manifest(manifest)
    main = [{"name": r["name"], "start": int(r["address"], 16), "size": r["size"],
             "source_path": r["source_path"]}
            for r in manifest["functions"] if r.get("scope", "main_core") == "main_core"]
    import english
    for unit in main:
        if unit["name"] == english.PARTICLE:
            owner, = (r for r in manifest["functions"] if r["name"] == english.PARTICLE)
            if (not owner.get("english_particle")
                    or owner["target_sha256"] != english.PARTICLE_SHA
                    or unit["source_path"] != "src/asm/particle_update_glass.s"
                    or unit["start"] != english.PARTICLE_ADDRESS or unit["size"] != 192
                    or english.SLOT not in main_exclusions(scope)):
                raise ValueError("Unverified particle storage projection")
            unit.update(size=96, allocation_size=192)
    sdk = sdk_manifest(build)
    if sdk:
        source = sdk_path(build).relative_to(ROOT).as_posix()
        main += [{"name": r["name"], "start": int(r["address"], 16), "size": r["size"],
                  "source_path": source, "sdk": True} for r in sdk["functions"]]
    units = [{**u, "category": "main_code"} for u in partition(
        main, int(scope["main"]["start"], 16), int(scope["main"]["end"], 16),
        [int(a, 16) for a in scope["main"]["call_targets"]], "",
        main_exclusions(scope))]
    for name in OVERLAYS:
        ov = scope["overlays"][name]
        funcs = [{"name": r["name"], "start": int(r["target_file_offset"], 16),
                  "size": r["size"], "source_path": r["source_path"]}
                 for r in manifest["functions"] if r.get("scope") == f"{name.lower()}_overlay"]
        if name == "MOVIE" and sdk:
            funcs.extend({"name": r["name"], "start": int(r["target_file_offset"], 16),
                          "size": r["size"], "source_path": source, "sdk": True}
                         for r in sdk.get("movie", []))
        fill = [(int(lo, 16), int(hi, 16)) for lo, hi in ov.get("alignment_fill", [])]
        units += [{**u, "category": f"overlay_{name.lower()}"} for u in partition(
            funcs, int(ov["code_start"], 16), int(ov["code_end"], 16), [], f"{name}_", fill)]
    return units


def categories():
    return ([{"id": "main_code", "name": "Main executable code"},
             {"id": "main_sdk", "name": "Sony PsyQ library routines (verified, in main code)"},
             {"id": "overlay_code", "name": "Overlay code (INIT/MENU/MOVIE/TITLE)"}]
            + [{"id": f"overlay_{n.lower()}", "name": f"{n}.OVL code"} for n in OVERLAYS])


def membership(unit):
    if unit["category"] == "main_code":
        return ["main_code", "main_sdk"] if unit.get("sdk") else ["main_code"]
    return ["overlay_code", unit["category"]]


def overlay_inventory(build):
    inventory = load_json(HERE / "overlay_inventory.json")
    if inventory["schema_version"] != 1:
        raise ValueError("Unsupported regional overlay inventory")
    for row in build["scope"]["overlays"].values():
        group = inventory["standalone"][row["file"]]
        digest = group["builds"][build["version"]]
        payload = group["payloads"][digest]
        start, end = int(row["code_start"], 16), int(row["code_end"], 16)
        if (digest != row["file_sha256"] or payload["size"] != row["file_size"]
                or payload["code"] != {"start": start, "size": end - start, "sha256": row["code_sha256"]}):
            raise ValueError(f"{build['version']}: {row['file']} inventory differs from the original proof")
    return inventory


def provenance(build, manifest_bytes, report_bytes, manifest, *, include_overlay=True):
    import overlay_report

    bodies = {row["name"]: source_body_sha(row["source_path"], row["name"])
              for row in manifest["functions"]}
    sdk = sdk_path(build)
    result = {"report_sha256": sha(report_bytes),
            "manifest_sha256": sha(manifest_bytes.replace(b"\r\n", b"\n")),
            "sdk_manifest_sha256": (sha(sdk.read_bytes().replace(b"\r\n", b"\n"))
                                    if sdk.exists() else None),
            "scope_sha256": sha(json.dumps(build["scope"], sort_keys=True).encode()),
            "target_executable_sha256": build["executable_sha256"],
            "source_body_sha256": dict(sorted(bodies.items()))}
    import menu_variants
    if menu_variants.validate_manifest(manifest):
        result["menu_layout_sha256"] = sha(menu_variants.HEADER.read_text(encoding="utf-8").encode("utf-8"))
    if any(row.get("english_asm") or row.get("localized_asm") for row in manifest["functions"]):
        result["english_asm_sha256"] = sha((HERE / "english.py").read_text(encoding="utf-8").encode())
    if (sdk_manifest(build) or {}).get("movie"):
        result["english_sdk_sha256"] = sha((HERE / "english_sdk.py").read_text(encoding="utf-8").encode())
    if any(row.get("localized_asm") or row.get("ui_language") for row in manifest["functions"]):
        result["localized_sha256"] = sha((HERE / "localized.py").read_text(encoding="utf-8").encode())
    if include_overlay:
        import mission_matches
        inventory = overlay_inventory(build)
        result["overlay_scope"] = overlay_report.provenance(inventory, build["version"])
        import english, localized
        if build["id"] in english.BUILDS or build["id"] in localized.BUILDS:
            import english_data
            result["overlay_scope"]["movie_tail"] = english_data.binding(build, inventory)
            import english_overlays
            english_overlays.provenance(build, inventory, result["overlay_scope"])
            import english_main
            result["english_main" if build["id"] in english.BUILDS else "localized_main"] = english_main.binding(build, *english_main.layout(build))
        result["overlay_scope"]["mission_matches"] = mission_matches.binding(
            build, inventory, mission_matches.full_rows(build, inventory))
    return result


def base_report(report, build, manifest):
    import overlay_report

    scope_ids = {row["id"] for row in overlay_report.CATEGORIES}
    units = [u for u in report["units"] if not u["name"].startswith(overlay_report.PREFIX)]
    import english, localized
    if build["id"] in english.BUILDS or build["id"] in localized.BUILDS:
        import english_main
        units = [u for u in units if not u["name"].startswith((english_main.PREFIX, english_main.localized_main.PREFIX))]
        # Reconstruct the ordinary objdiff view from the unit plan. Reapplying
        # the regional projection below must reproduce every category and unit.
        import english_overlays
        plan = planned_units(build, manifest)
        base = [english_overlays.assign(u, membership(p)) for u, p in zip(units, plan, strict=True)]
        return english_overlays.summarize(report, base, categories())
    views = [c for c in report["categories"] if c["id"] not in scope_ids]
    return {**report, "units": units, "categories": views, "measures": overlay_report.measures(units)}


def movie_tail(build, inventory, *, retail):
    import english, localized
    if build["id"] in english.BUILDS or build["id"] in localized.BUILDS:
        import english_data
        return english_data.accepted(build, inventory, retail)
    return None


def project_report(report, build, inventory, manifest, matched, *, retail):
    import english, localized
    import overlay_report
    tail = movie_tail(build, inventory, retail=retail)
    result = overlay_report.project(report, inventory, build["version"], matched, movie_tail=tail)
    if build["id"] in english.BUILDS or build["id"] in localized.BUILDS:
        import english_overlays
        import english_main
        overlays = english_overlays.project(result, build, inventory, manifest, retail=retail)
        return english_main.project(overlays, build, retail=retail)
    return result


def validate_report(report, build, manifest, *, include_overlay=True):
    import overlay_report

    if include_overlay:
        ordinary = base_report(report, build, manifest)
        import mission_matches
        inventory = overlay_inventory(build)
        matched = mission_matches.expected(mission_matches.full_rows(build, inventory))
        if report != project_report(ordinary, build, inventory, manifest, matched, retail=False):
            raise ValueError(f"{build['version']}: report differs from the reviewed regional scope")
        report = ordinary
    plan = planned_units(build, manifest)
    units = report.get("units", [])
    version = build["version"]
    if [u.get("name") for u in units] != [p["name"] for p in plan]:
        raise ValueError(f"{version}: report units differ from the plan")
    for unit, planned in zip(units, plan):
        m = unit.get("measures", {})
        if (int(m.get("total_code", -1)) != planned["size"]
                or int(m.get("matched_code", 0)) != (planned["size"] if planned["recovered"] else 0)
                or int(m.get("total_functions", 0)) != len(planned["symbols"])
                or int(m.get("matched_functions", 0)) != (1 if planned["recovered"] else 0)):
            raise ValueError(f"{version}: incorrect measures for {planned['name']}")
        meta = unit.get("metadata", {})
        if meta.get("progress_categories") != membership(planned):
            raise ValueError(f"{version}: wrong category for {planned['name']}")
        if planned["recovered"]:
            if (meta.get("source_path") != planned["source_path"]
                    or not (ROOT / planned["source_path"]).is_file()):
                raise ValueError(f"{version}: bad source path for {planned['name']}")
        elif meta.get("source_path") or not meta.get("auto_generated"):
            raise ValueError(f"{version}: gap claims a source")
    m = report.get("measures", {})
    if (int(m.get("total_code", -1)) != sum(p["size"] for p in plan)
            or int(m.get("matched_code", 0)) != sum(p["size"] for p in plan if p["recovered"])):
        raise ValueError(f"{version}: report totals differ")
    cats = report.get("categories", [])
    if [c.get("id") for c in cats] != [c["id"] for c in categories()]:
        raise ValueError(f"{version}: report categories differ")
    for cat in cats:
        sel = [p for p in plan if cat["id"] in membership(p)]
        if (int(cat["measures"].get("total_code", 0)) != sum(p["size"] for p in sel)
                or int(cat["measures"].get("matched_code", 0))
                != sum(p["size"] for p in sel if p["recovered"])):
            raise ValueError(f"{version}: {cat['id']} totals differ")

def cmd_report(args):
    from bootstrap_matching import bootstrap
    from elf32 import function_bytes, write_text_elf
    build = build_entry(args.build)
    directory = input_dir(build, args.input)
    path = manifest_path(build)
    manifest = load_json(path)
    if args.extend_scope:
        folder = HERE / "progress" / build["version"]
        report_bytes = (folder / "report.json").read_bytes().replace(b"\r\n", b"\n")
        actual = load_json(folder / "provenance.json")
        actual.pop("overlay_scope", None)
        actual.pop("english_main", None)
        actual.pop("localized_main", None)
        if actual != provenance(build, path.read_bytes(), report_bytes, manifest, include_overlay=False):
            raise SystemExit(f"{build['version']}: existing report provenance differs; run report --rebuild")
        write_report(base_report(json.loads(report_bytes), build, manifest), build, path, manifest)
        return
    exe = directory / build["executable"]
    raw = exe.read_bytes()
    if sha(raw) != build["executable_sha256"]:
        raise SystemExit("Regional executable fingerprint differs from the registry")
    _, payload = exe_payload(raw)
    scope = build["scope"]
    start, end = int(scope["main"]["start"], 16), int(scope["main"]["end"], 16)
    if sha(payload[start - LOAD:end - LOAD]) != scope["main"]["code_sha256"]:
        raise SystemExit("Regional main-code scope hash differs")
    if jal_targets(payload, start, end) != [int(a, 16) for a in scope["main"]["call_targets"]]:
        raise SystemExit("Regional call-target inventory differs")
    for row in scope["main"].get("exclusions", []):
        low, high = int(row["start"], 16), int(row["end"], 16)
        if high - low != row["size"] or sha(payload[low - LOAD:high - LOAD]) != row["sha256"]:
            raise SystemExit(f"Regional excluded range {row['start']} differs")
    overlays = {}
    for name in OVERLAYS:
        data = (directory / f"BIN/{name}.OVL").read_bytes()
        ov = scope["overlays"][name]
        if (sha(data) != ov["file_sha256"]
                or sha(data[int(ov["code_start"], 16):int(ov["code_end"], 16)]) != ov["code_sha256"]):
            raise SystemExit(f"Regional {name}.OVL fingerprint differs")
        base, = {int(f["address"], 16) - int(f["target_file_offset"], 16)
                 for f in manifest["functions"] if f.get("target_file") == ov["file"]}
        for lo, hi in ov.get("alignment_fill", []):
            a, z = int(lo, 16), int(hi, 16)
            if (not int(ov["code_start"], 16) + 8 <= a < z <= int(ov["code_end"], 16)
                    or z - a not in (4, 8, 12) or (base + z) % 16
                    or data[a:z] != bytes(z-a) or data[a-8:a-4] != bytes.fromhex("0800e003")):
                raise SystemExit(f"Invalid {name} alignment at {lo}")
        overlays[name] = data
    # Every credited unit's last linked base.elf is re-compared with the
    # build's own bytes below; --rebuild relinks everything first.
    linked = all((ROOT / "local/build" / build["version"] / unit_dir(r["name"]) / "base.elf").exists()
                 for r in manifest["functions"])
    if args.rebuild or not linked:
        run = run_match(path, directory, build["version"])
        if run["verification_mode"] != "retail_bytes" or not all(r["exact"] for r in run["functions"]):
            raise SystemExit("Regional manifest no longer rebuilds exactly")
    from overlay_rdata import verify_link
    for row in manifest["functions"]:
        if row.get("scope", "main_core") != "main_core" and "rdata_address" in row:
            elf = ROOT / "local/build" / build["version"] / unit_dir(row["name"]) / "function.elf"
            verify_link(row, elf, overlays[Path(row["target_file"]).stem])
    objdiff = bootstrap()
    output = ROOT / "local/build/bytematch" / build["version"]
    if output.exists():
        shutil.rmtree(output)
    output.mkdir(parents=True)
    units = []
    for unit in planned_units(build, manifest):
        if unit["category"] == "main_code":
            target = payload[unit["start"] - LOAD:unit["start"] - LOAD + unit["size"]]
        else:
            data = overlays[unit["category"].split("_", 1)[1].upper()]
            target = data[unit["start"]:unit["start"] + unit["size"]]
        metadata = {"progress_categories": membership(unit)}
        row = {"name": unit["name"]}
        if unit["recovered"]:
            folder = ROOT / "local/build" / (path.stem + ("_sdk" if unit.get("sdk") else "")) / unit_dir(unit["name"])
            if "allocation_size" in unit:
                import english
                from elf32 import read_elf
                offset = unit["start"] - LOAD
                allocation = payload[offset:offset + unit["allocation_size"]]
                code = english.particle_view(read_elf(folder / "function.elf"), allocation)
                for side in ("base", "target"):
                    if function_bytes(folder / (side + ".elf"), unit["name"]) != allocation:
                        raise SystemExit("Stale particle assembly")
                folder = output / "particle"
                folder.mkdir()
                target = allocation[:80] + allocation[176:]
                write_text_elf(folder / "target.elf", target, unit["start"], unit["name"])
                write_text_elf(folder / "base.elf", code, unit["start"], unit["name"])
            if (function_bytes(folder / "target.elf", unit["name"]) != target
                    or function_bytes(folder / "base.elf", unit["name"]) != target):
                raise SystemExit(f"Stale or nonmatching build: {unit['name']}")
            row.update(target_path=str(folder / "target.elf"), base_path=str(folder / "base.elf"))
            metadata["source_path"] = unit["source_path"]
        else:
            target_path = output / f"{unit['name']}.elf"
            write_text_elf(target_path, target, unit["start"],
                           functions=[(s["name"], s["offset"], s["size"]) for s in unit["symbols"]])
            row["target_path"] = str(target_path)
            metadata["auto_generated"] = True
        row["metadata"] = metadata
        units.append(row)
    dump_json(output / "objdiff.json", {"build_target": False, "build_base": False,
                                        "progress_categories": categories(), "units": units})
    report_path = output / "report.json"
    subprocess.run([str(objdiff), "report", "generate", "-p", str(output), "-o",
                    str(report_path), "-f", "json-pretty"], cwd=ROOT, check=True)
    report = load_json(report_path)
    write_report(report, build, path, manifest)


def write_report(report, build, path, manifest):
    import overlay_report

    validate_report(report, build, manifest, include_overlay=False)
    import mission_matches
    inventory = overlay_inventory(build)
    matched = mission_matches.accepted(build, inventory, retail=True)
    report = project_report(report, build, inventory, manifest, matched, retail=True)
    validate_report(report, build, manifest)
    report_bytes = (json.dumps(report, indent=2) + "\n").encode("utf-8")
    folder = HERE / "progress" / build["version"]
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "report.json").write_bytes(report_bytes)
    binding = provenance(build, path.read_bytes(), report_bytes, manifest)
    dump_json(folder / "provenance.json", binding)
    emit_report(build["version"], report_bytes, binding)
    m = report["measures"]
    print(f"{build['version']}: {m.get('matched_code', 0)}/{m['total_code']} code bytes")


def emit_report(version, report_bytes, binding):
    out = ROOT / "local/build/bytematch" / version
    out.mkdir(parents=True, exist_ok=True)
    (out / "report.json").write_bytes(report_bytes)
    dump_json(out / "overlay_scope.json", binding["overlay_scope"])


def cmd_sdk(args):
    """Place and check every US PsyQ routine in a regional build (local LIBs)."""
    import hashlib
    import match_sdk
    from elf32 import write_text_elf
    build = build_entry(args.build)
    exe = input_dir(build, args.input) / build["executable"]
    image = exe.read_bytes()
    if sha(image) != build["executable_sha256"]:
        raise SystemExit("Regional executable fingerprint differs from the registry")
    lib = Path(args.lib or os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/psx/lib"))
    table = match_sdk.library_routines(lib)

    def write_pair(row, address, linked):
        folder = ROOT / "local/build" / f"{build['version']}_sdk" / unit_dir(row["name"])
        folder.mkdir(parents=True, exist_ok=True)
        write_text_elf(folder / "target.elf", linked, address, row["name"])
        write_text_elf(folder / "base.elf", linked, address, row["name"])

    if args.verify_existing or (sdk_manifest(build) or {}).get("movie"):
        pinned = sdk_manifest(build)
        if not pinned or pinned["psyq_release"] != args.release:
            raise SystemExit("Missing regional SDK manifest or different PsyQ release")
        rows = pinned["functions"]
        addresses = {r["symbol"]: int(r["address"], 16) for r in rows}
        if pinned.get("movie"):
            import english_sdk
            modules = english_sdk.load_modules(lib)
            addresses.update({r["name"]: int(r["address"], 16)
                              for r in load_json(manifest_path(build))["functions"]
                              if r.get("scope", "main_core") == "main_core"})
            movie = (exe.parent / "BIN/MOVIE.OVL").read_bytes()
            if sha(movie) != build["scope"]["overlays"]["MOVIE"]["file_sha256"]:
                raise SystemExit("Wrong MOVIE build")
            blobs = english_sdk.movie_link(modules, addresses, movie, build)
            for row in pinned["movie"]:
                linked = blobs.pop(row["symbol"])
                offset = int(row["target_file_offset"], 16)
                if (len(linked) != row["size"] or sha(linked) != row["target_sha256"]
                        or movie[offset:offset + len(linked)] != linked):
                    raise SystemExit(f"MOVIE SDK fingerprint changed for {row['name']}")
                write_pair(row, english_sdk.shifts(build)[3] + offset, linked)
            if blobs:
                raise SystemExit("Missing MOVIE SDK allocations")
            print(f"{build['version']}: verified {len(pinned['movie'])} MOVIE SDK routines")
        for row in rows:
            if row["symbol"] in (".text", ".text.prefix") and pinned.get("movie"):
                linked = english_sdk.private_main(row, modules, image, addresses, build)
            else:
                routine = table[row["library"], row["module"], row["symbol"]]
                linked = match_sdk.link(row, routine, image, addresses)
            if sha(linked) != row["target_sha256"]:
                raise SystemExit(f"SDK fingerprint changed for {row['name']}")
            write_pair(row, int(row["address"], 16), linked)
        print(f"{build['version']}: verified {len(rows)} existing SDK routines")
        return

    us_rows = load_json(ROOT / "config/sdk_functions.json")["functions"]
    scope = build["scope"]["main"]
    start, end = int(scope["start"], 16), int(scope["end"], 16)

    def fits(row, routine, address, addresses):
        try:
            return match_sdk.link({**row, "address": f"0x{address:08X}"}, routine, image, addresses)
        except ValueError:
            return None

    found, delta, moved = {}, 0, []
    for row in us_rows:
        routine = table.get((row["library"], row["module"], row["symbol"]))
        if routine is None:
            continue
        us = int(row["address"], 16)
        near = [us + delta] + [us + delta + 4 * k * sign
                               for k in range(1, 0x200) for sign in (1, -1)]
        hit = next((a for a in near if start <= a and a + row["size"] <= end
                    and fits(row, routine, a, {}) is not None), None)
        if hit is None:
            spots = [a for a in range(start, end - row["size"] + 1, 4)
                     if fits(row, routine, a, {}) is not None]
            if len(spots) == 1:
                hit = spots[0]
                moved.append(row["symbol"])
        else:
            delta = hit - us
        if hit is not None:
            found[row["symbol"]] = hit
    rows, missing = [], []
    for row in us_rows:
        key = (row["library"], row["module"], row["symbol"])
        linked = (fits(row, table[key], found[row["symbol"]], found)
                  if row["symbol"] in found and key in table else None)
        if linked is None:
            missing.append(row["symbol"])
            continue
        address = found[row["symbol"]]
        rows.append({"name": row["name"], "symbol": row["symbol"], "library": row["library"],
                     "module": row["module"], "address": f"0x{address:08X}",
                     "size": row["size"], "target_sha256": hashlib.sha256(linked).hexdigest(),
                     "us_address": row["address"]})
        write_pair(row, address, linked)
    rows.sort(key=lambda r: int(r["address"], 16))
    dump_json(sdk_path(build), {
        "version": build["version"], "target_executable_sha256": build["executable_sha256"],
        "psyq_release": args.release,
        "method": "tools/match_sdk.py link rules at regional addresses (LIB objects local only)",
        "moved_from_us_order": moved, "not_matched": missing, "functions": rows})
    print(f"{build['version']}: {len(rows)}/{len(us_rows)} SDK routines, "
          f"{sum(r['size'] for r in rows)} bytes; moved {moved}; not matched {missing}")


def cmd_register(args):
    """Record a build's identity and mapped code scope (local inputs)."""
    from compare import compare
    directory = Path(args.input).resolve()
    exe = directory / args.executable
    raw = exe.read_bytes()
    result = compare(US_EXE.read_bytes(), raw)
    _, payload = exe_payload(raw)
    start, end = 0x80010000, int(result["other_code_end"], 16)
    us_scope = load_json(ROOT / "config/overlay_code_scope.json")["overlays"]
    overlays = {}
    for ov in us_scope:
        us_data = (US_EXE.parent / ov["file"]).read_bytes()
        data = (directory / ov["file"]).read_bytes()
        index = Index(words(data))
        lo, hi = int(ov["code_start"], 16), int(ov["code_end"], 16)
        for n in (256, 128, 64, 32, 16):
            head = index.find(words(us_data[lo:lo + n]))
            if len(head) == 1:
                break
        start_how = f"first {n}"
        new_hi, how = None, None
        for n in (256, 128, 64, 32):
            tail = index.find(words(us_data[hi - n:hi]))
            if len(tail) == 1:
                new_hi, how = 4 * tail[0] + n, f"final {n} code bytes"
                break
        if new_hi is None:
            following = words(us_data[hi:hi + 64])
            guess = hi + len(data) - len(us_data)

            def same(i):
                for k, w in enumerate(following):
                    r = int.from_bytes(data[i + 4 * k:i + 4 * k + 4], "little")
                    if 0x80000000 <= w < 0x80200000:
                        if not 0x80000000 <= r < 0x80200000:
                            return False
                    elif r != w:
                        return False
                return True
            spots = [i for i in range(max(0, guess - 0x800), min(len(data) - 64, guess + 0x800), 4)
                     if same(i)]
            if spots:
                new_hi = min(spots, key=lambda i: abs(i - guess))
                how = "first 64 following data bytes (pointer words relocation-masked), nearest the size-adjusted US end"
        if len(head) != 1 or new_hi is None:
            raise SystemExit(f"{ov['name']}: cannot map the US code scope ({head})")
        new_lo = 4 * head[0]
        overlays[ov["name"]] = {
            "file": ov["file"], "file_sha256": sha(data), "file_size": len(data),
            "code_start": f"0x{new_lo:X}", "code_end": f"0x{new_hi:X}",
            "code_sha256": sha(data[new_lo:new_hi]),
            "basis": f"US reviewed interval: start by relocation-masked {start_how} bytes, end by {how}"}
    scope = {"main": {"start": f"0x{start:08X}", "end": f"0x{end:08X}",
                      "code_sha256": sha(payload[start - LOAD:end - LOAD]),
                      "basis": "US .text end located by relocation-masked final span",
                      "call_targets": [f"0x{a:08X}" for a in jal_targets(payload, start, end)]},
             "overlays": overlays}
    dump_json(HERE / "scopes" / f"{args.version}.json", scope)
    reg = registry() if REGISTRY.exists() else {"builds": [], "aliases": []}
    entry = {"id": args.build, "version": args.version, "label": args.label,
             "executable": args.executable, "executable_sha256": sha(raw),
             "default_input": Path(os.path.relpath(directory, ROOT)).as_posix(),
             "startup_gp": result["other_gp"]}
    reg["builds"] = [b for b in reg["builds"] if b["id"] != args.build] + [entry]
    dump_json(REGISTRY, reg)
    print(json.dumps({k: v for k, v in result["stats"].items()}), end - start)


def cmd_ci(args):
    reg = registry()
    ready = []
    for build in reg["builds"]:
        if args.ci_build and build["version"] not in args.ci_build and build["id"] not in args.ci_build:
            continue
        build = with_scope(build)
        path = manifest_path(build)
        manifest = load_json(path)
        if (manifest["version"] != build["version"]
                or manifest["target_executable_sha256"] != build["executable_sha256"]):
            raise SystemExit(f"{build['version']}: manifest identity differs")
        names = [r["name"] for r in manifest["functions"]]
        if len(names) != len(set(names)):
            raise SystemExit(f"{build['version']}: duplicate functions")
        folder = HERE / "progress" / build["version"]
        report_bytes = (folder / "report.json").read_bytes().replace(b"\r\n", b"\n")
        expected = provenance(build, path.read_bytes(), report_bytes, manifest)
        actual = load_json(folder / "provenance.json")
        if actual != expected:
            stale = [k for k in expected if expected[k] != actual.get(k)]
            raise SystemExit(f"{build['version']}: stale provenance ({', '.join(stale)}); "
                             "rerun regional.py report with the local inputs")
        validate_report(json.loads(report_bytes), build, manifest)
        import mission_matches
        mission_matches.accepted(build, overlay_inventory(build), retail=False)
        emit_report(build["version"], report_bytes, expected)
        m = json.loads(report_bytes)["measures"]
        print(f"{build['version']}: {m.get('matched_code', 0)}/{m['total_code']} code bytes ready")
        ready.append(build["version"])
    for alias in reg.get("aliases", []):
        print(f"{alias['build']}: identity alias of {alias['same_as']}")
    if os.environ.get("GITHUB_OUTPUT"):
        with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
            stream.write("versions=" + json.dumps(ready) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--ci", action="store_true", help="validate all tracked builds ROM-free")
    parser.add_argument("--build", action="append", dest="ci_build",
                        help="with --ci: limit to these builds")
    sub = parser.add_subparsers(dest="command")
    p = sub.add_parser("register")
    for option in ("--build", "--version", "--label", "--executable", "--input"):
        p.add_argument(option, required=True)
    p = sub.add_parser("sdk")
    p.add_argument("--build", required=True)
    p.add_argument("--input", help="extracted directory (default: registry default_input)")
    p.add_argument("--lib", help="PsyQ psx/lib directory (default: SF_PSYQ_LIB or ../../sdk/4.4/psx/lib)")
    p.add_argument("--release", default="4.4")
    p.add_argument("--verify-existing", action="store_true",
                   help="relink the registered regional SDK entries without updating scope")
    for name in ("derive", "report"):
        p = sub.add_parser(name)
        p.add_argument("--build", required=True)
        p.add_argument("--input", help="extracted directory (default: registry default_input)")
        if name == "report":
            report_mode = p.add_mutually_exclusive_group()
            report_mode.add_argument("--rebuild", action="store_true",
                                     help="relink even if the last local build already proves every row")
            report_mode.add_argument("--extend-scope", action="store_true",
                                     help="apply the authenticated overlay inventory to a proven report")
        if name == "derive":
            mode = p.add_mutually_exclusive_group()
            mode.add_argument("--only", action="append",
                              help="re-check only these US function names (incremental)")
            mode.add_argument("--remaining", action="store_true",
                              help="try all US routines absent from the current verified set")
    args = parser.parse_args()
    if args.ci:
        cmd_ci(args)
    elif args.command == "derive":
        cmd_derive(args)
    elif args.command == "report":
        cmd_report(args)
    elif args.command == "sdk":
        cmd_sdk(args)
    elif args.command == "register":
        cmd_register(args)
    else:
        parser.print_help()


if __name__ == "__main__":
    main()
