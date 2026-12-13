"""The PAL standalone verifier checks the complete linked text section."""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional"))
from verify import overlay_extent_matches


class RegionalExtentTests(unittest.TestCase):
    def test_only_alignment_can_follow_the_symbol(self):
        for size in (4, 8, 12, 16):
            code = b"x" * size
            text = code + bytes(-size % 16)
            row = {"size": size}
            symbol = {"size": size}
            self.assertTrue(overlay_extent_matches(row, symbol, text, code))
            self.assertFalse(overlay_extent_matches(row, {"size": size + 4}, text, code))
            for bad in (text[:-1], text + bytes(16), text[:-1] + b"y"):
                self.assertFalse(overlay_extent_matches(row, symbol, bad, code))

    def test_declared_fill_must_agree(self):
        row = {"size": 12, "unowned_alignment_pad": {"bytes": 4, "reason": "GNU as alignment"}}
        self.assertTrue(overlay_extent_matches(row, {"size": 12}, bytes(16), bytes(12)))
        row["unowned_alignment_pad"]["bytes"] = 8
        self.assertFalse(overlay_extent_matches(row, {"size": 12}, bytes(16), bytes(12)))
