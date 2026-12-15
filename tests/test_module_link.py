import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined as c
import fnpc
import module_link
import overlay_link
import timer_modules as timers


class ModuleTests(unittest.TestCase):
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
