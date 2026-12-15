import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import overlay_files as files


class OverlayFilesTests(unittest.TestCase):
    def test_physical_loads_separate_banks_at_the_same_vma(self):
        raw = bytearray(124)
        raw[:6] = b"\x7fELF\x01\x01"
        struct.pack_into("<HH", raw, 16, 2, 8)
        struct.pack_into("<I", raw, 28, 52)
        struct.pack_into("<HH", raw, 42, 32, 2)
        for i in range(2):
            struct.pack_into("<8I", raw, 52 + i * 32, 1, 116 + 4 * i, 0x8000,
                             0x9000 + i * 4, 4, 4, 5, 4)
        raw[116:] = b"one!two!"
        segments = files.segments(raw)
        self.assertEqual([segments[k][2] for k in (0x9000, 0x9004)], [b"one!", b"two!"])
        for pos, value in ((16, 1), (44, 3), (88, 117), (88, 121), (96, 0x9000),
                           (96, 0x9001), (100, 2), (104, 5)):
            bad = raw.copy()
            struct.pack_into("<H" if pos < 52 else "<I", bad, pos, value)
            with self.subTest(pos=pos), self.assertRaises(ValueError):
                files.segments(bad)

    def test_missing_segment_and_wrong_bank_permissions_fail(self):
        expected = {".text.caller": ("call", (0x80142150, 4, files.c.digest(b"test")))}
        tags = {"call": "MENU"}
        target = files.load_address("MENU", 0x80142150, 4)
        other = files.load_address("MOVIE", 0x80142150, 4)
        for load, data, flags, error in ((other, b"test", 5, "Missing segment"),
                                         (target, b"bad!", 5, "Wrong segment"),
                                         (target, b"test", 4, "permissions")):
            with self.assertRaisesRegex(ValueError, error):
                files.collect({load: (0x80142150, 4, data, flags)}, expected, tags)

    def test_every_owned_byte_requires_one_matching_source_and_one_segment(self):
        code = dict(name="entry", file_offset=4, size=4, kind="code", recovered=True,
                    target_sha256=files.c.digest(b"test"))
        zero = dict(name="slot", file_offset=8, size=2, kind="data", recovered=True,
                    target_sha256=files.c.digest(bytes(2)))
        parts = [(104, b"te", "code"), (106, b"st", "code"), (108, bytes(2), "data")]
        plan = [code, zero]
        data = files.emit(parts, plan, 100, 10, 12, 16)
        self.assertEqual(data, bytes(4) + b"test" + bytes(4) + b"\xcd" * 4)
        for segments, units in ((parts[:-1], plan), (parts + parts[:1], plan),
                                (parts, plan[:1]), (parts, plan + [zero]),
                                (parts, [code, zero | dict(kind="code")]),
                                (parts, [code, zero | dict(recovered=False)]),
                                (parts + [(110, bytes(1), "data")], plan)):
            with self.assertRaises(ValueError):
                files.emit(segments, units, 100, 10, 12, 16)


if __name__ == "__main__":
    unittest.main()
