import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import main_file as exe


class MainFileTests(unittest.TestCase):
    def test_header_uses_linked_entry_and_sector_aligned_payload(self):
        header = exe.header(exe.ORIGIN + 8, 2048)
        self.assertEqual(len(header), 2048)
        self.assertEqual(struct.unpack_from("<4I", header, 16), (exe.ORIGIN + 8, 0, exe.ORIGIN, 2048))
        for offset, size in ((-4, 2048), (3, 2048), (2048, 2048), (0, 2049)):
            with self.assertRaises(ValueError):
                exe.header(exe.ORIGIN + offset, size)

    def test_directory_terminal_offset_and_padding_are_checked(self):
        blocks = [("A", b"data"), ("B", b"moredata")]
        archive = exe.pack(1, blocks)
        self.assertEqual(exe.members(archive, 2), (1, blocks))
        self.assertEqual(exe.repack(archive + bytes(4), 2, 8, origin=4), archive + bytes(4))
        with self.assertRaises(ValueError):
            exe.repack(archive + bytes(4), 2, 8)
        for bad in (archive[:-4], archive + b"bad!", exe.pack(1, blocks[:1] * 2)):
            with self.assertRaises(ValueError):
                exe.members(bad, 2)

    def test_embedded_overlay_requires_matching_built_file(self):
        entries = [(name, name[:4].encode()) for name in sorted(exe.OVERLAYS)]
        archive = exe.pack(5, entries)
        self.assertEqual(exe.repack(archive, 3, 4, dict(entries)), archive)
        for name in exe.OVERLAYS:
            with self.assertRaisesRegex(ValueError, "load member"):
                exe.repack(archive, 3, 4, dict(entries) | {name: b"oops"})
        with self.assertRaisesRegex(ValueError, "Incomplete"):
            exe.repack(exe.pack(5, entries[:2]), 2, 4, dict(entries))


if __name__ == "__main__":
    unittest.main()
