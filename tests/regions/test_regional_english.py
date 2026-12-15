"""Disc-free checks for English PAL matching."""
import json
import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parents[2] / "regional"
sys.path.insert(0, str(HERE))
import english
import mips_align
import verify


class EnglishTests(unittest.TestCase):
    def test_relocations_keep_the_same_assembly_at_us_addresses(self):
        src = ("jal 0x8001BDEC\nlui $at, 0x8012\n"
               "addu $at, $at, $t4\nlb $v0, -4585($at)\n")
        text, pal = english.symbolic_assembly(src)
        us_text, us = english.symbolic_assembly(src, us=True)
        self.assertEqual(text, us_text)
        self.assertIn("jal ref_8001BDEC", text)
        self.assertIn("%hi(ref_8011EE14+3)", text)
        self.assertIn("%lo(ref_8011EE14+3)", text)
        self.assertEqual(us["ref_8011EE14"], "0x8011EE14")
        self.assertEqual(pal["ref_8011EE14"], "0x8011EED8")
        self.assertEqual(pal["ref_8001BDEC"], "0x8001BE24")

    def test_unrelated_literals_are_untouched(self):
        for src in ("lui $at, 0x8013\nlb $v0, -4585($at)\n",
                    "lui $at, 0x8012\nlb $v0, -4585($a0)\n",
                    "lui $at, 0x8012\naddu $at, $at, $t4\n",
                    "jal 0x8001BDF0\n"):
            self.assertEqual(english.symbolic_assembly(src), (src, {}))

    def test_index_matches_exhaustive_search(self):
        words = [0, 0x0C000010, 0x3C028012, 0x24420010, 0x03E00008, 0,
                 0x0C000020, 0x3C028014, 0x24420018, 0x03E00008, 0]
        index = mips_align.Index(words)
        for start in range(len(words)):
            for end in range(start + 1, len(words) + 1):
                pattern = words[start:end]
                wanted = mips_align.masked(pattern)
                hits = [i for i in range(len(words) - len(pattern) + 1)
                        if mips_align.masked(words[i:i + len(pattern)]) == wanted]
                self.assertEqual(index.find(pattern), hits)
        self.assertEqual(index.find([0, 1, 0]), [])

    def test_object_cache_separates_flags_and_assembly_bindings(self):
        row = dict(name="test", source_path="test.c")
        for changed in (dict(english_asm=True), dict(compiler_extra_flags=["-O1"])):
            self.assertNotEqual(verify.object_key(row), verify.object_key(dict(row, **changed)))

    def test_revision_specific_scope_and_menu(self):
        for revision in ("", "_REV1"):
            path = HERE / f"SCES_022.85{revision}_MAIN.json"
            manifest = json.loads(path.read_text(encoding="utf-8"))
            rows = {row["name"]: row for row in manifest["functions"]}
            self.assertEqual(len(rows), len(manifest["functions"]))
            self.assertFalse(set(rows).intersection(r["name"] for r in manifest["not_verified"]))
            self.assertEqual(rows["iInterfaceDoScope"]["source_path"] == english.SOURCE,
                             bool(revision))
            for name in english.MENU:
                self.assertEqual(rows[name]["source_path"], english.SOURCE)
                self.assertEqual(rows[name]["scope"], "menu_overlay")
            for row in rows.values():
                if row.get("english_asm"):
                    source = (HERE.parent / row["source_path"]).read_text(encoding="utf-8")
                    _, symbols = english.symbolic_assembly(source)
                    self.assertTrue(symbols)
                    self.assertLessEqual(symbols.items(), row["linker_symbols"].items())

    def test_complete_english_scope_and_storage(self):
        import regional as r
        from copy import deepcopy
        for build_id in sorted(english.BUILDS):
            build = r.build_entry(build_id)
            manifest = r.load_json(r.manifest_path(build))
            self.assertFalse(manifest["not_verified"])
            rows = {x["name"]: x for x in manifest["functions"]}
            self.assertEqual("palSelectDisc" in rows, build_id == "pal-e-1.1")
            self.assertEqual(rows["palWaitCounter"]["address"],
                             rows["EGSDisplaySort"]["linker_symbols"]["palWaitCounter"])
            units = r.planned_units(build, manifest)
            self.assertTrue(all(u["recovered"] for u in units))
            particle, = (u for u in units if u["name"] == english.PARTICLE)
            self.assertEqual((particle["allocation_size"], particle["size"]), (192, 96))
            broken = deepcopy(build)
            exclusions = broken["scope"]["main"]["exclusions"]
            exclusions.remove(next(x for x in exclusions if int(x["start"], 16) == english.SLOT[0]))
            with self.assertRaises(ValueError):
                r.planned_units(broken, manifest)

    def test_movie_tail_follows_frame_limits_exactly_once(self):
        import regional as r
        import english_data
        import mission_matches
        import overlay_report
        build = r.build_entry("pal-e-1.0")
        inventory = r.overlay_inventory(build)
        owner, frames, row = english_data.layout(build, inventory)
        self.assertEqual(owner["size"], frames["size"] + row["size"])
        self.assertEqual(frames["start"] + frames["size"], int(row["target_file_offset"], 16))
        matched = mission_matches.expected(mission_matches.full_rows(build, inventory))
        tail, = mission_matches.expected([row])
        report = {"units": [], "categories": []}
        result = overlay_report.project(report, inventory, build["version"], matched, movie_tail=tail)
        self.assertEqual(result["measures"]["matched_data"], "11852")
        with self.assertRaises(ValueError):
            overlay_report.project(report, inventory, build["version"], matched + [tail], movie_tail=tail)

    def test_particle_binding_requires_all_four_references(self):
        source = (HERE.parent / "src/asm/particle_update_glass.s").read_text(encoding="utf-8")
        relocated = english.particle_source(source)
        self.assertEqual(relocated.count("1288($gp)"), 2)
        self.assertEqual(relocated.count("1292($gp)"), 2)
        with self.assertRaises(ValueError):
            english.particle_source(relocated)
