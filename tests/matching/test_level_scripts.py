import copy
import json
from pathlib import Path
import struct
import sys
import unittest
from unittest.mock import Mock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import level_scripts as scripts


class ScriptPackageTests(unittest.TestCase):
    def test_full_source_packages(self):
        rows = scripts.level_scripts()
        built = scripts.build(rows)
        self.assertEqual(built, scripts.build(list(reversed(rows))))
        self.assertEqual(len(rows), 26)
        self.assertEqual(sum(r["size"] for r in rows), 97332)
        for disc, count, size in ((1, 29, 38), (3, 14, 39)):
            records = list(scripts.RECORD.iter_unpack(built[disc]))
            self.assertEqual(len(records), size)
            self.assertEqual(records, sorted(records))
            sectors = dict(records)
            placements = 0
            for row in rows:
                for inst in row["instances"]:
                    if inst["disc"] != disc:
                        continue
                    first = inst["fog_lba"] + inst["start_sector"]
                    payload = b"".join(sectors.pop(first + n) for n in range(inst["sector_count"]))
                    self.assertEqual(scripts.sha256(payload[:row["size"]]), row["sha256"])
                    self.assertEqual(payload[row["size"]:], b"\xcd" * (len(payload) - row["size"]))
                    placements += 1
            self.assertEqual(placements, count)
            self.assertFalse(sectors)

    def test_invalid_source_and_overlapping_placements(self):
        row = scripts.level_scripts()[0]
        with patch.object(scripts, "assemble", return_value=bytes(row["size"])):
            with self.assertRaisesRegex(ValueError, "source mismatch"):
                scripts.build([row])
        row["instances"].append(copy.copy(row["instances"][0]))
        with self.assertRaisesRegex(ValueError, "Overlapping"):
            scripts.build([row])

    def test_each_alias_requires_its_iso_placement_directory_and_sectors(self):
        row = next(r for r in scripts.level_scripts()
                   if sum(i["disc"] == 1 for i in r["instances"]) >= 2)
        row["instances"] = [i for i in row["instances"] if i["disc"] == 1][:2]
        package = scripts.build([row])[1]
        files = [dict(path=scripts.EXECUTABLES[1], lba=20, size=3, is_directory=False)]
        sectors = dict(scripts.RECORD.iter_unpack(package))
        sectors[20] = b"exe"
        for inst in row["instances"]:
            base = inst["fog_lba"]
            files.append(dict(path=inst["fog"], lba=base, size=inst["fog_size"], is_directory=False))
            head = bytearray(scripts.SECTOR)
            struct.pack_into("<I12x20sII", head, 0, 0x80000001, inst["entry"].encode(),
                             inst["start_sector"], inst["sector_count"])
            sectors[base] = head
        image = Mock()
        image.inventory.return_value = files
        image.read.side_effect = lambda lba, size: sectors[lba][:size]
        with patch.object(scripts, "CONFIG_PATH") as config:
            config.read_bytes.return_value = json.dumps({"target_executable_sha256": scripts.sha256(b"exe")})
            self.assertEqual(scripts.verify(1, image, package, [row]), 2)
            with self.assertRaisesRegex(ValueError, "sector mismatch"):
                scripts.verify(1, image, package[:-1] + b"\0", [row])
            with self.assertRaisesRegex(ValueError, "sector mismatch"):
                scripts.verify(1, image, package[:scripts.RECORD.size], [row])
            with self.assertRaisesRegex(ValueError, "Truncated packaged"):
                scripts.verify(1, image, package[:-1], [row])
            with self.assertRaisesRegex(ValueError, "duplicate packaged"):
                scripts.verify(1, image, package + package[-scripts.RECORD.size:], [row])
            with self.assertRaisesRegex(ValueError, "Untracked script placement"):
                scripts.verify(1, image, package, [dict(row, instances=row["instances"][:1])])
            sectors[base][36] ^= 1
            with self.assertRaisesRegex(ValueError, "directory mismatch"):
                scripts.verify(1, image, package, [row])
            files[-1]["lba"] += 1
            with self.assertRaisesRegex(ValueError, "ISO placement"):
                scripts.verify(1, image, package, [row])


if __name__ == "__main__":
    unittest.main()
