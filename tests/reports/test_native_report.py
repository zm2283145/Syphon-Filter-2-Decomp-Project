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
