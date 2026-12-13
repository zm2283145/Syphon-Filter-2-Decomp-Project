"""The ARENA1 jump table comes only from MultiPlayerWpnSnd's linked C ELF."""

import copy
import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "regional")]
import build_progress as build
from bytematch import sha256
from overlay_inventory import qualified_ranges
from overlay_progress import mission_functions, mission_scopes, mission_switch_unit


class MissionSwitchTests(unittest.TestCase):
    def setUp(self):
        self.overlay = copy.deepcopy(next(o for o in mission_scopes() if o["id"] == "ARENA1"))
        self.owner = next(r for r in mission_functions() if r["name"] == "MultiPlayerWpnSnd")

    def test_table_is_one_data_unit_bound_to_one_function(self):
        unit = mission_switch_unit(self.overlay, [self.owner])
        self.assertEqual((unit["file_offset"], unit["size"], unit["kind"]), (0x40, 80, "data"))
        self.assertEqual(unit["symbols"], [])
        self.assertEqual(unit["source_path"], self.owner["source_path"])
        for owners in ([], [self.owner, self.owner], [dict(self.owner, rdata_sha256="0" * 64)],
                       [dict(self.owner, rdata_address="0x8014B994")],
                       [dict(self.owner, target_file="MISSION/OTHER.OVL")]):
            with self.assertRaises(ValueError):
                mission_switch_unit(self.overlay, owners)
        self.overlay["compiler_rdata"]["end"] = "0x94"
        with self.assertRaises(ValueError):
            mission_switch_unit(self.overlay, [self.owner])

    def test_linked_data_requires_correct_owner_address_extent_and_destinations(self):
        unit = mission_switch_unit(self.overlay, [self.owner])
        code = bytes(unit["owner_size"])
        unit["owner_sha256"] = sha256(code)
        data = struct.pack("<I", unit["owner_address"] + 4) * 20
        unit["target_sha256"] = sha256(data)
        section = dict(name=".rdata", type=1, flags=2, address=unit["address"], data=data)
        owner = dict(name=unit["owner"], type=2, size=len(code), value=unit["owner_address"])
        elf = dict(type=2, symbols=[owner], sections=[section])
        with patch.object(build, "read_elf", return_value=elf), \
                patch.object(build, "function_bytes", return_value=code):
            self.assertEqual(build.linked_switch_table(unit, None), data)
            for attrs in ({"address": unit["address"] + 4}, {"flags": 3}, {"type": 8},
                          {"data": data + bytes(4)}, {"data": bytes(80)}):
                elf["sections"] = [dict(section, **attrs)]
                with self.assertRaises(ValueError):
                    build.linked_switch_table(unit, None)
            elf["sections"] = [section]
            for stale in (dict(unit, owner_sha256="0" * 64), dict(unit, size=76)):
                with self.assertRaises(ValueError):
                    build.linked_switch_table(stale, None)
            for offset in (-4, 2, unit["owner_size"]):
                bad = struct.pack("<I", unit["owner_address"] + offset) + data[4:]
                elf["sections"] = [dict(section, data=bad)]
                with self.assertRaisesRegex(ValueError, "outside owner"):
                    build.linked_switch_table(dict(unit, target_sha256=sha256(bad)), None)

    def test_pal_table_requires_identical_case_offsets_and_owner(self):
        def fixture(base):
            image = bytearray(0xFE8)
            struct.pack_into("<III", image, 0xF68, 0x3C018015, 0x00220821,
                             0x8C220000 | ((base + 0x40) & 0xFFFF))
            struct.pack_into("<20I", image, 0x40, *([base + 0xF80] * 20))
            return image

        us, pal = fixture(0x8014B950), fixture(0x8014BB80)
        info = {"id": "ARENA1", "compiler_rdata": {
            **self.overlay["compiler_rdata"], "sha256": sha256(us[0x40:0x90])}}
        table, = qualified_ranges(pal, info, us)["additional_data"]
        self.assertEqual(table["size"], 80)
        self.assertEqual(table["vs_us"], "relocated_switch_targets_only")
        for index in (0x40, 0x8C, 0xF68, 0xF70, 0xFE0):
            bad = bytearray(pal)
            bad[index] ^= 4
            self.assertEqual(qualified_ranges(bad, info, us), {})
