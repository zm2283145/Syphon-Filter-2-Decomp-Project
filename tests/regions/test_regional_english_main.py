"""Disc-free checks for MAIN and script credit in the English PAL reports."""

from pathlib import Path
import struct
import sys
import unittest

HERE = Path(__file__).resolve().parents[2] / "regional"
sys.path.insert(0, str(HERE))
import regional
import english_main as main
from data_carryover import sha256


class EnglishMainTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.builds = [regional.build_entry(name) for name in ("pal-e-1.0", "pal-e-1.1")]
        cls.plans = [main.layout(build) for build in cls.builds]

    def test_layout_changes_occurring_inside_objects(self):
        # Counter registers move before the video-mode word. The GP deltas
        # change on either side of the matrix pointer and the default name.
        for old, new in ((0x8011E01C, 0x8011CFFC), (0x8011CF38, 0x8011D01C),
                         (0x8011E03C, 0x8011E100), (0x8011EE17, 0x8011EEDB),
                         (0x8011EE1C, 0x8011EEE4), (0x8011EE70, 0x8011EF38),
                         (0x8011EE74, 0x8011EF40)):
            self.assertEqual(main.placement(old), new)
        with self.assertRaises(ValueError):
            main.placement(0x8011F48C)

    def test_scope_rejects_overlap_and_code_as_data(self):
        scope = self.builds[0]["scope"]["main"]
        rows = [r for r in self.plans[0][2] if r["section"] != "script"]
        for address in (0x80010000, 0x801088A0):
            changed = list(rows)
            index = next(i for i, r in enumerate(rows) if r["name"] == "MainDataHmdLighting")
            changed[index] = dict(rows[index], address=address)
            with self.assertRaises(ValueError):
                main.check_scope(changed, scope)

    def test_all_script_sources_assemble_for_the_correct_revision(self):
        for build, (_, _, rows) in zip(self.builds, self.plans):
            scripts = [r for r in rows if r["section"] == "script"]
            self.assertEqual(len(scripts), 26)
            self.assertEqual(sum(r["size"] for r in scripts), 97364)
            main.check_placements(rows, None)
            variants = {"AIRBASEX", "CHINBOSS"}
            if build["id"] == "pal-e-1.1":
                variants.update(("TRAIN", "TRAIN2"))
            for row in scripts:
                with self.subTest(build=build["id"], name=row["name"]):
                    path = Path(row["source_path"])
                    self.assertEqual(path.parts[0] == "regional", path.stem in variants)
                    data = main.verify_script(row, None)
                    self.assertEqual((len(data), sha256(data)), (row["size"], row["target_sha256"]))

    def test_duplicate_or_changed_script_copy_is_rejected(self):
        rows = self.plans[0][2]
        row = next(r for r in rows if len(r.get("keys", [])) > 1)
        with self.assertRaises(ValueError):
            main.check_placements(rows + [row], None)
        data = main.verify_script(row, None)
        files = {key: data + bytes(8) for key in row["keys"]}
        self.assertEqual(main.verify_script(row, files), data)
        files[row["keys"][-1]] = data[:-1] + bytes([data[-1] ^ 1])
        with self.assertRaises(ValueError):
            main.verify_script(row, files)

    def test_tables_checked_against_independent_compiler_output(self):
        rows = [dict(name="table", section="rdata", address=0x801088A0, size=4)]
        blocks = {"table": struct.pack("<I", 0x80010000)}
        main.check_tables({"func": (0x801088A0, blocks["table"])}, rows, blocks)
        with self.assertRaises(ValueError):
            main.check_tables({"func": (0x801088A0, bytes(4))}, rows, blocks)

    def test_reports_keep_main_overlay_and_script_totals_separate(self):
        for build, plan in zip(self.builds, self.plans):
            folder = HERE / "progress" / build["version"]
            report = regional.load_json(folder / "report.json")
            provenance = regional.load_json(folder / "provenance.json")
            self.assertEqual(provenance["english_main"], main.binding(build, *plan))
            units = [u for u in report["units"] if u["name"].startswith(main.PREFIX)]
            self.assertEqual(units, main.expected(plan[2]))
            self.assertEqual(len(units), 212)
            views = {v["id"]: v["measures"] for v in report["categories"]}
            for key, size in (("main_data", 106606), ("main_data_rdata", 15237),
                              ("main_data_data", 89252), ("main_data_sdata", 2093),
                              ("main_data_sdk", 24), ("level_scripts", 97364),
                              ("overlay_data", 22244)):
                self.assertEqual(int(views[key]["matched_data"]), size)
                self.assertEqual(int(views[key]["total_data"]), size)
            self.assertEqual(int(report["measures"]["matched_data"]), 226214)
