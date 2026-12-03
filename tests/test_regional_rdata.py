import hashlib
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional"))
from regional import LOAD, derive_rdata  # noqa: E402


def code(table):
    # lui v0,%hi(table); addu v0,v0,a0; lw v0,%lo(table)(v0); jr v0; nop
    hi, lo = (table + 0x8000) >> 16, table & 0xFFFF
    return [0x3C020000 | hi, 0x00441021, 0x8C420000 | lo, 0x00400008, 0]


def payload(code_at, code_words, table_at, table_words):
    data = bytearray(0x400)
    struct.pack_into("<%dI" % len(code_words), data, code_at - LOAD, *code_words)
    struct.pack_into("<%dI" % len(table_words), data, table_at - LOAD, *table_words)
    return bytes(data)


class RegionalJumpTableTests(unittest.TestCase):
    def test_table_address_follows_the_builds_own_reference(self):
        us_at, us_table, rg_at, rg_table = LOAD, LOAD + 0x100, LOAD + 0x40, LOAD + 0x180
        us_entries, rg_entries = [us_at + 0xC, us_at + 0x10], [rg_at + 0xC, rg_at + 0x10]
        us = payload(us_at, code(us_table), us_table, us_entries)
        rg = payload(rg_at, code(rg_table), rg_table, rg_entries)
        row = {"rdata_address": f"0x{us_table:08X}",
               "rdata_sha256": hashlib.sha256(struct.pack("<2I", *us_entries)).hexdigest()}
        fields, problem = derive_rdata(row, code(us_table), us_at, None, code(rg_table), rg_at,
                                       None, us, rg)
        self.assertIsNone(problem)
        self.assertEqual(fields["rdata_address"], f"0x{rg_table:08X}")
        self.assertEqual(fields["rdata_sha256"],
                         hashlib.sha256(struct.pack("<2I", *rg_entries)).hexdigest())
        self.assertEqual(fields["us_rdata_address"], row["rdata_address"])

    def test_unknown_us_fingerprint_is_reported(self):
        us = payload(LOAD, code(LOAD + 0x100), LOAD + 0x100, [1, 2])
        row = {"rdata_address": f"0x{LOAD + 0x100:08X}", "rdata_sha256": "0" * 64}
        fields, problem = derive_rdata(row, code(LOAD + 0x100), LOAD, None, code(LOAD + 0x100),
                                       LOAD, None, us, us)
        self.assertIsNone(fields)
        self.assertEqual(problem, "us_rdata_fingerprint_not_found")


if __name__ == "__main__":
    unittest.main()
