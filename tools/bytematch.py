"""Stage and verify the retail main-code objdiff report for ByteMatch."""

import argparse
import hashlib
import json
import os
import shutil
import struct
from pathlib import Path, PurePosixPath


ROOT = Path(__file__).resolve().parents[1]
CONFIG_PATH = ROOT / "config/bytematch.json"


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def source_digest():
    digest = hashlib.sha256()
    paths = []
    for folder in ("src", "include", "config", "tools"):
        directory = ROOT / folder
        if directory.exists():
            paths.extend(
                path for path in directory.rglob("*")
                if path.is_file()
                and "progress" not in path.relative_to(ROOT).parts
                and "__pycache__" not in path.parts
                and path.suffix != ".pyc"
            )
    for path in sorted(paths):
        relative = path.relative_to(ROOT).as_posix()
        data = path.read_bytes().replace(b"\r\n", b"\n")
        digest.update(relative.encode() + b"\0" + bytes.fromhex(sha256(data)))
    return digest.hexdigest()


def scope(config):
    start, end, expected_hash = (
        config.get("code_start"), config.get("code_end_exclusive"),
        config.get("code_sha256")
    )
    if not (start and end and expected_hash):
        raise ValueError("Retail main-code range and hash are not established yet")
    start, end = int(start, 16), int(end, 16)
    if start < 0x80010000 or end <= start or (start | end) & 3:
        raise ValueError("Invalid four-byte-aligned code range")
    return start, end, expected_hash


def expected_units(config):
    """Partition the entire retail .text into recovered functions and gaps."""
    start, end, _ = scope(config)
    functions = []
    names = set()
    for manifest_name in ("shared_functions", "sf2_functions"):
        manifest = json.loads((ROOT / "config" / f"{manifest_name}.json").read_text())
        if (manifest["version"] != config["version"]
                or manifest["target_executable_sha256"] != config["target_executable_sha256"]):
            raise ValueError(f"{manifest_name} does not target the configured retail EXE")
        for function in manifest["functions"]:
            if function.get("scope", "main_core") != "main_core":
                continue
            name = function["name"]
            if name in names:
                raise ValueError(f"Duplicate recovered function: {name}")
            names.add(name)
            functions.append({
                "name": name, "address": int(function["address"], 16),
                "size": function["size"], "source_path": function["source_path"],
                "target_sha256": function["target_sha256"],
                "manifest": manifest_name, "recovered": True,
            })
    functions.sort(key=lambda item: item["address"])
    units = []
    cursor = start
    for function in functions:
        address = function["address"]
        if (address < cursor or address + function["size"] > end
                or (address | function["size"]) & 3):
            raise ValueError(f"Overlapping or out-of-scope function: {function['name']}")
        if cursor < address:
            units.append({
                "name": f"Unrecovered_{cursor:08X}_{address:08X}",
                "address": cursor, "size": address - cursor, "recovered": False,
            })
        units.append(function)
        cursor = address + function["size"]
    if cursor < end:
        units.append({
            "name": f"Unrecovered_{cursor:08X}_{end:08X}",
            "address": cursor, "size": end - cursor, "recovered": False,
        })
    if sum(unit["size"] for unit in units) != end - start:
        raise ValueError("Code units do not cover the configured retail .text")
    return units


def verify_target(path, config):
    raw = path.read_bytes()
    if not raw.startswith(b"PS-X EXE") or sha256(raw) != config["target_executable_sha256"]:
        raise ValueError("Target is not the configured NTSC-U retail executable")
    load, payload_size = struct.unpack_from("<II", raw, 0x18)
    start, end, expected_hash = scope(config)
    if start < load or end > load + payload_size or len(raw) < 2048 + payload_size:
        raise ValueError("Configured code range lies outside the PS-X payload")
    code = raw[2048 + start - load:2048 + end - load]
    if sha256(code) != expected_hash:
        raise ValueError("Configured main-code hash does not match retail target")
    return end - start


