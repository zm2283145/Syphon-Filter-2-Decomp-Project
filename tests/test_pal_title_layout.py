"""ROM-free checks for localized PAL TITLE allocations and interface layouts."""

import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "regional"), str(ROOT / "tools")]
import regional
import title_variants as title
import verify


class TitleLayoutTests(unittest.TestCase):
    def setUp(self):
        self.build = regional.build_entry("pal-e-1.0")
        self.manifest = json.loads(regional.manifest_path(self.build).read_text())
        self.rows = {r["name"]: r for r in self.manifest["functions"] if r["name"] in title.SPANS}

    def test_owners_and_cache_identity(self):
        keys = set()
        for build in regional.registry()["builds"]:
            manifest = json.loads(regional.manifest_path(build).read_text())
            title.validate_manifest(manifest)
            owners = {r["name"]: r for r in manifest["functions"] if r["name"] in title.SPANS}
            self.assertEqual(owners.keys(), title.SPANS.keys())
            keys.add(verify.object_key(owners["AnimateTwoPlayerScreen"]))
            self.assertEqual(owners["iSetupMpPlayer"]["size"], 72)
            self.assertEqual(owners["iInitializeMpPlayer"]["size"], 288)
        self.assertEqual(len(keys), 5)

    def test_reject_incorrect_owner_layout_or_symbol(self):
        row = self.rows["AnimateTallyScreen"]
        for changes in ({"source_path": "other.c"}, {"title_line_offset": 0xE08},
                        {"size": 944}, {"target_file_offset": "0xD70"}, {"regional_variant": False},
                        {"target_file_sha256": "0" * 64}, {"linker_symbols": {}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                title.validate_manifest(dict(self.manifest, functions=[dict(row, **changes)]))
        self.rows["iSetupMpPlayer"]["linker_symbols"]["titleMpPlayerEntries"] = "0x80150000"
        with self.assertRaisesRegex(ValueError, "inconsistent TITLE symbol"):
            title.validate_manifest(self.manifest)

    def test_require_both_shifts_and_return_boundaries(self):
        name = "iSetupMpPlayer"
        offset, base = 0x9FD4, 0x8014BB80
        start, end = title.SPANS[name]
        anchors = [(0x8704, 0x68), (0x9DE4, 0x68)]
        data = bytearray(end)
        for pos in (start, end):
            data[pos - 8:pos - 4] = (0x03E00008).to_bytes(4, "little")
        self.assertEqual(title.locate(name, offset, anchors, data, base), start // 4)
        self.assertIsNone(title.locate(name, offset, anchors[:1], data, base))
        self.assertIsNone(title.locate(name, offset + 4, anchors, data, base))
        for pos in (start, end):
            bad = data.copy()
            bad[pos - 8] ^= 1
            self.assertIsNone(title.locate(name, offset, anchors, bad, base))
