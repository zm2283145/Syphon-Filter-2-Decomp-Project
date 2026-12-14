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
            (0x8001122C, 0x8001125C), (0x8001D170, 0x8001D17C),
            (0x80076044, 0x800760A4), (0x80099780, 0x80099788),
            (0x800C33F0, 0x800EFC6C), (0x800F0D10, 0x800F0D1C),
            (0x800F41EC, 0x800F41F0), (0x800F489C, 0x800F48A0),
            (0x800F6210, 0x800F6214), (0x800F6238, 0x800F6244),
            (0x800F83EC, 0x800F83F8), (0x800FF0B0, 0x800FF0BC),
            (0x80100D94, 0x80100DA0), (0x801045D8, 0x801045E0),
            (0x80104E04, 0x80104E0C), (0x80105978, 0x8010597C),
            (0x80105A00, 0x80105A0C), (0x80105C80, 0x80105C8C),
            (0x80107C28, 0x80107C2C), (0x80107DB0, 0x80107DBC)])
        start, end, _ = scope(self.config)
        self.assertEqual(end - start, 1017820)
        self.assertEqual(main_code_total(self.config), 835128)

    def test_display_globals_have_one_data_owner(self):
        from main_data_progress import expected_main_data_units
        owners = [u for u in expected_main_data_units()
                  if u["address"] < 0x8001D17C and u["address"] + u["size"] > 0x8001D170]
        self.assertEqual([(u["name"], u["address"], u["size"]) for u in owners],
                         [("MainDisplayGlobals", 0x8001D170, 12)])

    def test_los_globals_have_one_data_owner(self):
        from main_data_progress import expected_main_data_units
        owners = [u for u in expected_main_data_units()
                  if u["address"] < 0x80099788 and u["address"] + u["size"] > 0x80099780]
        self.assertEqual([(u["name"], u["address"], u["size"]) for u in owners],
                         [("MainLOSGlobals", 0x80099780, 8)])

    def test_embedded_globals_require_exact_exclusion(self):
        from main_data_progress import embedded_sections, MAIN_DATA_SCOPE
        scope_data = json.loads(MAIN_DATA_SCOPE.read_text(encoding="utf-8"))
        exclusions = main_code_exclusions(self.config)
        with self.assertRaises(ValueError):
            embedded_sections(scope_data, [])
        for index, row in enumerate(scope_data["embedded_data"]):
            for key, value in (("start", hex(int(row["start"], 16) - 4)),
                               ("end", hex(int(row["end"], 16) + 4)),
                               ("name", "rdata"), ("sha256", "0" * 64)):
                rows = scope_data["embedded_data"].copy()
                rows[index] = {**row, key: value}
                with self.subTest(index=index, field=key), self.assertRaises(ValueError):
                    embedded_sections({"embedded_data": rows}, exclusions)

    def test_units_skip_excluded_ranges(self):
        units = expected_units(self.config)
        self.assertEqual(sum(unit["size"] for unit in units), main_code_total(self.config))
        for low, high, _ in main_code_exclusions(self.config):
            for unit in units:
                self.assertFalse(max(low, unit["address"]) < min(high, unit["address"] + unit["size"]),
                                 unit["name"])


if __name__ == "__main__":
    unittest.main()
