"""US MOVIE ownership and linker checks that do not require SDK or disc files."""

from copy import deepcopy
from pathlib import Path
import struct
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import movie_sdk as sdk
from overlay_code_scope import alignment_fill
from overlay_progress import expected_overlay_units, category_membership


class MovieSDKTests(unittest.TestCase):
    def setUp(self):
        self.manifest = sdk.load(sdk.MANIFEST)
        self.overlay, = (r for r in sdk.load("config/overlay_code_scope.json")["overlays"]
                         if r["file"] == sdk.FILE)

    def test_complete_mapped_objects(self):
        rows = sdk.validate(self.manifest, self.overlay)
        self.assertEqual(len(rows), 48)
        self.assertEqual(sum(r["size"] for r in rows), 7240)
        units = [u for u in expected_overlay_units() if u["file"] == sdk.FILE and u["kind"] == "code"]
        cursor = int(self.overlay["code_start"], 16)
        gaps = dict(alignment_fill(self.overlay))
        for unit in units:
            if cursor in gaps:
                cursor = gaps.pop(cursor)
            self.assertEqual(unit["file_offset"], cursor)
            self.assertEqual("movie_sdk" in category_membership(unit), cursor >= 0x13F0)
            if unit["recovered"] and cursor >= 0x13F0:
                if unit["manifest"] == "movie_sdk":
                    self.assertEqual(unit["source_path"], sdk.MANIFEST)
                elif unit["manifest"] == "movie_sdk_asm":
                    self.assertEqual(unit["source_path"], "src/asm/movie_patch_card_info.s")
                    self.assertIn("movie_sdk_asm", category_membership(unit))
                    self.assertNotIn("main_asm", category_membership(unit))
                else:
                    self.assertEqual(unit["manifest"], "movie_sdk_c")
                    self.assertTrue(unit["source_path"].startswith("src/sdk/"))
                self.assertTrue(unit["sdk"])
            cursor += unit["size"]
        self.assertEqual(cursor, int(self.overlay["code_end"], 16))
        self.assertFalse(gaps)
        self.assertEqual(sum(u["size"] for u in units if u.get("manifest") == "movie_sdk"), 7240)

        self.assertEqual(sum(u["size"] for u in units if u.get("manifest") == "movie_sdk_asm"), 68)

    def test_only_reviewed_fill_after_complete_returns_is_excluded(self):
        changed = deepcopy(self.overlay)
        changed["alignment_fill"][1][0] = "0x4300"
        with self.assertRaises(ValueError):
            alignment_fill(changed)
        raw = bytearray(0x4580)
        for start, delay in ((0x13EC, 0x27BD0018), (0x4304, 0x27BD0048), (0x4554, 0)):
            struct.pack_into("<II", raw, start - 8, 0x03E00008, delay)
        alignment_fill(self.overlay, raw)
        for pos in (0x13E4, 0x4300, 0x455C):
            altered = raw.copy()
            altered[pos] ^= 1
            with self.assertRaises(ValueError):
                alignment_fill(self.overlay, altered)

    def test_bios_assembly_is_a_separate_owner(self):
        import match_shared
        row, = sdk.load(sdk.ASM_MANIFEST)["functions"]
        match_shared.validate_asm_item(row, (ROOT / sdk.ASM_MANIFEST).resolve())
        with self.assertRaises(ValueError):
            match_shared.validate_asm_item(row, (ROOT / sdk.C_MANIFEST).resolve())
        for rows in ([], [row, row]):
            changed = {**sdk.load(sdk.ASM_MANIFEST), "functions": rows}
            original = sdk.load("config/overlay_functions.json")
            with patch.object(sdk, "load", side_effect=[changed, original]), self.assertRaises(ValueError):
                sdk.asm_entries(self.overlay)
        for fields in ({"target_file_offset": "0x4344"}, {"size": 72}, {"scope": "title_overlay"},
                       {"compiler": "gcc-2.8.1-psx"}, {"assembler_flags": []}, {"linker_symbols": {}},
                       {"hand_written_assembly": False}, {"hand_written_evidence": "short"},
                       {"name": "unknown"}, {"target_file_sha256": "0" * 64}):
            with self.subTest(fields=fields), self.assertRaises(ValueError):
                sdk.validate_asm_owner({**row, **fields}, self.overlay)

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
        self.assertEqual(sdk.text_address("LIBMCRD", 0x480), sdk.BASE + 0x1D8C)
        self.assertEqual(sdk.text_address("LIBMCRD", 0x118), sdk.BASE + 0x1A08)
        self.assertEqual(sdk.text_address("LIBMCRD", 0x151C), sdk.BASE + 0x2C58)
        self.assertEqual(sdk.text_address("LIBMCRD", 0x18CC), sdk.BASE + 0x2D54)
        self.assertEqual(sdk.text_address("LIBMCRD", 0x118C), sdk.BASE + 0x28CC)
        for offset in (0x1190, 0x1520, 0x18D0):
            with self.assertRaises(ValueError):
                sdk.text_address("LIBMCRD", offset)
        for module, offset in (("LIBPRESS", 0x34), ("BIOS", 0xA0), ("LIBMCRD", 0x1B98)):
            with self.assertRaises(ValueError):
                sdk.text_address(module, offset)

    def test_card_c_is_a_distinct_owner(self):
        source = sdk.load(sdk.C_MANIFEST)
        original = sdk.load("config/overlay_functions.json")
        for fields in ({"target_file_offset": "0x2FD4"}, {"compiler": "gcc-2.7.2-psx"},
                       {"size": 140}, {"target_file_sha256": "0" * 64},
                       {"assembler_flags": ["-O2"]}, {"source_path": "src/recovered/fake.c"}):
            changed = deepcopy(source)
            next(r for r in changed["functions"] if r["name"] == "InitCARD").update(fields)
            with patch.object(sdk, "load", side_effect=[changed, original]), self.assertRaises(ValueError):
                sdk.c_entries(self.overlay)

    def test_movie_card_compiler_variants(self):
        for name, fields in (("MemCardExistCallback", {"compiler_extra_flags": []}),
                             ("MemCardExistCallback", {"assembler_flags": []}),
                             ("MemCardExistCallback", {"size": 768}),
                             ("MemCardExistCallback", {"source_path": "src/sdk/movie_accept.c"}),
                             ("MemCardExistCallback", {"unowned_alignment_pad": {"bytes": 8}}),
                             ("MemCardAcceptCallback", {"compiler_extra_flags": []}),
                             ("MemCardAcceptCallback", {"rdata_sha256": "0" * 64}),
                             ("MemCardAcceptCallback", {"rdata_address": "0x80142204"}),
                             ("MemCardAcceptCallback", {"unowned_alignment_pad": {"bytes": 4}}),
                             ("MemCardGetDirentry", {"assembler_flags": []}),
                             ("MemCardGetDirentry", {"size": 600}),
                             ("MemCardGetDirentry", {"unowned_alignment_pad": {"bytes": 8}}),
                             ("MemCardGetDirentry", {"source_path": "src/sdk/movie_libmcrd.c"}),
                             ("MemCardGetDirentry", {"linker_symbols": {"mcState": "0x80147770"}}),
                             ("MemCardCreateFile", {"size": 248}),
                             ("MemCardFormat", {"compiler": "gcc-2.8.1-psx"}),
                             ("_card_create2", {"assembler_flags": []}),
                             ("_card_create2", {"source_path": "src/sdk/movie_card_format.c"}),
                             ("_card_create2", {"size": 1728}),
                             ("_card_create2", {"unowned_alignment_pad": {"bytes": 4}}),
                             ("_card_format2", {"assembler_flags": []}),
                             ("_card_format2", {"compiler_extra_flags": []})):
            changed = sdk.load(sdk.C_MANIFEST)
            next(r for r in changed["functions"] if r["name"] == name).update(fields)
            with self.subTest(name=name, fields=fields), patch.object(sdk, "load", return_value=changed):
                with self.assertRaises(ValueError):
                    sdk.c_entries(self.overlay)

    def test_remap_cross_segment_calls(self):
        section = SimpleNamespace(id=2, name=".text", data=struct.pack("<I", 0x0C000000),
                                  patches=[(0, 0x4A, (("op", 44), ("const", 0x2C0), ("secbase", 2)))])
        obj = SimpleNamespace(sections={2: section}, xrefs={}, xdefs={})
        word, = struct.unpack("<I", sdk.link_range(obj, "LIBPRESS", 0, 4, {}))
        self.assertEqual((word & 0x3FFFFFF) * 4 + 0x80000000, sdk.BASE + 0x14F0)
        section.patches[0] = (0, 0x4A, (("op", 44), ("const", 0x100), ("secbase", 2)))
        with self.assertRaises(ValueError):
            sdk.link_range(obj, "LIBPRESS", 0, 4, {})
