import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import localized_pal as local
from localized_pal import pal


class LocalizedLinkTests(unittest.TestCase):
    def test_localized_views_and_missions_follow_their_own_release(self):
        for language in "fis":
            for revision in ("1.0", "1.1"):
                build = pal.regional.build_entry(f"pal-{language}-{revision}")
                with self.subTest(build=build["id"]):
                    code, data, _, tracked = pal.layout(build, pal.regional.overlay_inventory(build))
                    bases = pal.origins(code)
                    shift = local.localized_main.Layout(build).shift
                    end = max(r["address"] + r["size"] for r in tracked if pal.bank(r) == pal.MAIN)
                    self.assertEqual(shift(0x8011F558), end)
                    gp = int(build["startup_gp"], 16)
                    local.validate(build, bases, gp, end)
                    with self.assertRaisesRegex(ValueError, "mission address"):
                        local.validate(build, bases | {"MISSION/TRAIN.OVL": 0x8014BB80}, gp, end)
                    atlas, = [r for r in data if r["source_path"] == "regional/src/pal_accents.c"]
                    text, = [r for r in code if r["name"] == "TextInitialize"]
                    camera = int(text["linker_symbols"]["sf2_text_camera_defaults"], 16)
                    self.assertEqual(camera, int(atlas["symbols"]["palButtonAtlas"], 16) + 36)
                    self.assertEqual(camera + 16, int(atlas["address"], 16) + atlas["size"])

    def test_callback_and_local_storage_follow_distinct_address_domains(self):
        shift = local.localized_main.Layout(pal.regional.build_entry("pal-f-1.0")).shift
        storage = pal.mission_storage
        flag = storage.Access("init", "flag", 0, (0x3C018015, 0xA020C96C))
        callback = storage.Access("init", "gLevelSpecificFinishGobjInitCallback", 8,
                                  (0x3C018012, 0xAC22F558))
        self.assertEqual(storage.english_access(flag, shift).words, (0x3C018015, 0xA020C8FC))
        self.assertEqual(storage.english_access(callback, shift).words, (0x3C018012, 0xAC22F384))
