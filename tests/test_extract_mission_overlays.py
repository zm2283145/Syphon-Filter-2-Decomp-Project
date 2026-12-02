import hashlib
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch
from zipfile import ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import extract_mission_overlays as extractor


class MissionArchiveTests(unittest.TestCase):
    def setUp(self):
        local = extractor.ROOT / "local"
        local.mkdir(exist_ok=True)
        self.temporary = tempfile.TemporaryDirectory(dir=local)
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.payload = b"\x5a" * 2048
        self.fog = bytearray(4096)
        self.fog[16:24] = b"TEST.OVL"
        struct.pack_into("<II", self.fog, 36, 1, 1)
        self.fog[2048:] = self.payload
        self.archives = [self.root / "disc1.zip", self.root / "disc2.zip"]
        for archive in self.archives:
            self.write_archive(archive, self.fog)
        self.scope = self.root / "scope.json"
        self.scope.write_text(json.dumps({
            "schema_version": 1,
            "overlays": [{
                "id": "TEST", "file_size": len(self.payload),
                "file_sha256": hashlib.sha256(self.payload).hexdigest(),
                "instances": [{
                    "disc": disc, "fog_lba": 0, "fog_size": len(self.fog),
                    "fog": "FOG/TEST.FOG", "start_sector": 1, "sector_count": 1,
                    "input": f"analysis/mission_overlays/disc{disc}/TEST.OVL",
                } for disc in (1, 3)],
            }],
        }))
        self.enterContext(patch.object(extractor, "ROOT", self.root))
        self.enterContext(patch.object(extractor, "SCOPE", self.scope))
        self.enterContext(patch.object(
            extractor, "ARCHIVES", {1: self.archives[0], 3: self.archives[1]}))

    def write_archive(self, path, fog):
        image = bytearray()
        for offset in range(0, len(fog), 2048):
            sector = bytearray(2352)
            sector[:12] = b"\0" + b"\xff" * 10 + b"\0"
            sector[15] = 2
            sector[24:2072] = fog[offset:offset + 2048]
            image.extend(sector)
        with ZipFile(path, "w") as archive:
            archive.writestr("synthetic.bin", image)

    def test_explicit_archives_override_lookup_without_changing_output(self):
        with patch.object(extractor, "ARCHIVES", {1: Path("absent"), 3: Path("absent")}):
            extractor.extract_verified(*self.archives)
        for disc in (1, 3):
            self.assertEqual(
                (self.root / f"analysis/mission_overlays/disc{disc}/TEST.OVL").read_bytes(),
                self.payload)

    def test_default_archive_lookup_is_preserved(self):
        extractor.extract_verified()
        self.assertEqual(
            (self.root / "analysis/mission_overlays/disc1/TEST.OVL").read_bytes(),
            self.payload)

    def test_partial_archive_override_is_rejected_before_reading(self):
        for archives in ((self.archives[0], None), (None, self.archives[1])):
            with self.subTest(archives=archives), patch.object(
                    extractor, "ZipFile") as reader:
                with self.assertRaisesRegex(ValueError, "both retail mission archives"):
                    extractor.extract_verified(*archives)
                reader.assert_not_called()

    def test_explicit_archive_preserves_directory_and_payload_checks(self):
        for corruption, expected in (("directory", "FOG directory moved"),
                                     ("payload", "Mission overlay changed")):
            with self.subTest(corruption=corruption):
                fog = self.fog.copy()
                if corruption == "directory":
                    struct.pack_into("<I", fog, 36, 2)
                else:
                    fog[2048] ^= 1
                self.write_archive(self.archives[0], fog)
                with self.assertRaisesRegex(ValueError, expected):
                    extractor.extract_verified(*self.archives)
