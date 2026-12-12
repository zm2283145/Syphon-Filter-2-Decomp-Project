import sys
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import audit_library as A


class LibraryAuditTests(unittest.TestCase):
    def test_no_credited_row_is_recorded_library_code(self):
        errors, checked = A.ci_errors()
        self.assertEqual(errors, [])
        self.assertGreater(checked, 2000)

    def test_movie_private_helpers_are_covered_by_libpress(self):
        rows = A.load("library_placements.json")["targets"]["BIN/MOVIE.OVL"]
        placed = [(int(p["start"], 16), int(p["end"], 16), p["module"])
                  for p in rows if p["module"] == "LIBPRESS.LIB:LIBPRESS/DecDCToutCallback"]
        self.assertEqual([(s, e) for s, e, _ in placed], [(0x14CC, 0x18C0)])
        helpers = [("a", 0x15E0, 144), ("b", 0x1670, 140), ("c", 0x183C, 124)]
        self.assertEqual(len(A.overlaps(helpers, placed)), 3)

    def test_movie_memory_card_helpers_are_covered_by_libmcrd(self):
        rows = A.load("library_placements.json")["targets"]["BIN/MOVIE.OVL"]
        placed = [(int(p["start"], 16), int(p["end"], 16), p["module"])
                  for p in rows if p["module"] == "LIBMCRD.LIB:LIBMCRD/MemCardUnformat"]
        self.assertEqual([(s, e) for s, e, _ in placed], [(0x2DC8, 0x2FD8)])
        helpers = [("movieCardResultCode", 0x2E7C, 84), ("movieCardMakeDeviceName", 0x2F7C, 92)]
        self.assertEqual(len(A.overlaps(helpers, placed)), 2)
        self.assertEqual(A.overlaps([("InitCARD", 0x2FD8, 144)], placed), [])

    def test_placement_is_relocation_aware(self):
        module = [0x27BDFFE8, 0xAFBF0010, 0x0C000000, 0x00000000, 0x8FBF0010, 0x27BD0018,
                  0x03E00008, 0x00000000] * 2
        mask = [0xFFFFFFFF] * len(module)
        mask[2] = A.KEEP[0x4A]
        raw = [0x11111111] * 4 + module[:2] + [0x0C012345] + module[3:] + [0x22222222]
        self.assertEqual(A.placements(raw, [("LIBX.LIB:M", module, mask)]), [(16, 16 + 4 * len(module), "LIBX.LIB:M")])
        raw[5] = 0xAFBF0014
        self.assertEqual(A.placements(raw, [("LIBX.LIB:M", module, mask)]), [])

    def test_rows_overlapping_a_placement_fail(self):
        placed = [(0x100, 0x180, "LIBX.LIB:M")]
        self.assertEqual(len(A.overlaps([("a", 0x17C, 8)], placed)), 1)
        self.assertEqual(A.overlaps([("b", 0x180, 8), ("c", 0xF8, 8)], placed), [])

    def test_main_rows_in_psyq_ranges_are_sdk_view_not_game_code(self):
        ranges = [(0x800EFC6C, 0x800F86B0)]
        self.assertTrue(A.exempt("MAIN", "rsin", 0x800F6574, 60, ranges))
        self.assertFalse(A.exempt("MAIN", "GetSp", 0x800F9264, 16, ranges))
        self.assertFalse(A.exempt("BIN/MOVIE.OVL", "MemCardStop", 0x800F6574, 64, ranges))
        self.assertTrue(A.exempt("MAIN", "snd_CDPosToLong", 0x800F9A94, 128, ranges))

    def test_other_name_matches_need_verified_calls(self):
        jal = 0x0C000000 | ((0x800F1384 & 0x0FFFFFFF) >> 2)
        self.assertTrue(A.calls_verified([0, jal], {1: "DrawSync"}, {"DrawSync": 0x800F1384}))
        self.assertFalse(A.calls_verified([0, jal], {1: "DrawSync"}, {"DrawSync": 0x800F1388}))
        self.assertFalse(A.calls_verified([0, jal], {1: "Unlisted"}, {}))
        self.assertTrue(A.calls_verified([0, 0], {}, {}))


if __name__ == "__main__":
    unittest.main()
