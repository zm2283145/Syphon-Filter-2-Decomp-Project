"""Reject partial PAL overlay table evidence without requiring retail files."""

import json
from pathlib import Path
import struct
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "regional"), str(ROOT / "tools")]
import overlay_rdata as tables


class StandaloneTableTests(unittest.TestCase):
    def setUp(self):
        version = "SCES_022.85_MAIN.json"
        self.scope = json.loads((ROOT / "regional/scopes" / version).read_text())
        rows = json.loads((ROOT / "regional" / version).read_text())["functions"]
        self.owners = {r["name"]: r for r in rows if r["name"] in tables.LAYOUTS}

    def test_disjoint_prefix_owners(self):
        self.assertEqual(set(self.owners), set(tables.LAYOUTS))
        tables.validate_layout({"functions": list(self.owners.values())}, self.scope)
        row = self.owners["iExecuteMain"]
        for attrs in ({"target_file": "BIN/MOVIE.OVL"}, {"target_file_sha256": "0" * 64},
                      {"rdata_size": 24}, {"rdata_address": "0x80120000"},
                      {"us_rdata_address": "0x80130000"}, {"source_path": "unowned.c"},
                      {"name": "Other"}):
            with self.assertRaises(ValueError):
                tables.validate_layout({"functions": [dict(row, **attrs)]}, self.scope)
        base = int(row["address"], 16) - int(row["target_file_offset"], 16)
        code = int(self.scope["overlays"]["MENU"]["code_start"], 16)
        overlap = dict(row, rdata_file_offset=hex(code - 4), rdata_address=hex(base + code - 4))
        for rows in ([row, row], [overlap], [{k: v for k, v in row.items() if k != "rdata_size"}]):
            with self.assertRaises(ValueError):
                tables.validate_layout({"functions": rows}, self.scope)

    def test_switch_targets_separators_and_raw_slice(self):
        row = self.owners["iCardCheckError"]
        owner = int(row["address"], 16)
        start = int(row["rdata_file_offset"], 16)
        entries = [owner] * 7 + [0] + [owner + 4] * 7 + [0]
        data = struct.pack("<16I", *entries)
        retail = bytes(start) + data
        row.update(rdata_sha256=tables.sha(data), target_file_sha256=tables.sha(retail))
        tables.validate_contents(row, data, retail)
        for i, word in ((0, 0), (0, owner + 2), (1, owner + row["size"]), (7, owner), (15, 4)):
            bad = bytearray(data)
            struct.pack_into("<I", bad, 4 * i, word)
            with self.assertRaises(ValueError):
                tables.validate_contents(dict(row, rdata_sha256=tables.sha(bad)), bad)
        for bad in (b"x" + retail[1:], retail[:-4], retail[:-4] + b"xxxx"):
            with self.assertRaises(ValueError):
                tables.validate_contents(row, data, bad)

    def test_five_distinct_title_names_and_symbols(self):
        row = self.owners["title_04198"]
        start = int(row["rdata_file_offset"], 16)
        retail = bytearray(start)
        ptrs = []
        for delta, key, name in tables.NAMES:
            retail[start + delta:start + delta + len(name)] = name
            ptrs.append(int(row["linker_symbols"][key], 16))
        data = struct.pack("<5I", *ptrs)
        retail.extend(data)
        row.update(target_file_sha256=tables.sha(retail))
        tables.validate_contents(row, data, retail)
        retail[start - 56] ^= 1
        with self.assertRaises(ValueError):
            tables.validate_contents(dict(row, target_file_sha256=tables.sha(retail)), data, retail)
        row["linker_symbols"][tables.NAMES[0][1]] = hex(ptrs[1])
        with self.assertRaises(ValueError):
            tables.validate_contents(row, data)

    def test_zero_initializer_is_exact_and_bound_to_owner(self):
        row = self.owners["CollisionDetectorInitParams"]
        code = bytes(row["size"])
        row.update(target_sha256=tables.sha(code))
        owner = dict(type=2, name=row["name"], value=int(row["address"], 16), size=len(code))
        table = dict(type=1, flags=2, name=".rdata", size=16, data=bytes(16),
                     address=int(row["rdata_address"], 16))
        elf = dict(type=2, symbols=[owner], sections=[table])
        with patch("elf32.read_elf", return_value=elf), patch("elf32.function_bytes", return_value=code), \
                patch("match_shared.text_bytes", return_value=code):
            tables.verify_link(row, None)
            for attrs in ({"flags": 3}, {"address": table["address"] + 4}, {"type": 8},
                          {"data": bytes(20), "size": 20}, {"data": bytes(12), "size": 12}):
                elf["sections"] = [dict(table, **attrs)]
                with self.assertRaises(ValueError):
                    tables.verify_link(row, None)
            elf["sections"] = [table]
            elf["symbols"] = [owner, owner]
            with self.assertRaises(ValueError):
                tables.verify_link(row, None)
        bad = b"x" + bytes(15)
        with self.assertRaises(ValueError):
            tables.validate_contents(dict(row, rdata_sha256=tables.sha(bad)), bad)

    def test_table_address_is_read_from_the_local_instruction_pair(self):
        old, new = 0x80120000, 0x80130000

        def image(base, off):
            data = bytearray(256)
            struct.pack_into("<4I", data, 128, 0x3C020000 | (base >> 16),
                             0x00441021, 0x8C420000 | off, 0x03E00008)
            struct.pack_into("<7I", data, off, *([base + 128] * 7))
            return data

        us, pal = image(old, 0x30), image(new, 0x40)
        row = dict(name="iExecuteMain", address=hex(old + 128), size=16,
                   target_file_offset="0x80", rdata_address=hex(old + 0x30),
                   rdata_sha256=tables.sha(us[0x30:0x4C]))
        fields, error = tables.derive(row, us, pal, new + 128, new, None, None, {})
        self.assertIsNone(error)
        self.assertEqual(fields["rdata_address"], "0x80130040")
        pal[0x40] ^= 4
        self.assertIsNone(tables.derive(row, us, pal, new + 128, new, None, None, {})[0])
