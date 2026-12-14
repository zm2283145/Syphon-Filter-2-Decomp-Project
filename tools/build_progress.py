"""Build a scoped objdiff report from locally supplied SF2 retail files.

The executable, target ELF slices, compiled objects, and generated objdiff
configuration remain ignored under local/. Only the metadata-only report and
its provenance are staged for Git and ByteMatch.
"""

import argparse
import json
from pathlib import Path
import subprocess
import sys

import bnr_storage
import particle_storage
import sdk_tags
from bootstrap_matching import ROOT, bootstrap, unit_dir
from bytematch import (CONFIG_PATH, call_targets, expected_units, scope, sha256,
                       scan_direct_call_targets, verify_target)
from elf32 import function_bytes, read_elf, write_data_elf, write_text_elf
from extract_mission_overlays import extract_verified
from match_shared import target_code
from overlay_progress import (category_membership, expected_overlay_units,
                              progress_categories, verify_overlay_inputs)
from main_data_progress import (expected_main_data_units, retail_slice,
                                verify_main_data_inputs)
from level_script_progress import (expected_level_script_units, extract_level_scripts,
                                   verify_level_script_inputs)
from level_script_asm import assemble as assemble_level_script


MANIFESTS = ("shared_functions", "sf2_functions", "overlay_functions",
             "mission_overlay_functions", "movie_sdk_c", "movie_sdk_asm")


def linked_switch_table(unit, path):
    """Use the same linked C object as the owner, with no alignment-fill credit."""
    elf = read_elf(path)
    owners = [sym for sym in elf["symbols"] if sym["name"] == unit["owner"] and sym["type"] == 2]
    tables = [s for s in elf["sections"] if s["name"] == ".rdata"]
    if (elf["type"] != 2 or len(owners) != 1 or len(tables) != 1
            or owners[0]["value"] != unit["owner_address"] or owners[0]["size"] != unit["owner_size"]
            or sha256(function_bytes(path, unit["owner"])) != unit["owner_sha256"]):
        raise ValueError(f"Missing or stale switch table owner: {unit['name']}")
    table = tables[0]
    data = table["data"]
    if (table["type"] != 1 or table["flags"] & 7 != 2 or table["address"] != unit["address"]
            or len(data) != unit["size"] or sha256(data) != unit["target_sha256"]):
        raise ValueError(f"Invalid linked switch table: {unit['name']}")
    for pos in range(0, len(data), 4):
        offset = int.from_bytes(data[pos:pos + 4], "little") - unit["owner_address"]
        if offset & 3 or not 0 <= offset < unit["owner_size"]:
            raise ValueError(f"Switch target outside owner: {unit['name']}")
    return data


