"""Check the last typed objects and the alignment gaps before BSS or text."""

import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import overlay_progress as progress


class StandaloneAlignmentTests(unittest.TestCase):
    def test_last_objects_stop_before_alignment(self):
        manifest = json.loads(progress.DATA_OBJECTS.read_text(encoding="utf-8"))
        units = progress.expected_overlay_units()
        for owner, symbol, width, boundary in (
                ("InitData_0FEF8", "gCameraAnimIds", 2, 0x10230),
                ("MenuData_08AE0", "D_8014B120", 2, 0x8FD8),
                ("TitleRdata_00008", "D_8014C0E8", 1, 0x7A0)):
            with self.subTest(owner=owner):
                row = next(r for r in manifest["objects"] if r["name"] == owner)
                info = manifest["files"][row["file"]]
                last = int(row["symbols"][symbol], 16) - int(info["load_address"], 16)
                self.assertEqual(last, boundary - 8)
                end = last + width
                self.assertEqual(int(row["file_offset"], 16) + row["size"], end)
                if row["section"] == "data":
                    self.assertEqual(int(info["bss_start"], 16), boundary)
                else:
                    code = next(r for r in progress.scopes()[0]["overlays"] if r["file"] == row["file"])
                    self.assertEqual(int(code["code_start"], 16), boundary)
                # Reject even unmatched data targets in the unowned gap.
                for unit in units:
                    if unit["file"] == row["file"] and unit["file_offset"] < boundary:
                        self.assertLessEqual(unit["file_offset"] + unit["size"], end, unit["name"])
