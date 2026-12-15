import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import startup


class StartupTests(unittest.TestCase):
    @staticmethod
    def image():
        exe = bytearray(192)
        exe[:8] = b"PS-X EXE"
        struct.pack_into("<I", exe, 16, 0x8000F820)
        struct.pack_into("<II", exe, 32 + 116, 0x3C018012, 0xAC3FFA2C)
        struct.pack_into("<II", exe, 32 + 144, 0x3C1F8012, 0x8FFFFA2C)
        return exe

    def test_signed_low_and_both_headers(self):
        good = self.image()
        self.assertEqual(startup.saved_return([good, good], 32), 0x8011FA2C)
        for pos in (1, 16, 32 + 116, 32 + 122, 32 + 144, 32 + 148):
            bad = self.image()
            bad[pos] ^= 1
            with self.assertRaises(ValueError):
                startup.saved_return([good, bad], 32)
        with self.assertRaises(ValueError):
            startup.saved_return([good], 32)

    def test_elf_entry_must_match_both_discs(self):
        address = 0x8000F820
        path = unittest.mock.Mock()
        path.read_bytes.return_value = bytes(24) + struct.pack("<I", address)
        symbol = dict(binding=1, name="__SN_ENTRY_POINT", value=address)
        bad = self.image()
        bad[16] ^= 1
        with patch.object(startup.c, "read_elf", return_value={"symbols": [symbol]}):
            with self.assertRaisesRegex(ValueError, "linked entry"):
                startup.verify_entry(path, [], {}, [self.image(), bad])
