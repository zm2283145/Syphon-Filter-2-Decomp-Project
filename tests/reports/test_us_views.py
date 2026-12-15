import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / d) for d in ("tools", "link")]
import bytematch
import completion


class USViewTests(unittest.TestCase):
    def test_legacy_view_is_fixed_by_owner_and_size(self):
        categories = ["overlays", "overlay_obj_scen", "overlay_code"]
        for name, length in (("OBJ_SCEN_0000", 912), ("OBJ_SCEN_0390", 464),
                             ("OBJ_SCEN_0560", 64), ("OBJ_SCEN_05C0", 1560)):
            self.assertEqual(bytematch.us_view(name, length, categories), "legacy_scenery")
            for bad_size, bad_categories in ((length + 4, categories), (length, ["main_code"])):
                with self.assertRaisesRegex(ValueError, "legacy scenery"):
                    bytematch.us_view(name, bad_size, bad_categories)
        self.assertEqual(bytematch.us_view("OBJ_SCEN_05A0", 32, categories), "us_code_nonlegacy")
        self.assertEqual(bytematch.us_view("Obj_ScenData_00BD8", 1584, ["overlay_data"]), "native_data")
        self.assertIsNone(bytematch.us_view("LevelScript_TRAIN", 0, ["level_scripts"]))

    def test_views_preserve_the_full_retail_partition_and_expose_regressions(self):
        config = json.loads(bytematch.CONFIG_PATH.read_bytes())
        path = ROOT / config["report_directory"] / config["version"] / "report.json"
        report = json.loads(path.read_bytes())
        units = report["units"]
        names = {u["name"] for u in units if u["metadata"].get("complete")}
        before = dict(report["measures"])
        report["categories"] = [c for c in report["categories"] if c["id"] not in bytematch.US_VIEWS]
        for unit in units:
            tags = unit["metadata"]["progress_categories"]
            tags[:] = [tag for tag in tags if tag not in bytematch.US_VIEWS]
        bytematch.add_us_views(report)
        self.assertEqual(report["measures"], before)
        views = {c["id"]: c["measures"] for c in report["categories"]}
        self.assertEqual(views["us_code_nonlegacy"]["total_code"], "1119220")
        self.assertEqual(views["legacy_scenery"]["total_code"], "3000")
        self.assertEqual(views["legacy_scenery"]["total_functions"], 4)
        self.assertEqual(views["native_data"]["total_data"], "128795")
        self.assertEqual(views["level_scripts"]["total_data"], "97332")
        self.assertEqual(before["total_code"], "1122220")
        self.assertEqual(before["total_data"], "226127")
        completion.apply(report, names)
        self.assertEqual(report, json.loads(path.read_bytes()))
        self.assertEqual(views["legacy_scenery"]["complete_code"], "0")
        self.assertIn("OBJ_SCEN_05A0", names)
        completion.apply(report, names - {"OBJ_SCEN_05A0"})
        self.assertEqual(views["us_code_nonlegacy"]["total_code"], "1119220")
        self.assertEqual(int(views["us_code_nonlegacy"]["complete_code"]),
                         int(before["complete_code"]) - 32)
        self.assertEqual(views["legacy_scenery"]["total_code"], "3000")


if __name__ == "__main__":
    unittest.main()
