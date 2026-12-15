"""Disc-free regression checks for English PAL overlay reporting."""

import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parents[1] / "regional"
sys.path.insert(0, str(HERE))
import regional as r
import english_overlays as overlays


class EnglishOverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.builds = [r.build_entry(name) for name in ("pal-e-1.0", "pal-e-1.1")]
        cls.inventory = r.overlay_inventory(cls.builds[0])

    def test_menu_binding_tracks_the_selected_revision(self):
        for build in self.builds:
            with self.subTest(build=build["id"]):
                rows, _ = overlays.layout(build, self.inventory)
                self.assertEqual(len(rows), 14)
                self.assertEqual(sum(row["size"] for row in rows), 10392)
                menu, = [row for row in rows if row["name"] == "MenuData_08AE0"]
                functions = r.load_json(r.manifest_path(build))["functions"]
                symbols = {row["name"]: row["address"] for row in functions}
                self.assertEqual("palSelectDisc" in menu["external_symbols"], build["id"] == "pal-e-1.1")
                self.assertEqual(menu["external_symbols"].get("palSelectDisc"), symbols.get("palSelectDisc"))

    def test_reject_overlapping_data(self):
        build = self.builds[0]
        rows, _ = overlays.layout(build, self.inventory)
        with self.assertRaisesRegex(ValueError, "Overlapping"):
            overlays.zero_ranges(build["version"], self.inventory, rows + rows[:1])

    def test_reject_unverified_fill(self):
        gaps = {"sample": [[1, 3]]}
        overlays.check_zeros(gaps, {"sample": bytes([1, 0, 0, 1])})
        for files in ({}, {"sample": bytes(2)}, {"sample": bytes([1, 0, 1, 1])}):
            with self.assertRaises(ValueError):
                overlays.check_zeros(gaps, files)

    def test_each_revision_accounts_for_every_logical_overlay_byte_once(self):
        for build, alignment, expected_code in zip(self.builds, (32, 28), (287696, 287772)):
            version = build["version"]
            with self.subTest(version=version):
                report = r.load_json(HERE / "progress" / version / "report.json")
                categories = report["categories"]
                self.assertEqual(report, overlays.summarize(report, report["units"], categories))
                views = {cat["id"]: cat for cat in categories}
                self.assertEqual(len(views), len(categories))
                self.assertEqual(len(views), 80)
                for key in ("main_code", "overlays"):
                    self.assertIn("English PAL v" + build["id"].split("-")[-1], views[key]["name"])
                _, gaps = overlays.layout(build, self.inventory)
                files = {"overlay_" + Path(file).stem.lower() for file in gaps}
                self.assertEqual(len(files), 64)
                for kind, expected in (("code", expected_code), ("data", 22244)):
                    for measure in ("matched_" + kind, "total_" + kind):
                        total = sum(int(views[k]["measures"].get(measure, 0)) for k in files)
                        self.assertEqual(total, expected)
                        self.assertEqual(total, int(views["overlay_" + kind]["measures"][measure]))
                        self.assertEqual(total, int(views["overlays"]["measures"][measure]))
                self.assertEqual(int(report["measures"]["matched_data"]), 22244 + 106606 + 97364)
                fill = sum(end - start for spans in gaps.values() for start, end in spans)
                self.assertEqual(fill, 27044)
                sizes = overlays.extent_map(version, self.inventory)
                self.assertEqual(sum(n for _, n in sizes.values()), expected_code + 22244 + alignment + fill)
