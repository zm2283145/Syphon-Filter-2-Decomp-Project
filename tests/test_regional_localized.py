"""PAL reports must use the selected release's owners and reproduce their totals."""

from pathlib import Path
import sys
import unittest

HERE = Path(__file__).resolve().parents[1] / "regional"
sys.path.insert(0, str(HERE))
import regional as r
import english_main as main
import english_overlays as overlays
import localized
from level_script_asm import assemble
from match_shared import sha


class LocalizedRetailTests(unittest.TestCase):
    def test_regional_reports_and_scripts(self):
        languages = {"f": ("French", 97436), "g": ("German", 97584),
                     "i": ("Italian", 97576), "s": ("Spanish", 97164)}
        self.assertEqual(len(localized.BUILDS), 7)
        for release in sorted(localized.BUILDS):
            with self.subTest(release=release):
                build = r.build_entry(release)
                version = build["version"]
                folder = HERE / "progress" / version
                report = r.load_json(folder / "report.json")
                proof = r.load_json(folder / "provenance.json")
                language, script_size = languages[release[4]]
                main_size = 106494 if release == "pal-g" else 106498
                plan = main.layout(build)
                self.assertEqual(proof["localized_main"], main.binding(build, *plan))
                rows = plan[2]
                scripts = [row for row in rows if row["section"] == "script"]
                self.assertEqual(len(scripts), 26)
                self.assertEqual(sum(row["size"] for row in scripts), script_size)
                self.assertEqual(sum(row["size"] for row in rows), script_size + main_size)
                main.check_placements(rows, None)
                for row in scripts:
                    source = (HERE.parent / row["source_path"]).read_text(encoding="latin-1")
                    self.assertEqual(sha(assemble(source)), row["target_sha256"])
                self.assertEqual(report, overlays.summarize(report, report["units"], report["categories"]))
                views = {cat["id"]: cat for cat in report["categories"]}
                self.assertEqual(len(views), 80)
                for key in ("main_code", "overlays"):
                    self.assertIn(language + " PAL", views[key]["name"])
                self.assertEqual(int(views["level_scripts"]["measures"]["matched_data"]), script_size)
                self.assertEqual(int(views["overlays"]["measures"]["matched_data"]), 22244)
                totals = report["measures"]
                self.assertEqual(int(totals["matched_data"]), main_size + script_size + 22244)
                for kind in ("code", "data", "functions"):
                    self.assertEqual(totals["matched_" + kind], totals["total_" + kind])
                self.assertFalse(any(proof["overlay_scope"]["unclassified_bytes"].values()))

    def test_german_shadow_effect_has_no_code_slot(self):
        build = r.build_entry("pal-g")
        manifest = r.load_json(r.manifest_path(build))
        functions = {f["name"]: f for f in manifest["functions"]}
        before = functions["ShadowCalculateProjectionMatrixTranslation"]
        after = functions["ShadowRequestDraw"]
        self.assertEqual(int(before["address"], 16) + before["size"], int(after["address"], 16))
        self.assertNotIn("sf_shadow_set_color", functions)
        self.assertNotIn("sf_shadow_set_color", functions["NPCDoAction"]["linker_symbols"])
        self.assertEqual(functions["NPCDoAction"]["size"], 384)
        self.assertTrue(all(unit["recovered"] for unit in r.planned_units(build, manifest)))
