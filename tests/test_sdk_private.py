"""Disc-free checks for the anonymous callback module and PsyQ expressions."""

from pathlib import Path
import sys
from types import SimpleNamespace
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match_sdk
import sdk_private


class PadifTests(unittest.TestCase):
    def test_whole_placement_and_waitrc2(self):
        rows = match_sdk.load_manifest()["functions"]
        row, = [r for r in rows if r["module"] == "PADIF"]
        self.assertEqual(row["size"], 1584)
        with self.assertRaises(ValueError):
            sdk_private.validate_padif(dict(row, size=1580), rows)
        with self.assertRaises(ValueError):
            sdk_private.validate_padif(row, [r for r in rows if r["symbol"] != "setRC2wait"])

    def test_cdread_prefix(self):
        rows = match_sdk.load_manifest()["functions"]
        row, = [r for r in rows if r["symbol"] == ".text.prefix"]
        self.assertEqual(row["size"], 1376)
        with self.assertRaises(ValueError):
            sdk_private.validate_cdread(dict(row, size=1792), rows)
        with self.assertRaises(ValueError):
            sdk_private.validate_cdread(row, [r for r in rows if r["symbol"] != "CdRead"])

    def test_relocation_fields(self):
        sym = ("sym", 3)
        target = (("op", 44), ("const", 0x10), ("secbase", 1))
        section = SimpleNamespace(
            data=bytes.fromhex("0000023c 00004224 0000000c 00000000"),
            patches=[(0, 0x52, sym), (4, 0x54, sym), (8, 0x4A, target), (12, 0x10, target)])
        self.assertEqual(sdk_private.relocate(section.data, section.patches, {1: 0x80000100}, {3: 0x80018000}),
                         bytes.fromhex("0280023c 00804224 4400000c 10010080"))

    def test_invalid_relocations(self):
        patch = (0, 0x10, ("const", 0))
        for patches in ([patch, patch], [(1, 0x10, ("const", 0))], [(0, 0x4A, ("const", 1))],
                        [(0, 0x10, ("unknown", 2))], [(0, 0x55, ("const", 1))]):
            with self.subTest(patches=patches), self.assertRaises(ValueError):
                sdk_private.relocate(bytes(4), patches, {}, {})
