"""Coverage checks for the copied world-to-screen transform in OBJ_RAIN."""
import copy
import hashlib
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "regional")]
import bnr_storage as storage
import overlay_progress as progress
from overlay_inventory import qualified_ranges
from overlay_report import plan


class RainTests(unittest.TestCase):
    def setUp(self):
        self.module = copy.deepcopy(next(m for m in progress.mission_scopes()
                                         if m["file"] == storage.RAIN))
        self.rows = [f for f in json.loads(progress.MISSION_FUNCTIONS.read_text())["functions"]
                     if f["target_file"] == storage.RAIN]
        self.owner = next(f for f in self.rows if f["name"] == storage.OWNER)

    def test_one_function_and_no_storage_credit(self):
        progress.validate_mission_functions(self.rows)
        units = progress.mission_code_units(self.module, self.rows)
        self.assertEqual(sum(u["size"] for u in units), 3760)
        self.assertEqual(len(units), len(self.rows))
        unit = next(u for u in units if u["name"] == storage.OWNER)
        self.assertEqual((unit["allocation_size"], unit["size"]), (2116, 2020))
        self.assertEqual(unit["symbols"], [{"name": storage.OWNER, "offset": 0, "size": 2020}])
        raw = bytearray(2116)
        raw[131] = 1
        raw[228] = 2
        unit["target_sha256"] = hashlib.sha256(raw).hexdigest()
        self.assertEqual(storage.code_view(unit, raw), raw[:132] + raw[228:])
        for offset in (0, 132, 227, 2115):
            changed = raw[:]
            changed[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                storage.code_view(unit, changed)
        with self.assertRaises(ValueError):
            progress.mission_code_units(self.module, [f for f in self.rows if f != self.owner])

    def test_reject_unreviewed_exclusions_and_owners(self):
        m = self.module
        row, = m["code_exclusions"]
        for bad in ([], [row, row], [None], [dict(row, start="0x454")],
                    [dict(row, end="0x4BC")], [dict(row, symbol="x")],
                    [dict(row, evidence="")], [dict(row, sha256="0" * 64)]):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                storage.storage(dict(m, code_exclusions=bad))
        with self.assertRaises(ValueError):
            storage.storage(dict(m, file="BNR/OBJ_OTHER.BNR"))
        for changes in ({"size": 2020}, {"name": "impostor"}, {"target_file_offset": "0x3D8"},
                        {"compiler_extra_flags": []}, {"target_sha256": "f" * 64},
                        {"unowned_alignment_pad": {}}, {"source_path": "src/asm/test.s"},
                        {"linker_symbols": {"_gp": "0x80180000", storage.OBJECT: "0x80180458"}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                progress.mission_function_scope(dict(self.owner, **changes))

    def test_nested_elf_object_and_skip_branch(self):
        raw = bytearray(2116)
        raw[124:128] = bytes.fromhex("19000104")
        obj = dict(name=storage.OBJECT, type=1, value=0x80180458, size=96, section=1)
        fn = dict(name=storage.OWNER, type=2, value=0x801803D4, size=2116, section=1)
        elf = dict(sections=[{}, dict(name=".text", address=fn["value"], data=raw)],
                   symbols=[fn, obj])
        storage.verify_object(elf, raw)
        for bad in ([fn], [fn, obj, obj], [fn, dict(obj, section=0)],
                    [fn, dict(obj, type=2)], [fn, dict(obj, value=0x8018045C)],
                    [fn, dict(obj, size=92)], [dict(fn, size=2020), obj]):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                storage.verify_object(dict(elf, symbols=bad), raw)
        for i in (124, 128, 132, 227):
            raw[i] ^= 1
            with self.subTest(i=i), self.assertRaises(ValueError):
                storage.verify_object(elf, raw)
            raw[i] ^= 1

    def test_regional_ranges_skip_only_the_buffer(self):
        raw = bytes(4008)
        m = self.module
        m.pop("data")
        m["code"]["sha256"] = hashlib.sha256(raw[:3856]).hexdigest()
        ranges = qualified_ranges(raw, m, raw)
        mission = {"discs": {"PAL": ["d", "d"]}, "layouts": {"d": {"foo": "f"}},
                   "fogs": {"f": {"bnr/OBJ_RAIN.BNR": "p"}},
                   "placements": {"p": {"payload": "rain", "reviewed_ranges": ranges}},
                   "payloads": {"rain": {"size": len(raw)}}}
        inventory = {"standalone": {}, "mission": mission}
        units, unknown = plan(inventory, "PAL")
        self.assertEqual(sorted((k[3], v[0]) for k, v in units.items()), [(0, 1112), (1208, 2648)])
        self.assertEqual(unknown["bnr"], 248)
        ranges["code"]["size"] = 3856
        with self.assertRaisesRegex(ValueError, "omit runtime storage"):
            plan(inventory, "PAL")
