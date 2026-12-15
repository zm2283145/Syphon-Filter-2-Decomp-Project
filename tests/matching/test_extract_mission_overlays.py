import hashlib
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch
from zipfile import ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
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

    def test_scoped_bnr_uses_directory_and_verifies_noncanonical_disc(self):
        fog = self.fog + bytearray(2048)
        struct.pack_into("<20sII", fog, 44, b"DLF.RFF", 2, 1)
        dlf, hog, payload = 4096, 4096 + 0xB8, b"code"
        struct.pack_into("<II", fog, dlf + 0x6C, 0xB8, 36)
        struct.pack_into("<IIIIII8s4s", fog, hog, 0, 1, 20, 24, 32, 0, b"OBJ.BNR", payload)
        scope = json.loads(self.scope.read_bytes())
        for row in scope["overlays"][0]["instances"]:
            row["fog_size"] = len(fog)
        self.scope.write_text(json.dumps(scope))
        module = dict(id="OBJ", file="BNR/OBJ.BNR", input="analysis/bnr_modules/OBJ.BNR",
                      file_size=len(payload), file_sha256=extractor.digest(payload), identical_instances=2,
                      instance=dict(disc=1, fog="FOG/TEST.FOG", fog_lba=0, fog_size=len(fog),
                                    archive_entry="DLF.RFF", fog_offset=hex(hog + 32)))
        bnr = self.scope.with_name("bnr_module_scope.json")
        bnr.write_text(json.dumps({"modules": [module]}))
        for archive in self.archives:
            self.write_archive(archive, fog)
        placements = extractor.extract_verified(*self.archives)["BNR/OBJ.BNR"]
        self.assertEqual([(r["disc"], r["fog_offset"]) for r in placements], [(1, hog + 32), (3, hog + 32)])
        self.assertEqual((self.root / module["input"]).read_bytes(), payload)
        fog[hog + 32] ^= 1
        self.write_archive(self.archives[1], fog)
        with self.assertRaisesRegex(ValueError, "BNR module changed"):
            extractor.extract_verified(*self.archives)
        fog[hog + 32] ^= 1
        fog[hog + 24:hog + 32] = b"ALT.BNR\0"
        self.write_archive(self.archives[1], fog)
        with self.assertRaisesRegex(ValueError, "Wrong retail BNR placement inventory"):
            extractor.extract_verified(*self.archives)
