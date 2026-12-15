"""US source organization and per-function module builds."""

from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from check_us_module import select_modules
from match_shared import source_body


class SourceModules(unittest.TestCase):
    def test_main_and_overlay_with_same_filename_are_separate(self):
        main = "src/main/gameobj.c"
        init = "src/overlays/init/gameobj.c"
        groups = select_modules([main, init])
        rows = [row for group in groups.values() for row in group["functions"]]
        self.assertEqual({r["source_path"] for r in rows}, {main, init})
        for row in rows:
            if row["source_path"] == main:
                self.assertNotIn("target_file", row)
            else:
                self.assertEqual(row["target_file"], "BIN/INIT.OVL")

    def test_frame_link_checks_both_recorded_placements(self):
        owners = select_modules(["src/overlays/init/engine.c"])
        copies = [row for group in owners.values() for row in group["functions"]
                  if row["name"] == "EGSFrameLinkParent"]
        self.assertEqual(len(copies), 2)
        self.assertEqual(len({int(row["address"], 16) for row in copies}), 2)
        self.assertEqual(len({int(row["target_file_offset"], 16) for row in copies}), 1)

    def test_mistyped_path_does_not_produce_a_partial_check(self):
        with self.assertRaisesRegex(ValueError, "missing.c"):
            select_modules(["src/main/game.c", "src/main/missing.c"])

    def test_each_module_maps_to_one_retail_file(self):
        sources = []
        for directory in ("main", "overlays", "missions", "bnr"):
            for path in (ROOT / "src" / directory).rglob("*.c"):
                if path.parent.name != "data" and path.name != "legacy.c":
                    sources.append(path.relative_to(ROOT))
        modules = select_modules(sources)
        locations = {}
        owners = {}
        for manifest in modules.values():
            for row in manifest["functions"]:
                source, name = row["source_path"], row["name"]
                target = row.get("target_file", "MAIN")
                self.assertEqual(locations.setdefault(source, target), target, source)
                self.assertEqual(owners.setdefault(name, source), source, name)
                if target.startswith("BNR/"):
                    self.assertEqual(Path(source).stem, Path(target).stem[4:].lower())
                if target.startswith("MISSION/"):
                    self.assertEqual(Path(source).stem, Path(target).stem.lower())
                self.assertTrue(source_body(ROOT / source, name))
