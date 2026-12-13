import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional"))
from overlay_inventory import allocation_evidence, fingerprint, initialized_data, nested_payloads, qualified_ranges
from overlay_report import plan, project


class RegionalOverlayInventoryTests(unittest.TestCase):
    def test_title_window_requires_pointer_shape_and_unchanged_nonpointer_data(self):
        us = struct.pack("<2I", 0x80112200, 123)
        pal = struct.pack("<2I", 0x80113300, 123)
        self.assertEqual(initialized_data(pal, 0, "TITLE.OVL", us)["vs_us"], "pointer_words_only")
        self.assertIsNone(initialized_data(pal, 0, "MOVIE.OVL", us))
        self.assertIsNone(initialized_data(struct.pack("<2I", 0x80113300, 456), 0, "TITLE.OVL", us))

    def test_padding_requires_a_proven_logical_prefix_and_pure_sector_fill(self):
        logical = b"overlay bytes"
        fill = b"\xcd" * 7
        self.assertEqual(allocation_evidence(logical + fill, logical), {
            "logical_prefix": fingerprint(logical),
            "verified_sector_padding": fingerprint(fill),
        })
        self.assertEqual(allocation_evidence(b"not the overlay" + fill, logical), {})
        self.assertNotIn("verified_sector_padding",
                         allocation_evidence(logical + fill + b"\x01", logical))

    def test_qualified_code_does_not_ignore_arbitrary_immediates(self):
        us_code = struct.pack("<3I", 0x0C001234, 0x2402000A, 0x03E00008)
        scope = {"id": "test", "code": {
            "start": "0x0", "end": "0xC", "sha256": fingerprint(us_code)["sha256"],
        }}
        different_target = struct.pack("<3I", 0x0C004321, 0x2402000A, 0x03E00008)
        different_addiu = struct.pack("<3I", 0x0C004321, 0x2402000B, 0x03E00008)
        self.assertEqual(qualified_ranges(different_target, scope, us_code)["code"]["vs_us"],
                         "direct_jump_targets_only")
        self.assertEqual(qualified_ranges(different_addiu, scope, us_code), {})
        self.assertEqual(qualified_ranges(different_target[:8], scope, us_code), {})

    def test_additional_code_can_be_qualified_without_classifying_the_gap(self):
        us = struct.pack("<4I", 0x2402000A, 0xDEADBEEF, 0x0C001234, 0x03E00008)
        pal = struct.pack("<4I", 0x2402000B, 0x12345678, 0x0C004321, 0x03E00008)
        scope = {"id": "test", "code": {
            "start": "0x0", "end": "0x4", "sha256": fingerprint(us[:4])["sha256"],
        }, "additional_code": [{
            "start": "0x8", "end": "0x10", "sha256": fingerprint(us[8:])["sha256"],
        }]}
        self.assertEqual(qualified_ranges(pal, scope, us), {"additional_code": [{
            "start": 8, **fingerprint(pal[8:]), "vs_us": "direct_jump_targets_only",
        }]})

    def test_dlf_nested_module_is_bounded_by_hog_length_not_member_end(self):
        data = bytearray(256)
        struct.pack_into("<2I", data, 0x14, 0x80, 4)
        data[0x80:0x84] = b"OVL!"
        struct.pack_into("<2I", data, 0x6C, 0x90, 0x28)
        struct.pack_into("<6I", data, 0x90, 0, 1, 0x14, 0x18, 0x24, 0)
        data[0xA8:0xB0] = b"OBJ.BNR\0"
        data[0xB4:0xB8] = b"BNR!"
        data[0xB8:] = b"\xcd" * (len(data) - 0xB8)
        self.assertEqual(list(nested_payloads(data, "test")), [
            ("dlf_overlay", "overlay", b"OVL!"),
            ("bnr", "OBJ.BNR", b"BNR!"),
        ])
        struct.pack_into("<I", data, 0x70, len(data))
        with self.assertRaisesRegex(ValueError, "BNR HOG.*invalid byte extent"):
            list(nested_payloads(data, "test"))

    def test_scope_reports_deduplicate_logical_copies_without_credit_or_padding(self):
        logical = "a" * 64
        code = {"start": 8, "size": 20, "sha256": "b" * 64}
        data = {"start": 0, "size": 4, "sha256": "c" * 64}
        second_code = {"start": 32, "size": 4, "sha256": "d" * 64}
        mission = {
            "discs": {"PAL": ["disc", "disc"]},
            "layouts": {"disc": {"FOG/ONE.FOG": "fog", "FOG/TWO.FOG": "fog"}},
            "fogs": {"fog": {"dlf_overlay/overlay": "nested", "fog_overlay/ONE.OVL": "allocation"}},
            "placements": {
                "nested": {"payload": logical},
                "allocation": {"payload": "allocation_bytes",
                               "logical_prefix": {"sha256": logical, "size": 40},
                               "reviewed_ranges": {"code": code, "data": data,
                                                   "additional_code": [second_code]}},
            },
            "payloads": {logical: {"size": 40}, "allocation_bytes": {"size": 2048}},
        }
        inventory = {"standalone": {}, "mission": mission}
        original = {"units": [{"name": "matched", "measures": {
            "total_code": "10", "matched_code": "10", "total_functions": 1, "matched_functions": 1,
        }}], "categories": []}
        result = project(original, inventory, "PAL")
        self.assertEqual(len(result["units"]), 4)
        self.assertEqual(result["measures"]["total_code"], "34")
        self.assertEqual(result["measures"]["matched_code"], "10")
        self.assertEqual(result["measures"]["total_data"], "4")
        self.assertNotIn("matched_data", result["measures"])
        self.assertEqual(result["measures"]["total_functions"], 1)
        self.assertEqual(plan(inventory, "PAL")[1]["mission"], 12)
        spans = mission["placements"]["allocation"]["reviewed_ranges"]
        spans["additional_data"] = [{"start": 36, "size": 4, "sha256": "e" * 64}]
        result = project(original, inventory, "PAL")
        self.assertEqual(result["measures"]["total_data"], "8")
        self.assertNotIn("matched_data", result["measures"])
        self.assertEqual(plan(inventory, "PAL")[1]["mission"], 8)
        spans["additional_data"][0]["start"] = 32
        with self.assertRaisesRegex(ValueError, "overlapping reviewed ranges"):
            plan(inventory, "PAL")
        del spans["additional_data"]
        second_code["start"] = 24
        with self.assertRaisesRegex(ValueError, "overlapping reviewed ranges"):
            plan(inventory, "PAL")

    def test_moscow_relocations_must_match_the_initializer_and_all_six_fields(self):
        def module(address):
            image = bytearray(0xA48)
            descriptor = address + 0x9B0
            struct.pack_into("<II", image, 0x30, 0x3C040000 | ((descriptor + 0x8000) >> 16),
                             0x24840000 | (descriptor & 0xFFFF))
            for offset, dest in ((0, 0), (4, 0x3C8), (8, 0x790),
                                 (0x1C, 0), (0x24, 0x3C8), (0x28, 0x5AC)):
                struct.pack_into("<I", image, 0xA00 + offset, address + dest)
            return image

        us = module(0x8014B9A0)
        scope = {"id": "MOSCOW2", "additional_data": [{
            "start": "0x50", "end": "0xA48", "sha256": fingerprint(us[0x50:])["sha256"],
        }]}
        pal = module(0x8014BBD0)
        spans = qualified_ranges(pal, scope, us)["additional_data"]
        self.assertEqual(spans, [{"start": 0x50, **fingerprint(pal[0x50:]),
                                  "vs_us": "relocated_fog_pointers_only"}])
        for index in (0x34, 0x50, 0xA00, 0xA28):
            corrupt = bytearray(pal)
            corrupt[index] ^= 4
            self.assertEqual(qualified_ranges(corrupt, scope, us), {})
