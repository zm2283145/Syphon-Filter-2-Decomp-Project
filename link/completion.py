"""Project verified static links onto the existing US objdiff partition."""
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import bytematch
from main_data_progress import expected_main_data_units
from overlay_progress import expected_overlay_units


def covered(plan, spans, image, base):
    """Only whole tracked units count, even when the linker emits a larger table."""
    runs = []
    for a, b, kind in sorted(spans):
        if runs and a < runs[-1][1]:
            raise ValueError("Overlapping linked sections")
        if runs and (a, kind) == runs[-1][1:]:
            runs[-1] = (runs[-1][0], b, kind)
        else:
            runs.append((a, b, kind))
    result = set()
    for unit in plan:
        start = base + unit["file_offset"] if "file_offset" in unit else unit["address"]
        length = unit.get("allocation_size", unit["size"])
        end = start + length
        kind = unit["kind"]
        if not any(a <= start and end <= b and kind == k for a, b, k in runs):
            continue
        offset = start - base
        if (not unit["recovered"] or offset < 0 or end > base + len(image)
                or bytematch.sha256(image[offset:offset + length]) != unit["target_sha256"]):
            raise ValueError(f"Invalid linked allocation: {unit['name']}")
        result.add(unit["name"])
    return result


def linked_units(audit, image, config):
    # Complete each allocation against a single proof before taking the union.
    # A partial declaration in one ELF cannot complete a partial in another.
    if "bank_proofs_by_image" in audit:
        proofs = audit["bank_proofs_by_image"]
        if (len(proofs) != 2 or {n for p in proofs for n in p["closed_objects"]}
                != set(audit["closed_objects"])):
            raise ValueError("Inconsistent primary and joint link inventory")
        primary = {k: v for k, v in audit.items() if k != "bank_proofs_by_image"}
        return set.union(*(linked_units(primary | proof, image, config) for proof in proofs))
    target = audit.get("target")
    if target == "MAIN":
        plan = [dict(u, kind="code") for u in bytematch.expected_units(config)]
        plan.extend(expected_main_data_units())
    else:
        filename = audit.get("file", f"BIN/{target}.OVL")
        plan = [u for u in expected_overlay_units() if u["file"] == filename]
    spans = []
    for name in audit["closed_objects"]:
        for key, (address, size, _) in audit["objects_by_name"][name]["parts"].items():
            spans.append((address, address + size, "code" if key == ".text" else "data"))
    # Overlay support imports MAIN objects; only local fragments can count.
    for name in audit["support_objects"]:
        if (target != "MAIN" and not (target == "MOVIE" and name.startswith("MovieRdata_00008."))
                and not (target == "INIT" and name.startswith("InitRdata_00000."))
                and not (target == "MENU" and name.startswith("MenuRdata_00008."))
                and not (target == "TITLE" and name.startswith("TitleRdata_00008."))):
            continue
        for key, (address, size, _) in audit["objects_by_name"][name]["parts"].items():
            if key in (".data", ".rodata"):
                spans.append((address, address + size, "data"))
    return covered(plan, spans, image, audit["image_base"])


def update_measures(measures, units):
    measures["complete_units"] = len(units)
    for kind in ("code", "data"):
        key = "total_" + kind
        total = int(measures.get(key, 0))
        size = sum(int(u["measures"].get(key, 0)) for u in units)
        if size > int(measures.get("matched_" + kind, 0)):
            raise ValueError("Linked bytes exceed matched bytes")
        if total:
            measures["complete_" + kind] = str(size)
            measures["complete_" + kind + "_percent"] = 100 * size / total


def apply(report, names):
    linked = []
    for unit in report["units"]:
        complete = unit["name"] in names
        if complete:
            linked.append(unit)
            unit["metadata"]["complete"] = True
            update_measures(unit["measures"], [unit])
        else:
            unit["metadata"].pop("complete", None)
            measures = unit["measures"]
            measures.pop("complete_units", None)
            for kind in ("code", "data"):
                measures.pop("complete_" + kind, None)
                if int(measures.get("total_" + kind, 0)):
                    measures.pop("complete_" + kind + "_percent", None)
    if len(linked) != len(names) or not linked:
        raise ValueError("Invalid linked unit inventory")
    update_measures(report["measures"], linked)
    for category in report["categories"]:
        update_measures(category["measures"], [
            u for u in linked if category["id"] in u["metadata"]["progress_categories"]])


def stage(names):
    config = json.loads((ROOT / "config/bytematch.json").read_bytes())
    folder = ROOT / config["report_directory"] / config["version"]
    path = folder / "report.json"
    bytematch.prepare(config)
    report = json.loads(path.read_bytes())
    apply(report, names)
    bytematch.validate_report(report, bytematch.main_code_total(config), config)
    raw = (json.dumps(report, indent=2, ensure_ascii=False) + "\n").encode()
    provenance = folder / "provenance.json"
    hashes = json.loads(provenance.read_bytes())
    hashes["report_sha256"] = bytematch.sha256(raw)
    path.write_bytes(raw)
    provenance.write_bytes((json.dumps(hashes, indent=2) + "\n").encode())
    bytematch.prepare(config)


if __name__ == "__main__":
    config = json.loads((ROOT / "config/bytematch.json").read_bytes())
    raw = (ROOT / config["report_directory"] / config["version"] / "report.json").read_bytes()
    report = json.loads(raw)
    apply(report, {u["name"] for u in report["units"] if u["metadata"].get("complete") is True})
    if report != json.loads(raw):
        raise SystemExit("Inconsistent US linked measures; regenerate from the two-disc links")
