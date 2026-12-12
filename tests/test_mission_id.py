"""Mission identity words belong to a single reviewed file and source object."""

import copy
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from overlay_progress import DATA_OBJECTS, mission_data_units, mission_id_unit, mission_scopes


class MissionIdentityTests(unittest.TestCase):
    def setUp(self):
        self.overlay = next(o for o in mission_scopes() if o["id"] == "COLO")
        self.objects = json.loads(DATA_OBJECTS.read_text(encoding="utf-8"))
        self.info = self.objects["files"][self.overlay["file"]]
        self.row = next(r for r in self.objects["objects"] if r["file"] == self.overlay["file"])

    def test_one_word_per_unique_module(self):
        for overlay in mission_scopes():
            if overlay["data"]:
                unit = mission_id_unit(overlay, self.objects)
                self.assertTrue(unit["recovered"])
                self.assertEqual((unit["file"], unit["file_offset"], unit["size"]),
                                 (overlay["file"], 0, 4))
                self.assertEqual(unit["target_sha256"], overlay["data"]["sha256"])
                self.assertEqual(unit["manifest"], "overlay_data")

    def test_without_owner_remains_target_only(self):
        unit = mission_id_unit(self.overlay, {"files": {}, "objects": []})
        self.assertFalse(unit["recovered"])
        self.assertNotIn("source_path", unit)

    def test_rejects_ambiguous_or_misaligned_ownership(self):
        for target, key, value in (
                (self.info, "sha256", "0" * 64),
                (self.info, "input", "analysis/other.OVL"),
                (self.info["sections"][0], "end", "0x8"),
                (self.row, "size", 3),
                (self.row, "file_offset", "0x4"),
                (self.row, "symbols", {}),
                (self.row, "source_path", "src/data/overlay/../wrong.c"),
                (self.row, "target_sha256", "0" * 64),
                (self.row, "address", "0x8014B954")):
            with self.subTest(field=key):
                old = target[key]
                target[key] = value
                with self.assertRaises(ValueError):
                    mission_id_unit(self.overlay, self.objects)
                target[key] = old
        self.objects["objects"].append(copy.deepcopy(self.row))
        with self.assertRaises(ValueError):
            mission_id_unit(self.overlay, self.objects)

    def test_initialized_sections_have_disjoint_complete_owners(self):
        expected = {"ARENA1": (0xFE8, 112), "MOSCOW2": (0x50, 2552), "MOSCOW3": (0x730, 2552)}
        for overlay in mission_scopes():
            if overlay["id"] not in expected:
                continue
            with self.subTest(module=overlay["id"]):
                identity, *rest = mission_data_units(overlay, self.objects)
                data = rest[-1]
                self.assertEqual((identity["file_offset"], identity["size"]), (0, 4))
                self.assertEqual((data["file_offset"], data["size"]), expected[overlay["id"]])
                self.assertTrue(data["recovered"])
                self.assertEqual(data["manifest"], "overlay_data")
                self.assertEqual(data["target_sha256"], overlay["additional_data"][-1]["sha256"])
                targets = mission_data_units(overlay, {"files": {}, "objects": []})
                self.assertEqual([unit["recovered"] for unit in targets], [False] * (len(rest) + 1))

    def test_mission_constants_exclude_alignment_and_bss(self):
        expected = {
            "AIRBASEX": [(0x28, 32)],
            "ARENA1": [(0x28, 17), (0x3C, 3), (0xFE8, 112)],
            "COLO": [(0x28, 16), (0xFA0, 16), (0xFB0, 16)],
            "DISCO": [(0x28, 48)],
            "GARAGE": [(0x28, 20), (0xFB0, 24)],
            "HWAY": [(0x28, 4), (0x18F0, 4)],
            "TRAIN": [(8, 80), (0x1BB0, 12)],
            "TRAIN2": [(0x28, 16), (0x2B8, 12)],
        }
        modules = {o["id"]: o for o in mission_scopes()}
        for name, ranges in expected.items():
            with self.subTest(module=name):
                overlay = modules[name]
                units = mission_data_units(overlay, self.objects)[1:]
                self.assertEqual([(u["file_offset"], u["size"]) for u in units], ranges)
                for unit, interval in zip(units, overlay["additional_data"]):
                    self.assertTrue(unit["recovered"])
                    self.assertEqual(unit["target_sha256"], interval["sha256"])

    def test_rejects_wrong_section_or_order(self):
        module = copy.deepcopy(self.overlay)
        module["additional_data"][0]["section"] = "data"
        with self.assertRaises(ValueError):
            mission_data_units(module, {"files": {}, "objects": []})
        module = copy.deepcopy(self.overlay)
        module["additional_data"].reverse()
        with self.assertRaises(ValueError):
            mission_data_units(module, self.objects)
        self.info["sections"][1]["section"] = "data"
        with self.assertRaises(ValueError):
            mission_data_units(self.overlay, self.objects)

    def test_rejects_overlapping_or_misbound_mission_data(self):
        module = copy.deepcopy(next(o for o in mission_scopes() if o["id"] == "MOSCOW2"))
        row = next(o for o in self.objects["objects"] if o["name"] == "Moscow2Fog")
        row["symbols"]["fogScrim"] = "0x8014C3A0"
        with self.assertRaises(ValueError):
            mission_data_units(module, self.objects)
        module["additional_data"][0]["start"] = "0x4C"
        with self.assertRaises(ValueError):
            mission_data_units(module, {"files": {}, "objects": []})
