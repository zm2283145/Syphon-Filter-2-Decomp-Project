"""Reproduce the hash-only inventory of retail regional overlays (no byte credit)."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

from mips_align import masked, words
from regional import HERE, ROOT, load_json, registry, with_scope

sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "docs/formats/tools"))
from inspect_psx_disc import Disc
import bnr_storage
import fog
import hog


INVENTORY = HERE / "overlay_inventory.json"
US = "SCUS_944.51_MAIN"


def fingerprint(data):
    return {"size": len(data), "sha256": hashlib.sha256(data).hexdigest()}


def standalone_payload(path, scope, expected_size, anchors, *, pal=False):
    data = path.read_bytes()
    full = fingerprint(data)
    if full != {"size": expected_size, "sha256": scope["file_sha256"]}:
        raise ValueError(f"{path}: standalone OVL file fingerprint differs")
    start, end = (int(scope[key], 16) for key in ("code_start", "code_end"))
    if not 0 <= start < end <= len(data):
        raise ValueError(f"{path}: invalid code scope")
    code = fingerprint(data[start:end])
    if code["sha256"] != scope["code_sha256"]:
        raise ValueError(f"{path}: standalone OVL code scope fingerprint differs")
    result = {**full, "code": {"start": start, **code},
              "prefix_unclassified": fingerprint(data[:start])}
    tail_start = end
    if path.name in anchors and (confirmed := initialized_data(data, end, path.name, anchors[path.name])):
        result["confirmed_data"] = confirmed
        tail_start += confirmed["size"]
    result["suffix_unclassified"] = {"start": tail_start, **fingerprint(data[tail_start:])}
    if pal and path.name in ("MENU.OVL", "MOVIE.OVL", "TITLE.OVL"):
        from standalone_data import classify
        return {**full, **classify("BIN/" + path.name, data, result)}
    return result


def initialized_data(data, start, name, us_data):
    part = data[start:start + len(us_data)]
    if part == us_data:
        relation = "identical"
    elif name == "TITLE.OVL" and len(part) == len(us_data) and all(
            (0x80000000 <= right < 0x80200000 if 0x80000000 <= left < 0x80200000 else right == left)
            for left, right in zip(words(us_data), words(part))):
        relation = "pointer_words_only"
    else:
        return None
    return {"start": start, **fingerprint(part), "vs_us": relation}


def standalone_data_anchors():
    scope = load_json(ROOT / "config/overlay_data_scope.json")["confirmed_data"]

    def verified(name, first, second):
        data = (ROOT / "analysis/disc1/extracted/BIN" / name).read_bytes()
        for row in (first, second):
            part = data[row["start"]:row["end"]]
            if fingerprint(part)["sha256"] != row["sha256"]:
                raise ValueError(f"US {name} .data fingerprints differ")
        if first["end"] != second["start"]:
            raise ValueError(f"US {name} data anchors are not contiguous")
        return data[first["start"]:second["end"]]

    by_name = {row["name"]: row for row in scope if "name" in row}
    movie_globals = by_name["movieGlobals"]
    movie_tail = next(row for row in scope if row["file"] == "MOVIE.OVL"
                      and row["start"] == movie_globals["end"])
    return {"MOVIE.OVL": verified("MOVIE.OVL", movie_globals, movie_tail),
            # The PAL code-end mapping already uses these 64 data bytes.
            "TITLE.OVL": verified("TITLE.OVL", by_name["mCardErrors"], by_name["mMpModelFilenames"])[:64]}


def standalone_inventory():
    us_files = load_json(ROOT / "config/overlay_data_scope.json")["retail_files"]
    us_scopes = load_json(ROOT / "config/overlay_code_scope.json")["overlays"]
    inventory = {scope["file"]: {"payloads": {}, "builds": {}} for scope in us_scopes}
    anchors = standalone_data_anchors()

    def add(version, directory, scope, size):
        file = scope["file"]
        row = inventory[file]
        payload = standalone_payload(directory / file, scope, size, anchors, pal=version != US)
        digest = payload.pop("sha256")
        previous = row["payloads"].setdefault(digest, payload)
        if previous != payload:
            raise ValueError(f"{file}: identical payload has different tracked scopes")
        row["builds"][version] = digest

    for scope in us_scopes:
        add(US, ROOT / "analysis/disc1/extracted",
            {**scope, "file_sha256": scope["sha256"]},
            us_files[Path(scope["file"]).name]["size"])
    for entry in registry()["builds"]:
        build = with_scope(entry)
        for scope in build["scope"]["overlays"].values():
            add(build["version"], ROOT / build["default_input"], scope, scope["file_size"])
    return inventory


def checked_slice(data, start, size, label):
    if start < 0 or size <= 0 or start + size > len(data):
        raise ValueError(f"{label}: invalid byte extent ({start}, {size})")
    return data[start:start + size]


def nested_payloads(data, label):
    overlay_offset, overlay_size = struct.unpack_from("<2I", data, 0x14)
    if overlay_size:
        yield "dlf_overlay", "overlay", checked_slice(data, overlay_offset, overlay_size, label)
    bnr_offset, bnr_size = struct.unpack_from("<2I", data, 0x6C)
    if bnr_size in (0, 0xCDCDCDCD):
        return
    if bnr_offset in (0, 0xCDCDCDCD):
        raise ValueError(f"{label}: missing BNR HOG offset")
    blocks = checked_slice(data, bnr_offset, bnr_size, f"{label}/BNR HOG")
    _, entries = hog.parse(blocks)
    for name, start, size in entries:
        if not name.upper().endswith(".BNR"):
            raise ValueError(f"{label}: unexpected BNR HOG member {name!r}")
        yield "bnr", name.upper(), checked_slice(blocks, start, size, f"{label}/{name}")


def relocated_moscow_fog(module, start, original, data):
    """The initializer passes the descriptor at +0x9B0 to EGSDisplayRegisterFogScrim."""
    site = {"MOSCOW2": 0x30, "MOSCOW3": 0x6F8}.get(module)
    if site is None or len(original) != 0x9F8 or len(data) < site + 8:
        return False
    high, low = struct.unpack_from("<II", data, site)
    if high >> 16 != 0x3C04 or low >> 16 != 0x2484:
        return False
    address = ((high & 0xFFFF) << 16) + struct.unpack_from("<h", data, site + 4)[0] - 0x9B0
    if not 0x80010000 <= address <= 0x80200000 - len(original) or address % 4:
        return False
    expected = bytearray(original)
    for field, offset in ((0, 0), (4, 0x3C8), (8, 0x790),
                          (0x1C, 0), (0x24, 0x3C8), (0x28, 0x5AC)):
        struct.pack_into("<I", expected, 0x9B0 + field, address + offset)
    return data[start:start + len(original)] == expected


def arena_switch_targets(image):
    """Read the signed low half of the table load, then normalize all case destinations."""
    if len(image) < 0xFE8:
        return None
    hi, index, lo = struct.unpack_from("<III", image, 0xF68)
    if hi >> 16 != 0x3C01 or index != 0x00220821 or lo >> 16 != 0x8C22:
        return None
    base = ((hi & 0xFFFF) << 16) + struct.unpack_from("<h", image, 0xF70)[0] - 0x40
    offsets = tuple(ptr - base for ptr in struct.unpack_from("<20I", image, 0x40))
    if (0x80010000 <= base <= 0x80200000 - 0xFE8 and base % 4 == 0
            and all(0xF54 <= off < 0xFE8 and off % 4 == 0 for off in offsets)):
        return offsets
    return None


def qualified_ranges(data, reference, us_bytes):
    evidence = {}

    def qualify(section, scope):
        start, end = int(scope["start"], 16), int(scope["end"], 16)
        if end > len(data):
            return None
        target = data[start:end]
        original = us_bytes[start:end]
        original_sha = fingerprint(original)["sha256"]
        if original_sha != scope["sha256"]:
            raise ValueError(f"{reference['id']}: reviewed US {section} fingerprint differs")
        if target == original:
            relation = "identical"
        elif section == "data" and relocated_moscow_fog(reference["id"], start, original, data):
            relation = "relocated_fog_pointers_only"
        elif section == "code" and direct_targets_only(original, target):
            relation = "direct_jump_targets_only"
        elif section == "code" and masked(words(original)) == masked(words(target)):
            relation = "masked_address_fields_only"
        else:
            return None
        return {"start": start, **fingerprint(target), "vs_us": relation}

    for section in ("code", "data"):
        if section in reference and (span := qualify(section, reference[section])):
            evidence[section] = span
    extra_data = [span for scope in reference.get("additional_data", [])
                  if (span := qualify("data", scope))]
    if table := reference.get("compiler_rdata"):
        if (reference["id"] != "ARENA1" or table["owner"] != "MultiPlayerWpnSnd"
                or (int(table["start"], 16), int(table["end"], 16)) != (0x40, 0x90)
                or fingerprint(us_bytes[0x40:0x90])["sha256"] != table["sha256"]):
            raise ValueError("Unexpected reviewed mission switch table")
        targets = arena_switch_targets(us_bytes)
        if (targets and arena_switch_targets(data) == targets
                and masked(words(data[0xF54:0xFE8])) == masked(words(us_bytes[0xF54:0xFE8]))):
            relation = "identical" if data[0x40:0x90] == us_bytes[0x40:0x90] else "relocated_switch_targets_only"
            extra_data.append({"start": 0x40, **fingerprint(data[0x40:0x90]), "vs_us": relation})
    if extra_data:
        evidence["additional_data"] = extra_data
    additional = [span for scope in reference.get("additional_code", [])
                  if (span := qualify("code", scope))]
    if additional:
        evidence["additional_code"] = additional
    if bnr_storage.storage(reference) and "code" in evidence:
        # Require the whole allocation to qualify before removing its storage.
        if any(data[bnr_storage.START:bnr_storage.END]):
            raise ValueError("Regional OBJ_RAIN storage is not empty")
        ranges = []
        for start, end in bnr_storage.RAIN_CODE:
            scope = {"start": hex(start), "end": hex(end),
                     "sha256": fingerprint(us_bytes[start:end])["sha256"]}
            span = qualify("code", scope)
            if not span:
                raise ValueError("Regional OBJ_RAIN instruction interval differs")
            ranges.append(span)
        evidence = {"code": ranges[0], "additional_code": ranges[1:]}
    return evidence


def direct_targets_only(original, target):
    def comparable(data):
        return [word & 0xFC000000 if word >> 26 in (2, 3) else word
                for (word,) in struct.iter_unpack("<I", data)]

    return comparable(original) == comparable(target)


def allocation_evidence(data, logical):
    if not logical or not data.startswith(logical):
        return {}
    result = {"logical_prefix": fingerprint(logical)}
    tail = data[len(logical):]
    if 0 < len(tail) < 2048 and (tail == bytes(len(tail)) or tail == b"\xcd" * len(tail)):
        result["verified_sector_padding"] = fingerprint(tail)
    return result


def image_path(directory, build, disc):
    if build["version"] == US:
        prefix = f"Syphon Filter 2 (USA) (Disc {disc})"
        candidates = [p for p in directory.glob("*.bin") if p.stem.startswith(prefix)]
    else:
        serial = re.escape(build["executable"][-2:])
        end = rf"\[Disc{disc}of2\] \[SCES-{0 if disc == 1 else 1}22{serial}\](?: \(EDC\))?"
        revision = next((v for v in ("1.0", "1.1") if build["id"].endswith(v)), None)
        candidates = [p for p in directory.glob("*.bin") if re.search(end + "$", p.stem)
                      and (revision is None or f"(v{revision})" in p.stem)]
    if len(candidates) != 1:
        raise ValueError(f"{build['version']} disc {disc}: expected one BIN image in {directory}; "
                         f"found {len(candidates)}")
    return candidates[0]


def disc_payloads(image, build, disc_number, standalone, observe):
    disc = Disc(image)
    try:
        files = {row["path"].upper(): row for row in disc.inventory()
                 if not row["is_directory"] and row["lba"] >= 16}

        def read(row, sector=0, size=None):
            size = row["size"] if size is None else size
            data = disc.read(row["lba"] + sector, size)
            if len(data) != size:
                raise ValueError(f"{image.name}: short read of {row['path']} at sector +{sector}")
            return data

        exe = build["executable"] if disc_number == 1 else {
            US: "SCUS_944.92",
        }.get(build["version"], build["executable"].replace("022.", "122."))
        raw_exe = read(files[exe])
        if fingerprint(raw_exe)["sha256"] != build["executable_sha256"]:
            raise ValueError(f"{image.name}: {exe} differs from the pinned executable")
        overlay_paths = {path for path in files if path.endswith((".OVL", ".BNR"))}
        if overlay_paths != standalone.keys():
            raise ValueError(f"{image.name}: standalone overlay inventory differs: "
                             f"{sorted(overlay_paths ^ standalone.keys())}")
        resident = {}
        for path, row in standalone.items():
            data = read(files[path])
            if fingerprint(data)["sha256"] != row["builds"][build["version"]]:
                raise ValueError(f"{image.name}: {path} differs from the standalone pin")
            resident[Path(path).name] = data

        fogs = 0
        for path, row in sorted(files.items()):
            if not path.endswith(".FOG"):
                continue
            label = f"{image.name}/{path}"
            magic, total, members = fog.parse(read(row, size=2048), name_len=20)
            if magic != 0x80000001 or not members or len(members) > 20:
                raise ValueError(f"{label}: invalid SF2 FOG directory")
            fogs += 1
            nested_overlay = None
            overlays = {}
            for name, start, count in members:
                if not count:
                    continue
                size = count * 2048
                if start < 1 or start + count > total or (start + count) * 2048 > row["size"]:
                    raise ValueError(f"{label}/{name}: FOG member outside file")
                if name.endswith(".OVL"):
                    if name in overlays:
                        raise ValueError(f"{label}: duplicate FOG member {name}")
                    overlays[name] = read(row, start, size)
                elif name == "DLF.RFF":
                    for kind, nested_name, payload in nested_payloads(
                            read(row, start, size), f"{label}/{name}"):
                        observe(kind, path, nested_name, payload)
                        if kind == "dlf_overlay":
                            nested_overlay = payload
            mission_names = overlays.keys() - resident.keys()
            for name, data in overlays.items():
                logical = resident.get(name)
                if logical is None and mission_names == {name}:
                    logical = nested_overlay
                observe("fog_overlay", path, name, data, logical)
        if not fogs:
            raise ValueError(f"{image.name}: no FOGs in disc inventory")
        return resident
    finally:
        disc.f.close()


def mission_inventory(image_dir, standalone):
    reference = {}
    for filename, kind, rows in (
            ("mission_overlay_scope", "fog_overlay", "overlays"), ("bnr_module_scope", "bnr", "modules")):
        for row in load_json(ROOT / f"config/{filename}.json")[rows]:
            data = (ROOT / row["input"]).read_bytes()
            if fingerprint(data) != {"size": row["file_size"], "sha256": row["file_sha256"]}:
                raise ValueError(f"{row['input']}: US mission or BNR input differs from pin")
            reference[kind, Path(row["file"]).name] = row, data
    proof = {"payloads": {}, "placements": {}, "fogs": {}, "layouts": {}, "discs": {}}
    us_provenance = load_json(ROOT / "config/progress" / US / "provenance.json")
    us_build = {"version": US, "executable": "SCUS_944.51",
                "executable_sha256": us_provenance["target_executable_sha256"]}
    observed_us = set()
    for build in [us_build, *registry()["builds"]]:
        discs = []
        for disc_number in (1, 2):
            layout = {}

            def observe(kind, path, name, data, logical=None):
                full = fingerprint(data)
                digest = full.pop("sha256")
                proof["payloads"].setdefault(digest, full)
                placement = {"payload": digest, **allocation_evidence(data, logical)}
                ref = reference.get((kind, name))
                if ref and (ranges := qualified_ranges(data, *ref)):
                    placement["reviewed_ranges"] = ranges
                if build["version"] == US:
                    observed_us.add(digest)
                members = layout.setdefault(path, {})
                key = f"{kind}/{name}"
                if key in members:
                    raise ValueError(f"{path}: duplicate {key}")
                members[key] = intern(proof["placements"], placement)

            image = image_path(image_dir, build, disc_number)
            disc_payloads(image, build, disc_number, standalone, observe)
            layout = {path: intern(proof["fogs"], members) for path, members in layout.items()}
            layout_key = intern(proof["layouts"], layout)
            discs.append(layout_key)
            print(f"{build['version']} disc {disc_number}: {len(layout)} FOGs", flush=True)
        proof["discs"][build["version"]] = discs
    if {row["file_sha256"] for row, _ in reference.values()} - observed_us:
        raise ValueError("Not all pinned US mission OVL and BNR payloads were found on the baseline discs")
    return proof


def intern(catalog, entry):
    digest = fingerprint(json.dumps(entry, sort_keys=True).encode())["sha256"]
    catalog.setdefault(digest, entry)
    return digest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--write", action="store_true", help="regenerate from local pinned inputs")
    mode.add_argument("--verify", action="store_true", help="compare against local pinned inputs")
    parser.add_argument("--images", type=Path, required=True,
                        help="local directory of extracted US and PAL retail BIN images")
    args = parser.parse_args()
    standalone = standalone_inventory()
    generated = {"schema_version": 1, "standalone": standalone,
                 "mission": mission_inventory(args.images, standalone)}
    if args.write:
        INVENTORY.write_text(json.dumps(generated, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    elif load_json(INVENTORY) != generated:
        raise SystemExit("Regional overlay inventory differs from the local pinned inputs")
    print(f"Verified standalone and FOG overlays for {len(registry()['builds'])} PAL builds and US retail")


if __name__ == "__main__":
    main()
