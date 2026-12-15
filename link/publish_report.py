"""Add audited native link views to validated ByteMatch artifacts, not retail pins."""
import argparse
from itertools import groupby
import json
import os
from pathlib import Path

import completion
from completion import ROOT, bytematch


RECEIPTS = Path(__file__).with_name("pal_links.json")
US = json.loads(bytematch.CONFIG_PATH.read_bytes())["version"]


def linker_digest():
    files = sorted(p.relative_to(ROOT).as_posix() for p in (ROOT / "link").rglob("*")
                   if p.suffix in (".py", ".c", ".h") and p != Path(__file__).resolve())
    return bytematch.sha256(b"".join(name.encode() + b"\0" + (ROOT / name).read_bytes().replace(b"\r\n", b"\n")
                                    for name in files))


def provider(unit):
    name = unit["name"].removeprefix("RegionalOverlayScope_")
    # MAIN and MOVIE have separate MemCardCallback definitions.
    if "movie_sdk" in unit["metadata"]["progress_categories"] and name != "MovieSDK_MemCardCallback":
        return name.removeprefix("MovieSDK_")
    return name.removeprefix("EnglishData_").removeprefix("LocalizedData_")


def audited_indices(units, audit):
    groups = audit["groups"]
    if groups["SHARED"]["rejected"]:
        raise ValueError("Rejected shared link references")
    linked = {name for group in groups.values() for name in group["linked"]}
    data = audit["linked_data"]
    seen = set()
    indices = []
    for index, unit in enumerate(units):
        if "level_scripts" in unit["metadata"]["progress_categories"]:
            continue
        name = provider(unit)
        if name in seen:
            raise ValueError(f"Ambiguous PAL provider: {name}")
        seen.add(name)
        size = int(unit["measures"].get("total_data", 0))
        if size and name in data and data[name] != size:
            raise ValueError(f"Partial PAL data allocation: {name}")
        if name in (data if size else linked):
            indices.append(index)
    if set(data) - seen:
        raise ValueError("Unknown PAL data providers")
    return indices


def summary(units):
    result = {key: dict(code=0, data=0, functions=0) for key in ("MAIN", "overlays")}
    names = []
    for unit in units:
        names.append(unit["name"])
        tags = unit["metadata"]["progress_categories"]
        scope = result["MAIN" if "main_code" in tags or "main_data" in tags else "overlays"]
        for kind in scope:
            scope[kind] += int(unit["measures"].get("total_" + kind, 0))
    return dict(totals=result, linked_names_sha256=bytematch.sha256(json.dumps(sorted(names)).encode()))


def receipt(folder, path):
    raw = path.read_bytes()
    audit = json.loads(raw)
    binding = (folder / "provenance.json").read_bytes().replace(b"\r\n", b"\n")
    pins = json.loads(binding)
    report = (folder / "report.json").read_bytes().replace(b"\r\n", b"\n")
    if (audit["version"] != folder.name or audit["executable_sha256"] != pins["target_executable_sha256"]
            or bytematch.sha256(report) != pins["report_sha256"]):
        raise ValueError(f"Wrong PAL audit or report for {folder.name}")
    units = json.loads(report)["units"]
    indices = audited_indices(units, audit)
    # Half-open runs in the hash-pinned retail order keep the positive list compact.
    runs = []
    for _, group in groupby(enumerate(indices), key=lambda pair: pair[1] - pair[0]):
        members = list(group)
        runs.append([members[0][1], members[-1][1] + 1])
    linked = summary(units[i] for i in indices)
    if linked["totals"] != audit["totals"]:
        raise ValueError(f"PAL provider totals differ for {folder.name}")
    return dict(audit_sha256=bytematch.sha256(raw), provenance_sha256=bytematch.sha256(binding),
                linked_runs=runs, **linked)


def apply_receipt(report, proof):
    units = report["units"]
    names = set()
    end = 0
    for first, stop in proof["linked_runs"]:
        if not end <= first < stop <= len(units):
            raise ValueError("Invalid PAL link run")
        end = stop
        names.update(u["name"] for u in units[first:stop])
    actual = summary(u for u in units if u["name"] in names)
    if any(proof[key] != value for key, value in actual.items()):
        raise ValueError("Inconsistent PAL linked inventory")
    completion.apply(report, names)


