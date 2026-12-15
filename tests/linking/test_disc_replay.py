import hashlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import Mock

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
from disc_replay import RAW_SECTOR, SECTOR, replay


class TrackReplayTests(unittest.TestCase):
    def setUp(self):
        root = tempfile.TemporaryDirectory()
        self.addCleanup(root.cleanup)
        self.file = Path(root.name) / "generated"
        self.file.write_bytes(b"A" * SECTOR + b"YZ")
        frame = b"\0" + b"\xff" * 10 + b"\0" + bytes(3) + b"\x02" + bytes(8)
        tail = bytes(RAW_SECTOR - len(frame) - SECTOR)
        self.track = (b"P" * RAW_SECTOR + frame + b"A" * SECTOR + tail
                      + frame + b"YZ" + b"Z" * (SECTOR - 2) + tail + b"T" * RAW_SECTOR)
        self.digest = hashlib.sha256(self.track).hexdigest()
        self.spans = [(1, SECTOR + 2, self.file)]

    def check(self, track=None, spans=None):
        return replay(io.BytesIO(self.track if track is None else track),
                      len(self.track), self.digest, self.spans if spans is None else spans)

    def test_preserves_partial_sector_and_nonfile_bytes(self):
        self.assertEqual(self.check(), SECTOR + 2)

    def test_private_stream_keeps_raw_framing_and_checks_writes(self):
        output = io.BytesIO()
        args = (len(self.track), self.digest, self.spans)
        replay(io.BytesIO(self.track), *args, sink=output)
        self.assertEqual(output.getvalue(), self.track)
        with self.assertRaisesRegex(ValueError, "Short private"):
            replay(io.BytesIO(self.track), *args, sink=Mock(write=Mock(return_value=0)))

    def test_rejects_changed_or_short_source(self):
        self.file.write_bytes(b"A" * SECTOR + b"YX")
        with self.assertRaisesRegex(ValueError, "comparison failed"):
            self.check()
        self.file.write_bytes(b"A")
        with self.assertRaisesRegex(ValueError, "size"):
            self.check()

    def test_authenticates_donor_even_under_replaced_data(self):
        corrupt = bytearray(self.track)
        corrupt[RAW_SECTOR + 24] ^= 1
        with self.assertRaisesRegex(ValueError, "Unauthenticated"):
            self.check(corrupt)
        with self.assertRaisesRegex(ValueError, "Short track"):
            self.check(self.track[:-1])

    def test_rejects_overlapping_or_invalid_extents(self):
        for spans in ([], self.spans * 2, [(3, SECTOR + 2, self.file)]):
            with self.assertRaises(ValueError):
                self.check(spans=spans)
        corrupt = bytearray(self.track)
        corrupt[RAW_SECTOR + 18] = corrupt[RAW_SECTOR + 22] = 32
        with self.assertRaisesRegex(ValueError, "Mode 2 Form 1"):
            self.check(corrupt)
