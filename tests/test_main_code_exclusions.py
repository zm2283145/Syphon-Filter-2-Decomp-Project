import json
import sys
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from bytematch import expected_units, main_code_exclusions, main_code_total, scope


class MainCodeExclusionTests(unittest.TestCase):
    def setUp(self):
        self.config = json.loads((ROOT / "config/bytematch.json").read_text(encoding="utf-8"))

    def test_known_non_code_ranges_are_excluded(self):
        ranges = main_code_exclusions(self.config)
        self.assertEqual([(low, high) for low, high, _ in ranges], [
            (0x8001122C, 0x8001125C), (0x80076044, 0x800760A4), (0x800C33F0, 0x800EFC6C)])
        start, end, _ = scope(self.config)
        self.assertEqual(end - start, 1017820)
        self.assertEqual(main_code_total(self.config), 835280)

    def test_units_skip_excluded_ranges(self):
        units = expected_units(self.config)
        self.assertEqual(sum(unit["size"] for unit in units), main_code_total(self.config))
        for low, high, _ in main_code_exclusions(self.config):
            for unit in units:
                self.assertFalse(max(low, unit["address"]) < min(high, unit["address"] + unit["size"]),
                                 unit["name"])


if __name__ == "__main__":
    unittest.main()
