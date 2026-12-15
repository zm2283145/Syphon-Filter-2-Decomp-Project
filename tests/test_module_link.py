import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined as c
import fnpc
import level_modules
import module_link
import shared_title
import overlay_link
import timer_modules as timers
import weather


class ModuleTests(unittest.TestCase):
    def test_interaction_import_requires_the_arena_bank_and_dispatcher(self):
        owner = SimpleNamespace(name="MultiPlayerWpnSnd")
        bank = "BNR/OBJ_INTR.BNR"
        allowed = shared_title.allowed
        self.assertTrue(allowed(bank, "ARENA1", "OBJ_INTR_0000", owner.name, owner))
        for origin, dest, caller in ((bank, "HWAY", "OBJ_INTR_0000"), (bank, "ARENA1", "OBJ_INTR_0D74"),
                                     ("BNR/OBJ_CAT.BNR", "ARENA1", "OBJ_CAT_0000")):
            self.assertFalse(allowed(origin, dest, caller, owner.name, owner))

    def test_shake_requires_caller_record_and_extent_in_both_images(self):
        base = 0x8000F800
        data = bytearray(0x27438)
        unit = SimpleNamespace(name="GameCameraShakeStart", parts={".text": (base + 0x272AC, 396, None)})
        struct.pack_into("<4I", data, 0x272F4, 0x10A00005, 0x00008021, 0x0800DAD7, 0x00A08021)
        struct.pack_into("<5I", data, 0x27358, 0x24A50044, 0x24020001, 0xA2020000, 0xAE060004, 0xAE070008)
        struct.pack_into("<I", data, 0x273A4, 0x8E020040)
        level_modules.verify_shake([data, data], base, [unit])
        for pos in (0x272F4, 0x27358, 0x273A4):
            bad = bytearray(data)
            bad[pos] ^= 1
            with self.assertRaisesRegex(ValueError, "BNR evidence"):
                level_modules.verify_shake([data, bad], base, [unit])

    def test_snow_mask_reads_four_words_and_uses_module_base(self):
        base = 0x80180000
        image = bytearray(0xB00)
        text = bytearray(len(image))
        unit = SimpleNamespace(parts={".text": (base, len(image), None)})
        relocations = []
        for pos, word in weather.SITES[weather.SNOW].items():
            reg = word >> 21 & 31
            if reg != 23:
                for payload in (image, text):
                    struct.pack_into("<I", payload, pos - 4, 0x02E00021 | reg << 11)
            struct.pack_into("<I", image, pos, word)
            struct.pack_into("<I", text, pos, word & 0xFFFF0000)
            relocations.append((pos, 7, f"OBJ_SNOW_D_{word & 65535:04X}"))
        struct.pack_into("<9I", image, 0x6CC, 0x8CC30000, 0x8CC40004, 0x8CC50008, 0xAFA30010,
                         0xAFA40014, 0xAFA50018, 0x8CC3000C, 0, 0xAFA3001C)
        with patch.object(weather, "_text", return_value=(text, relocations)):
            weather.verify_sites(weather.SNOW, [unit], image, base)
            for off in (0x1C0, 0x6C4, 0x6C8, 0x6E4):
                bad = bytearray(image)
                bad[off] ^= 1
                with self.assertRaises(ValueError):
                    weather.verify_sites(weather.SNOW, [unit], bad, base)
            relocations.pop()
            with self.assertRaisesRegex(ValueError, "Missing weather"):
                weather.verify_sites(weather.SNOW, [unit], image, base)

    def test_main_gp_is_not_module_base(self):
        for bank in module_link.MODULES:
            with self.assertRaisesRegex(ValueError, "outside"):
                overlay_link.load_address(bank, c.GP, 4)
        loads = {overlay_link.load_address(k, 0x80180000, 4) for k in module_link.MODULES}
        self.assertEqual(len(loads), len(module_link.MODULES))

    def test_fnpc_requires_every_indexed_slot(self):
        self.assertEqual(len(fnpc.SITES), 31)
        root = SimpleNamespace(parts={".text": (0x80180000, 0x1BB4, None)},
                               definitions={fnpc.ROOT: 0x80180000}, references={})
        with patch.object(fnpc.veh_guard, "_text", return_value=(bytes(0x1BB4), [])):
            with self.assertRaisesRegex(ValueError, "module references"):
                fnpc.check_sites(root, [bytes(0x2288)], 0x80180000)

    def test_timer_requires_s7_and_true_callback(self):
        base = 0x80180000
        sites = {4: ("callback", 0x4B0, "timer", 8)}
        unit = SimpleNamespace(parts={".text": (base, 12, None)},
                               references={"callback": base + 0x4B0, "timer": 0x8002C5EC})
        text = struct.pack("<III", 0x02E02021, 0x24840000, 0x0C000000)
        relocs = [(4, 7, "callback"), (8, 4, "timer")]
        image = struct.pack("<III", 0x02E02021, 0x248404B0, 0x0C00B17B)
        with patch.object(timers.guard, "_text", return_value=(text, relocs)):
            timers.verify_local([unit], image, base, sites)
            for pos in (2, 4, 8):
                bad = bytearray(image)
                bad[pos] ^= 1
                with self.assertRaises(ValueError):
                    timers.verify_local([unit], bad, base, sites)
            with self.assertRaisesRegex(ValueError, "Unverified timer module GP operand"):
                timers.verify_local([unit], image, c.GP, sites)
            relocs.pop()
            with self.assertRaisesRegex(ValueError, "registration"):
                timers.verify_local([unit], image, base, sites)

    def test_module_reference_cannot_use_an_absolute_provider(self):
        owner = SimpleNamespace(definitions={"target": 4})
        root = SimpleNamespace(definitions={}, references={"target": 4})
        symbol = dict(name="target", value=4, binding=1, section=0xFFF1)
        with patch.object(c, "read_elf", return_value=dict(symbols=[symbol], sections=[])):
            with self.assertRaisesRegex(ValueError, "Unverified module"):
                module_link.verify_symbols(None, [owner], [root])