def add_views(report):
    eligible, code, data, legacy = [], [], [], []
    for unit in report["units"]:
        tags = unit["metadata"]["progress_categories"]
        name = unit["name"].removeprefix("RegionalOverlayScope_")
        view = bytematch.us_view(name, int(unit["measures"].get("total_code", 0)), tags)
        if view in (None, "legacy_scenery"):
            if unit["metadata"].get("complete"):
                raise ValueError(f"Excluded unit has link credit: {name}")
            if view:
                legacy.append(unit)
            continue
        eligible.append(unit)
        if view == "native_data":
            data.append(unit)
        else:
            if unit["measures"]["total_functions"] != 1:
                raise ValueError(f"Expected one function per code unit: {name}")
            code.append(unit)
    if {provider(u) for u in legacy} != set(bytematch.LEGACY_SCENERY):
        raise ValueError("Missing legacy scenery")
    count = sum(bool(u["metadata"].get("complete")) for u in code)
    label = f"Nonlegacy native ({count:,}/{len(code):,} functions linked, native data included)"
    views = [("native_nonlegacy", label, eligible),
             ("code_nonlegacy", "Nonlegacy functions (one per unit)", code),
             ("native_data", "Native data (excludes scripts)", data),
             ("legacy_scenery", "Legacy TRAIN scenery (matched, not linked)", legacy)]
    existing = {c["id"] for c in report["categories"]}
    added = []
    for key, label, members in views:
        if key in existing or (key == "code_nonlegacy" and "us_code_nonlegacy" in existing):
            continue
        for unit in members:
            unit["metadata"]["progress_categories"].append(key)
        added.append(dict(id=key, name=label, measures=bytematch.module_measures(members)))
    report["categories"][:0] = added
    return eligible


def main_report(report, eligible):
    """Recount the fixed eligibility partition, never filter on link success."""
    measures = bytematch.module_measures(eligible)
    full = report["measures"]
    if (int(full["total_code"]) - int(measures["total_code"]) != sum(bytematch.LEGACY_SCENERY.values())
            or full["total_functions"] - measures["total_functions"] != len(bytematch.LEGACY_SCENERY)
            or any(int(measures[key]) != int(full[key]) for key in ("complete_code", "complete_data", "complete_units"))):
        raise ValueError("Native projection changed link credit or excluded nonlegacy code")
    categories = []
    for category in report["categories"]:
        members = [u for u in eligible if category["id"] in u["metadata"]["progress_categories"]]
        if members:
            categories.append(dict(category, measures=bytematch.module_measures(members)))
    return dict(report, units=eligible, categories=categories, measures=measures)


def write_report(folder, report):
    folder.mkdir(exist_ok=True)
    (folder / "report.json").write_bytes((json.dumps(report, indent=2, ensure_ascii=False) + "\n").encode())


def publish(version):
    output = ROOT / "local/build/bytematch" / version
    path = output / "native/report.json" if version == US else output / "report.json"
    raw = path.read_bytes().replace(b"\r\n", b"\n")
    report = json.loads(raw)
    if version != US:
        proofs = json.loads(RECEIPTS.read_bytes())
        proof = proofs["versions"][version]
        binding = (ROOT / "regional/progress" / version / "provenance.json").read_bytes().replace(b"\r\n", b"\n")
        if (proofs["linker_sha256"] != linker_digest()
                or proof["provenance_sha256"] != bytematch.sha256(binding)
                or json.loads(binding)["report_sha256"] != bytematch.sha256(raw)):
            raise ValueError(f"Stale PAL link evidence: {version}")
        apply_receipt(report, proof)
    eligible = add_views(report)
    write_report(output / "linked", main_report(report, eligible))
    if version != US:
        write_report(output / "retail", report)
        if os.environ.get("GITHUB_OUTPUT"):
            with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
                stream.write(f"retail={version.removesuffix('_MAIN')}_RETAIL\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    options = parser.add_mutually_exclusive_group(required=True)
    options.add_argument("--version")
    options.add_argument("--record", type=Path, help="Directory of verified <version>/audit.json files")
    args = parser.parse_args()
    if args.record:
        versions = {p.name: receipt(p, args.record / p.name / "audit.json")
                    for p in sorted((ROOT / "regional/progress").glob("SCES_*"))}
        document = dict(linker_sha256=linker_digest(), versions=versions)
        RECEIPTS.write_bytes((json.dumps(document, indent=2) + "\n").encode())
    else:
        publish(args.version)
