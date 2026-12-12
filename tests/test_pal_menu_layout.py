"""ROM-free checks for localized PAL MENU allocation and layout evidence."""

import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "regional"), str(ROOT / "tools")]
import menu_variants as menu
import overlay_rdata
import regional
import verify


class MenuLayoutTests(unittest.TestCase):
    def setUp(self):
        self.build = regional.build_entry("pal-e-1.0")
        self.manifest = json.loads(regional.manifest_path(self.build).read_text())
        self.rows = {r["name"]: r for r in self.manifest["functions"] if r["name"] in menu.OWNERS}

    def test_languages_and_cache_identity(self):
        keys, prefixes = set(), set()
        for build in regional.registry()["builds"]:
            manifest = json.loads(regional.manifest_path(build).read_text())
            self.assertTrue(menu.validate_manifest(manifest))
            owners = {r["name"]: r for r in manifest["functions"] if r["name"] in menu.OWNERS}
            self.assertEqual(set(owners), menu.OWNERS)
            row = owners["iMenuSetMenu"]
            keys.add(verify.object_key(row))
            prefixes.add(menu.layout_prefix(row))
        self.assertEqual((len(keys), len(prefixes)), (5, 5))

    def test_reject_wrong_owner_layout_or_input(self):
        row = self.rows["iMenuSetMenu"]
        for attrs in ({"source_path": "other.c"}, {"menu_language": "de"},
                      {"regional_variant": False}, {"compiler": "gcc-2.7.2-cdk"},
                      {"assembler_flags": ["-O0"]}, {"size": row["size"] - 4},
                      {"scope": "title_overlay"}, {"target_file_offset": "0x0"},
                      {"target_file_sha256": "0" * 64}, {"linker_symbols": {}}):
            with self.subTest(attrs=attrs), self.assertRaises(ValueError):
                menu.validate_manifest(dict(self.manifest, functions=[dict(row, **attrs)]))
        with self.assertRaises(ValueError):
            menu.validate_manifest(dict(self.manifest, target_executable_sha256="0" * 64))
        with self.assertRaises(ValueError):
            menu.validate_manifest(dict(self.manifest, functions=[dict(self.rows[menu.STUB], menu_language="en")]))
        row["linker_symbols"]["gSystemTick"] = "0x80123456"
        with self.assertRaisesRegex(ValueError, "inconsistent MENU symbol"):
            menu.validate_manifest(self.manifest)

    def test_two_anchors_and_unique_callback(self):
        anchors = [(0xF2C, 0x4C), (0x28A8, 0x4C)]
        base = 0x80142384
        offset = 0x2410
        pointer = (base + offset + 0x4C).to_bytes(4, "little")
        self.assertEqual(menu.locate(menu.STUB, offset, anchors, pointer, base), (offset + 0x4C) // 4)
        for data in (b"", pointer * 2, b"x" + pointer):
            self.assertIsNone(menu.locate(menu.STUB, offset, anchors, data, base))
        for bad in (anchors[:1], [(0xF2C, 0x4C), (0x28A8, 0x98)]):
            self.assertIsNone(menu.locate(menu.STUB, offset, bad, pointer, base))

    def test_header_is_bound_and_table_must_end_at_code(self):
        manifest = dict(self.manifest, functions=list(self.rows.values()))

        def digest():
            return regional.provenance(self.build, b"", b"", manifest, include_overlay=False)["menu_layout_sha256"]

        original = digest()
        with patch.object(menu, "HEADER", Path(__file__)):
            self.assertNotEqual(digest(), original)
        table = self.rows["menu_0852C"]
        for key in ("rdata_address", "rdata_file_offset"):
            table[key] = hex(int(table[key], 16) - 4)
        with self.assertRaisesRegex(ValueError, "MENU switch table boundary"):
            overlay_rdata.validate_layout({"functions": [table]}, self.build["scope"])
