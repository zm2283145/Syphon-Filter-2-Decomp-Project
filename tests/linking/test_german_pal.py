import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import english_pal as pal
import german_pal


class GermanPalLinkTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = pal.regional.build_entry("pal-g")
        inventory = pal.regional.overlay_inventory(cls.build)
        code, _, _, tracked = pal.layout(cls.build, inventory)
        cls.bases = pal.origins(code)
        cls.gp = int(cls.build["startup_gp"], 16)
        cls.bss = max(r["address"] + r["size"] for r in tracked if pal.bank(r) == pal.MAIN)

    def test_german_banks_do_not_use_the_english_cache_gap(self):
        german_pal.validate(self.build, self.bases, self.gp, self.bss)
        for file in ("BIN/MOVIE.OVL", "BIN/MENU.OVL", pal.TITLE, "MISSION/TRAIN.OVL"):
            with self.subTest(file=file), self.assertRaisesRegex(ValueError, file):
                german_pal.validate(self.build, self.bases | {file: self.bases[file] - 4},
                                    self.gp, self.bss)

    def test_german_sdata_is_not_shifted_as_one_block(self):
        for gp, bss in ((self.gp, self.bss + 28), (self.gp - 28, self.bss)):
            with self.assertRaisesRegex(ValueError, "MAIN layout"):
                german_pal.validate(self.build, self.bases, gp, bss)
