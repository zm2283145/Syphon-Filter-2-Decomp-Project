"""US MOVIE ownership and linker checks that do not require SDK or disc files."""

from copy import deepcopy
from pathlib import Path
import struct
import sys
from types import SimpleNamespace
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import movie_sdk as sdk
from overlay_progress import expected_overlay_units, category_membership


class MovieSDKTests(unittest.TestCase):
    def setUp(self):
        self.manifest = sdk.load(sdk.MANIFEST)
        self.overlay, = (r for r in sdk.load("config/overlay_code_scope.json")["overlays"]
                         if r["file"] == sdk.FILE)

    def test_complete_mapped_objects(self):
        rows = sdk.validate(self.manifest, self.overlay)
        self.assertEqual(len(rows), 46)
        self.assertEqual(sum(r["size"] for r in rows), 7032)
        units = [u for u in expected_overlay_units() if u["file"] == sdk.FILE and u["kind"] == "code"]
        cursor = int(self.overlay["code_start"], 16)
        for unit in units:
            self.assertEqual(unit["file_offset"], cursor)
            self.assertEqual("movie_sdk" in category_membership(unit), cursor >= 0x13F0)
            if unit["recovered"] and cursor >= 0x13F0:
                self.assertEqual(unit["source_path"], sdk.MANIFEST)
                self.assertTrue(unit["sdk"])
            cursor += unit["size"]
        self.assertEqual(cursor, int(self.overlay["code_end"], 16))
        self.assertEqual(sum(u["size"] for u in units if u.get("sdk")), 7032)

    def test_deletions_and_invented_symbols_fail(self):
        for change in ({"offset": "0x13EC"}, {"size": 48}, {"symbol": "DecDCTGetEnv"},
                       {"target_sha256": "invalid"}):
            altered = deepcopy(self.manifest)
            altered["functions"][0].update(change)
            with self.assertRaises(ValueError):
                sdk.validate(altered, self.overlay)
        for rows in (self.manifest["functions"][:-1], self.manifest["functions"] * 2):
            with self.assertRaises(ValueError):
                sdk.validate(dict(self.manifest, functions=rows), self.overlay)
        with self.assertRaises(ValueError):
            sdk.validate(dict(self.manifest, file_sha256="0" * 64), self.overlay)
        with self.assertRaises(ValueError):
            sdk.rebuild(b"not a retail file")

    def test_stripped_exports_and_removed_alignment(self):
        self.assertEqual(sdk.text_address("LIBPRESS", 0x29C), sdk.BASE + 0x14CC)
        self.assertEqual(sdk.text_address("LIBMCRD", 0x118), sdk.BASE + 0x1A08)
        for module, offset in (("LIBPRESS", 0x34), ("BIOS", 0xA0), ("LIBMCRD", 0x1B98)):
            with self.assertRaises(ValueError):
                sdk.text_address(module, offset)

    def test_remap_cross_segment_calls(self):
        section = SimpleNamespace(id=2, name=".text", data=struct.pack("<I", 0x0C000000),
                                  patches=[(0, 0x4A, (("op", 44), ("const", 0x2C0), ("secbase", 2)))])
        obj = SimpleNamespace(sections={2: section}, xrefs={}, xdefs={})
        word, = struct.unpack("<I", sdk.link_range(obj, "LIBPRESS", 0, 4, {}))
        self.assertEqual((word & 0x3FFFFFF) * 4 + 0x80000000, sdk.BASE + 0x14F0)
        section.patches[0] = (0, 0x4A, (("op", 44), ("const", 0x100), ("secbase", 2)))
        with self.assertRaises(ValueError):
            sdk.link_range(obj, "LIBPRESS", 0, 4, {})
