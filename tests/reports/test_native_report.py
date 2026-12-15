import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import bytematch


class NativeReportTests(unittest.TestCase):
    def setUp(self):
        config = json.loads(bytematch.CONFIG_PATH.read_bytes())
        path = ROOT / config["report_directory"] / config["version"] / "report.json"
        self.report = json.loads(path.read_bytes())
        self.script = next(u for u in self.report["units"]
                           if "level_scripts" in u["metadata"]["progress_categories"])

    def test_only_the_interpreter_inventory_is_separate(self):
        raw = json.dumps(self.report)
        native = bytematch.native_report(self.report)
        self.assertEqual(json.dumps(self.report), raw)
        full = self.report["measures"]
        view = native["measures"]
        self.assertEqual(view["total_units"], full["total_units"] - 26)
        self.assertEqual(int(view["total_data"]), int(full["total_data"]) - 97332)
        self.assertEqual(view["total_code"], full["total_code"])
        self.assertEqual(view["complete_units"], full["complete_units"])
        self.assertNotIn("level_scripts", {c["id"] for c in native["categories"]})
        self.assertEqual(native["units"], [u for u in self.report["units"]
                                           if "level_scripts" not in u["metadata"]["progress_categories"]])

    def test_unlinked_native_data_stays_in_scope(self):
        before = bytematch.native_report(self.report)["measures"]
        unit = next(u for u in self.report["units"]
                    if u["metadata"].get("complete") and int(u["measures"].get("total_data", 0)))
        unit["metadata"]["complete"] = False
        with self.assertRaises(ValueError):
            bytematch.native_report(self.report)
        full = self.report["measures"]
        full["complete_units"] -= 1
        full["complete_data"] = str(int(full["complete_data"]) - int(unit["measures"]["total_data"]))
        after = bytematch.native_report(self.report)["measures"]
        self.assertEqual(before["total_data"], after["total_data"])
        self.assertLess(after["complete_data_percent"], before["complete_data_percent"])

    def test_rejects_script_credit_or_missing_script(self):
        self.script["metadata"]["complete"] = True
        with self.assertRaises(ValueError):
            bytematch.native_report(self.report)
        self.report["units"].remove(self.script)
        with self.assertRaises(ValueError):
            bytematch.native_report(self.report)

    def test_module_projection_preserves_each_function_and_partial_link(self):
        native = bytematch.native_report(self.report)
        before = json.dumps(native)
        modules = bytematch.module_report(native)
        self.assertEqual(before, json.dumps(native))
        tiles = {u["name"]: u for u in modules["units"]}
        self.assertEqual(len(tiles), modules["measures"]["total_units"])
        self.assertLess(len(tiles), len(native["units"]))
        expected = {}
        for unit in native["units"]:
            path = unit["metadata"]["source_path"]
            key = path if path.startswith("src/") else unit["name"]
            self.assertEqual(tiles[key]["metadata"]["source_path"], path)
            expected.setdefault(key, []).extend(unit.get("functions", []))
        self.assertEqual({k: u["functions"] for k, u in tiles.items()}, expected)
        for key, value in native["measures"].items():
            if not key.endswith("_units"):
                self.assertEqual(modules["measures"][key], value)
        scenery = tiles["src/bnr/scen.c"]
        self.assertFalse(scenery["metadata"]["complete"])
        self.assertEqual(scenery["measures"]["complete_units"], 0)
        self.assertEqual(scenery["measures"]["complete_code"], "32")
        self.assertAlmostEqual(scenery["measures"]["complete_code_percent"], 3200 / 3032)
        self.assertNotIn("legacy_scenery", {c["id"] for c in modules["categories"]})
        self.assertNotIn("legacy_scenery", scenery["metadata"]["progress_categories"])

    def test_unmapped_units_stay_separate_and_unmatched_bytes_stay_unmatched(self):
        units = [{"name": name, "metadata": {"progress_categories": []},
                  "measures": {"total_code": "8", "matched_code": "0"}}
                 for name in ("first", "second")]
        native = {"measures": {"total_code": "16"}, "units": units, "categories": []}
        modules = bytematch.module_report(native)
        self.assertEqual([u["name"] for u in modules["units"]], ["first", "second"])
        self.assertEqual(modules["measures"]["complete_units"], 0)
        self.assertEqual(modules["units"][0]["measures"]["matched_code_percent"], 0)
        native["measures"]["matched_code"] = "8"
        with self.assertRaisesRegex(ValueError, "matched_code"):
            bytematch.module_report(native)