def build(executable, disc1_archive=None, disc2_archive=None):
    config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))
    if not executable.is_relative_to(ROOT):
        raise ValueError("Keep the retail executable under the ignored SF2 workspace")
    # Preserve the checkout path: analysis may be a junction to verified local inputs.
    relative = executable.relative_to(ROOT)
    if relative.parts[:1] != ("analysis",) or ".." in relative.parts:
        raise ValueError("Keep the retail executable under the ignored SF2 workspace")
    verify_target(executable, config)
    start, end, _ = scope(config)
    image = executable.read_bytes()
    if scan_direct_call_targets(image, config) != call_targets(config):
        raise ValueError("Tracked JAL targets differ from the supplied retail code")
    extract_verified(disc1_archive, disc2_archive)
    overlays = verify_overlay_inputs(executable)
    import movie_sdk
    movie_sdk.rebuild(overlays[movie_sdk.FILE], output=ROOT / "local/build/movie_sdk")
    verify_main_data_inputs(executable.read_bytes())
    if disc1_archive is not None:
        extract_level_scripts(disc1_archive, disc2_archive)
    scripts = verify_level_script_inputs()
    objdiff = bootstrap()
    units = []
    output = ROOT / "local/build/bytematch" / config["version"]
    output.mkdir(parents=True, exist_ok=True)

    for manifest_name in MANIFESTS:
        manifest_path = ROOT / "config" / f"{manifest_name}.json"
        subprocess.run([sys.executable, "tools/match_shared.py", "--exe",
                        executable.relative_to(ROOT).as_posix(), "--manifest",
                        manifest_path.relative_to(ROOT).as_posix()], cwd=ROOT, check=True)
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
        build_path = ROOT / "local/build" / manifest_name
        result = json.loads((build_path / "build.json").read_text(encoding="utf-8"))
        if (result["verification_mode"] != "retail_bytes"
                or not all(row["exact"] for row in result["functions"])):
            raise ValueError(f"{manifest_name} was not exactly rebuilt against retail bytes")

    subprocess.run([sys.executable, "tools/match_title_modes.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_movies.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_filename_array.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_mode.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_cheat_keys.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_modes.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_movie_globals.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_main_entries.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_options_entries.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_player_entries.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_controller_entries.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_controller_assignments.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_score_time_ptrs.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_volume_ptrs.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_handicap_ptrs.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_model_filenames.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_card_errors_pointer.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_mp_setup_globals.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_filename_letter_pointers.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_title_query_namer_state.py"], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_sdk.py", "--exe",
                    executable.relative_to(ROOT).as_posix()], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_main_data.py", "--exe",
                    executable.relative_to(ROOT).as_posix()], cwd=ROOT, check=True)
    subprocess.run([sys.executable, "tools/match_overlay_data.py", "--verify"], cwd=ROOT, check=True)

    for unit in expected_units(config):
        address, length = unit["address"], unit.get("allocation_size", unit["size"])
        if not start <= address < end or address + length > end:
            raise ValueError(f"Out-of-scope unit: {unit['name']}")
        target = target_code(image, address, length)
        if unit["recovered"]:
            directory = ROOT / "local/build" / unit["manifest"] / unit_dir(unit["name"])
            target_path, base_path = directory / "target.elf", directory / "base.elf"
            if (function_bytes(target_path, unit["name"]) != target
                    or function_bytes(base_path, unit["name"]) != target
                    or sha256(target) != unit["target_sha256"]):
                raise ValueError(f"Stale or nonmatching build: {unit['name']}")
            if unit["name"] == particle_storage.OWNER:
                code = particle_storage.code_view(read_elf(directory / "function.elf"), target)
                target_path, base_path = directory / "target_code.elf", directory / "base_code.elf"
                write_text_elf(target_path, code, address, unit["name"])
                write_text_elf(base_path, code, address, unit["name"])
            metadata = {"source_path": unit["source_path"]}
        else:
            target_path = output / f"{unit['name']}.elf"
            write_text_elf(target_path, target, address, functions=[
                (symbol["name"], symbol["offset"], symbol["size"])
                for symbol in unit["symbols"]
            ])
            base_path = None
            metadata = {"auto_generated": True}
        metadata["progress_categories"] = category_membership({**unit, "category": "main_code"})
        row = {"name": unit["name"], "target_path": str(target_path),
               "metadata": metadata}
        if base_path is not None:
            row["base_path"] = str(base_path)
        units.append(row)

    for unit in expected_overlay_units():
        payload = overlays[unit["file"]][unit["file_offset"]:
                                          unit["file_offset"] + unit.get("allocation_size", unit["size"])]
        if unit["recovered"]:
            if unit["kind"] == "data" and (unit["manifest"] == "overlay_data" or "owner" in unit):
                if "owner" in unit:
                    path = ROOT / "local/build" / unit["manifest"] / unit_dir(unit["owner"])
                    compiled = linked_switch_table(unit, path / "function.elf")
                else:
                    compiled = (ROOT / "local/build/overlay_data" / f"{unit['name']}.bin").read_bytes()
                if compiled != payload or sha256(compiled) != unit["target_sha256"]:
                    raise ValueError(f"Source-built {unit['name']} differs from retail data")
                directory = output / unit["name"]
                directory.mkdir(parents=True, exist_ok=True)
                target_path, base_path = directory / "target.elf", directory / "base.elf"
                write_data_elf(target_path, payload)
                write_data_elf(base_path, compiled)
            elif unit["kind"] == "data":
                binary = {"mModes": "mModes.bin",
                          "mTitleModeMovies": "movies.bin",
                          "mFilenameArray": "movies.bin",
                          "mTitleMpMode_mMpPositions": "movies.bin",
                          "mTitleCheatKeys": "movies.bin",
                          "mMpModes": "movies.bin",
                          "movieGlobals": "movies.bin",
                          "mMpMainEntries": "movies.bin",
                          "mMpOptionsEntries": "movies.bin",
                          "mMpPlayerEntries": "movies.bin",
                          "mMpControllerEntries": "movies.bin",
                          "controllerAssignments": "movies.bin",
                          "mMpScorePtr_mMpTimePtr": "movies.bin",
                          "mMpVolumePtrs": "movies.bin",
                          "mMpPlayerHandicapPtr": "movies.bin",
                          "mMpModelFilenames": "movies.bin",
                          "mCardErrors": "movies.bin",
                          "mMpSetupGlobals": "movies.bin",
                          "mFilenameLettersPointers": "movies.bin",
                          "titleQueryNamerState": "movies.bin"}[unit["name"]]
                compiled = (ROOT / "local/build" / unit["manifest"] / binary).read_bytes()
                if compiled != payload or sha256(compiled) != unit["target_sha256"]:
                    raise ValueError(f"Source-built {unit['name']} differs from retail data")
                directory = output / unit["name"]
                directory.mkdir(parents=True, exist_ok=True)
                target_path, base_path = directory / "target.elf", directory / "base.elf"
                write_data_elf(target_path, payload)
                write_data_elf(base_path, compiled)
            else:
                directory = ROOT / "local/build" / unit["manifest"] / unit_dir(unit["name"])
                target_path, base_path = directory / "target.elf", directory / "base.elf"
                target = function_bytes(target_path, unit["name"])
                compiled = function_bytes(base_path, unit["name"])
                if (target != payload or compiled != payload
                        or sha256(payload) != unit["target_sha256"]):
                    raise ValueError(f"Stale or nonmatching overlay build: {unit['name']}")
                if "storage" in unit:
                    # Preserve the full matching ELFs. Only objdiff sees the compact view.
                    view = output / unit["name"]
                    view.mkdir(parents=True, exist_ok=True)
                    target_path, base_path = view / "target.elf", view / "base.elf"
                    for path, raw in ((target_path, target), (base_path, compiled)):
                        write_text_elf(path, bnr_storage.code_view(unit, raw),
                                       unit["file_offset"], unit["name"])
            metadata = {"source_path": unit["source_path"]}
        else:
            target_path = output / f"{unit['name']}.elf"
            if unit["kind"] == "code":
                write_text_elf(target_path, payload, unit["file_offset"],
                               functions=[(symbol["name"], symbol["offset"], symbol["size"])
                                          for symbol in unit["symbols"]])
            else:
                write_data_elf(target_path, payload)
            base_path = None
            metadata = {"auto_generated": True}
        metadata["progress_categories"] = category_membership(unit)
        row = {"name": unit["name"], "target_path": str(target_path),
               "metadata": metadata}
        if base_path is not None:
            row["base_path"] = str(base_path)
        units.append(row)

    signatures = sdk_tags.verify_tags(image, json.loads(
        (ROOT / "config/sdk_functions.json").read_text())["functions"])
    for unit in expected_main_data_units():
        payload = retail_slice(image, unit["address"], unit["size"])
        if unit["recovered"]:
            compiled = (signatures[unit["address"]] if unit["manifest"] == "sdk_tags" else
                        (ROOT / "local/build/main_data" / f"{unit['name']}.bin").read_bytes())
            if compiled != payload or sha256(compiled) != unit["target_sha256"]:
                raise ValueError(f"Source-built {unit['name']} differs from retail main data")
            directory = output / unit["name"]
            directory.mkdir(parents=True, exist_ok=True)
            target_path, base_path = directory / "target.elf", directory / "base.elf"
            write_data_elf(target_path, payload)
            write_data_elf(base_path, compiled)
            metadata = {"source_path": unit["source_path"]}
        else:
            target_path = output / f"{unit['name']}.elf"
            write_data_elf(target_path, payload)
            base_path = None
            metadata = {"auto_generated": True}
        metadata["progress_categories"] = category_membership(unit)
        row = {"name": unit["name"], "target_path": str(target_path),
               "metadata": metadata}
        if base_path is not None:
            row["base_path"] = str(base_path)
        units.append(row)

    for unit in expected_level_script_units():
        payload = scripts[unit["file"]][:unit["size"]]
        if unit["recovered"]:
            compiled = assemble_level_script(
                (ROOT / unit["source_path"]).read_text(encoding="latin-1"))
            if compiled != payload or sha256(compiled) != unit["target_sha256"]:
                raise ValueError(f"Assembled {unit['name']} differs from the retail script")
            directory = output / unit["name"]
            directory.mkdir(parents=True, exist_ok=True)
            target_path, base_path = directory / "target.elf", directory / "base.elf"
            write_data_elf(target_path, payload)
            write_data_elf(base_path, compiled)
            units.append({"name": unit["name"], "target_path": str(target_path),
                          "base_path": str(base_path),
                          "metadata": {"source_path": unit["source_path"],
                                       "progress_categories": category_membership(unit)}})
            continue
        target_path = output / f"{unit['name']}.elf"
        write_data_elf(target_path, payload)
        units.append({"name": unit["name"], "target_path": str(target_path),
                      "metadata": {"auto_generated": True,
                                   "progress_categories": category_membership(unit)}})

    (output / "objdiff.json").write_text(json.dumps({
        "build_target": False, "build_base": False,
        "progress_categories": progress_categories(),
        "units": units,
    }, indent=2) + "\n", encoding="utf-8")
    report_path = output / "report.json"
    subprocess.run([str(objdiff), "report", "generate", "-p", str(output),
                    "-o", str(report_path), "-f", "json-pretty"], cwd=ROOT, check=True)
    # objdiff omits zero-valued data-match fields for target-only sections.
    # Record an explicit zero so ByteMatch can display the data denominator.
    report = json.loads(report_path.read_text(encoding="utf-8"))
    data_rows = [report] + report["categories"] + [
        row for row in report["units"]
        if {"overlay_data", "main_data", "level_scripts"} & set(
            row.get("metadata", {}).get("progress_categories", []))
    ]
    for row in data_rows:
        measures = row["measures"]
        if int(measures.get("total_data", 0)) and "matched_data" not in measures:
            measures["matched_data"] = "0"
            measures["matched_data_percent"] = 0.0
    report_path.write_bytes((json.dumps(report, indent=2) + "\n").encode("utf-8"))
    subprocess.run([sys.executable, "tools/bytematch.py", "--stage-report",
                    str(report_path), "--target-exe", str(executable)], cwd=ROOT, check=True)
    print(f"Staged ByteMatch report from {len(units)} code/data units.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--target-exe", type=Path, required=True)
    parser.add_argument("--disc1-archive", type=Path)
    parser.add_argument("--disc2-archive", type=Path)
    args = parser.parse_args()
    executable = args.target_exe if args.target_exe.is_absolute() else ROOT / args.target_exe
    build(executable, args.disc1_archive, args.disc2_archive)


if __name__ == "__main__":
    main()
