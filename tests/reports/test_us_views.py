import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / d) for d in ("tools", "link")]
import bytematch
import completion
import publish_report


class USViewTests(unittest.TestCase):
    def test_eligible_view_keeps_new_link_failures_in_the_denominator(self):
        report = json.loads((ROOT / "config/progress/SCUS_944.51_MAIN/report.json").read_bytes())
        names = {u["name"] for u in report["units"] if u["metadata"].get("complete")}
        completion.apply(report, names - {"OBJ_SCEN_05A0"})
        eligible = publish_report.add_views(report)
        view = publish_report.main_report(report, eligible)
        self.assertLess(view["measures"]["complete_code_percent"], 100)
        self.assertEqual(view["measures"]["total_code"], "1119220")
        self.assertEqual(view["measures"]["complete_code"], "1119188")
        self.assertEqual(view["measures"]["total_data"], "128795")
        categories = {c["id"]: c["measures"] for c in view["categories"]}
        self.assertNotIn("legacy_scenery", categories)
        self.assertNotIn("level_scripts", categories)
        self.assertEqual(categories["overlay_obj_scen"]["total_code"], "32")
        self.assertEqual(categories["overlay_obj_scen"]["complete_code"], "0")

    def test_pal_main_preserves_unlinked_data_but_retail_keeps_the_full_partition(self):
        version = "SCES_022.87_MAIN"
        report = json.loads((ROOT / "regional/progress" / version / "report.json").read_bytes())
        proof = json.loads(publish_report.RECEIPTS.read_bytes())["versions"][version]
        publish_report.apply_receipt(report, proof)
        names = {u["name"] for u in report["units"] if u["metadata"].get("complete")}
        missing = next(u for u in report["units"] if u["name"] in names and "total_data" in u["measures"])
        completion.apply(report, names - {missing["name"]})
        full = dict(report["measures"])
        main = publish_report.main_report(report, publish_report.add_views(report))
        self.assertEqual(report["measures"], full)
        self.assertLess(main["measures"]["complete_data_percent"], 100)
        self.assertIn(missing, main["units"])
        removed = [u for u in report["units"] if "native_nonlegacy" not in u["metadata"]["progress_categories"]]
        self.assertEqual(len(removed), 30)
        self.assertTrue(all({"legacy_scenery", "level_scripts"}.intersection(u["metadata"]["progress_categories"])
                            for u in removed))

    def test_pal_receipt_cannot_swap_equal_size_providers(self):
        units = [dict(name=n, metadata=dict(progress_categories=["main_code"]),
                      measures=dict(total_code="4", total_functions=1, matched_code="4"))
                 for n in ("first", "second")]
        proof = dict(linked_runs=[[1, 2]], **publish_report.summary(units[:1]))
        with self.assertRaisesRegex(ValueError, "inventory"):
            publish_report.apply_receipt(dict(units=units), proof)

    def test_movie_callback_is_not_credited_from_main_or_partial_data(self):
        units = [dict(name="MovieSDK_MemCardCallback", metadata=dict(progress_categories=["movie_sdk"]),
                      measures=dict(total_code="16")),
                 dict(name="RegionalOverlayScope_table", metadata=dict(progress_categories=["overlay_data"]),
                      measures=dict(total_data="12"))]
        audit = dict(groups={"SHARED": dict(linked=["MemCardCallback"], rejected=[])}, linked_data={"table": 12})
        self.assertEqual(publish_report.audited_indices(units, audit), [1])
        audit["linked_data"]["table"] = 8
        with self.assertRaisesRegex(ValueError, "Partial"):
            publish_report.audited_indices(units, audit)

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