def validate_report(report, expected_total, config):
    if not isinstance(report, dict) or not isinstance(report.get("version"), int):
        raise ValueError("Expected a versioned objdiff JSON report")
    measures = report.get("measures", {})
    total = int(measures.get("total_code", -1))
    matched = int(measures.get("matched_code", -1))
    if total != expected_total or not 0 <= matched <= total:
        raise ValueError("Objdiff code totals do not match the configured retail scope")
    units = report.get("units")
    expected = expected_units(config)
    if not isinstance(units, list) or len(units) != len(expected):
        raise ValueError("Objdiff report does not cover every retail code unit")
    for unit, planned in zip(units, expected):
        if not isinstance(unit, dict) or unit.get("name") != planned["name"]:
            raise ValueError("Objdiff unit names or order differ from the retail partition")
        measures = unit.get("measures", {})
        if (int(measures.get("total_code", -1)) != planned["size"]
                or int(measures.get("matched_code", 0)) !=
                (planned["size"] if planned["recovered"] else 0)):
            raise ValueError(f"Incorrect matched bytes for {planned['name']}")
        metadata = unit.get("metadata", {})
        if planned["recovered"]:
            source = metadata.get("source_path")
            if source != planned["source_path"]:
                raise ValueError(f"Incorrect source path for {planned['name']}")
            relative = PurePosixPath(source.replace("\\", "/"))
            candidate = ROOT.joinpath(*relative.parts)
            if (relative.is_absolute() or ".." in relative.parts
                    or not candidate.resolve().is_relative_to(ROOT.resolve())
                    or not candidate.exists()):
                raise ValueError("Unit source_path must exist inside this repository")
        elif metadata.get("source_path") or not metadata.get("auto_generated"):
            raise ValueError("Unrecovered region must not claim an authored source")
    if matched != sum(unit["size"] for unit in expected if unit["recovered"]):
        raise ValueError("Report matched-code total differs from exact recovered functions")

    def metadata_only(value):
        if isinstance(value, dict):
            for key, child in value.items():
                if key.lower() in {"instructions", "raw_bytes", "binary", "source_code", "base64"}:
                    raise ValueError("Report must contain metadata, not game code or binaries")
                metadata_only(child)
        elif isinstance(value, list):
            for child in value:
                metadata_only(child)

    metadata_only(report)


def prepare(config):
    version = config["version"]
    folder = ROOT / config["report_directory"] / version
    report_path = folder / "report.json"
    if not report_path.exists():
        return None
    if not config["matching_build_ready"]:
        raise ValueError("A report exists but the matching build is marked unready")
    start, end, expected_code_hash = scope(config)
    raw = report_path.read_bytes()
    provenance = json.loads((folder / "provenance.json").read_text())
    if provenance != {
        "report_sha256": sha256(raw),
        "source_digest": source_digest(),
        "target_executable_sha256": config["target_executable_sha256"],
        "code_start": f"0x{start:08X}",
        "code_end_exclusive": f"0x{end:08X}",
        "code_sha256": expected_code_hash,
    }:
        raise ValueError("Staged report provenance is stale or incomplete")
    validate_report(json.loads(raw), end - start, config)
    output = ROOT / "local/build/bytematch" / version
    output.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(report_path, output / "report.json")
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ci", action="store_true")
    parser.add_argument("--stage-report", type=Path)
    parser.add_argument("--target-exe", type=Path)
    args = parser.parse_args()
    config = json.loads(CONFIG_PATH.read_text())
    if args.stage_report:
        if not args.target_exe:
            parser.error("--stage-report requires --target-exe")
        if not config["matching_build_ready"]:
            raise ValueError("First establish the retail code scope and matching build")
        expected_total = verify_target(args.target_exe, config)
        raw = args.stage_report.read_bytes()
        validate_report(json.loads(raw), expected_total, config)
        start, end, expected_code_hash = scope(config)
        folder = ROOT / config["report_directory"] / config["version"]
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "report.json").write_bytes(raw)
        provenance = {
            "report_sha256": sha256(raw),
            "source_digest": source_digest(),
            "target_executable_sha256": config["target_executable_sha256"],
            "code_start": f"0x{start:08X}",
            "code_end_exclusive": f"0x{end:08X}",
            "code_sha256": expected_code_hash,
        }
        (folder / "provenance.json").write_text(
            json.dumps(provenance, indent=2) + "\n", encoding="utf-8"
        )
    output = prepare(config)
    ready = output is not None
    message = (f"ByteMatch artifact ready: {output}" if ready else
               "ByteMatch is registered; awaiting a genuine retail objdiff report.")
    print(message)
    if args.ci:
        if os.environ.get("GITHUB_OUTPUT"):
            with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
                stream.write(f"ready={str(ready).lower()}\n")
        if os.environ.get("GITHUB_STEP_SUMMARY"):
            with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as stream:
                stream.write(message + "\n")


if __name__ == "__main__":
    main()
