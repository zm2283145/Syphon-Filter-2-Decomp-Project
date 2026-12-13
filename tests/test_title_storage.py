"""Exclude alignment and runtime directory records from TITLE initialized data."""

import copy
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import overlay_progress as progress


class TitleStorageTests(unittest.TestCase):
    def test_directory_buffer_and_preceding_alignment_are_excluded(self):
        units = [u for u in progress.expected_overlay_units()
                 if u["file"] == "BIN/TITLE.OVL" and u["kind"] == "data"]
        self.assertEqual(max(u["file_offset"] + u["size"] for u in units), 0xB7C4)
        self.assertNotIn("TitleData_0B7C4", {u["name"] for u in units})
        owners = json.loads(progress.DATA_OBJECTS.read_text(encoding="utf-8"))
        info = owners["files"]["BIN/TITLE.OVL"]
        self.assertEqual(int(info["bss_start"], 16), 0xB7C8)
        self.assertEqual(int(info["load_address"], 16) + 0xB7C8 + 15 * 40, 0x80157370)

    def test_rejects_stale_suffix_or_extension_into_padding(self):
        data = json.loads(progress.DATA_SCOPE.read_text(encoding="utf-8"))
        owners = json.loads(progress.DATA_OBJECTS.read_text(encoding="utf-8"))
        info = owners["files"]["BIN/TITLE.OVL"]
        for end in ("0xB7C8", "0xB7D8"):
            stale = copy.deepcopy(info)
            stale["sections"][-1]["end"] = end
            with self.assertRaises(ValueError):
                progress.check_title_storage(data, stale)
        with self.assertRaises(ValueError):
            progress.check_title_storage(data, dict(info, bss_start="0xB7D8"))
        with self.assertRaises(ValueError):
            progress.check_title_storage(dict(data, confirmed_bss=[]), info)
