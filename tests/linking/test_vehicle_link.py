from pathlib import Path
import sys
import unittest
from unittest.mock import patch
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import veh_guard
import vehicle_link


class VehicleTests(unittest.TestCase):
    def test_vehicle_register_checks_reject_gp_and_s7_changes(self):
        from struct import pack
        # A JAL target is an address, even with register-shaped bits.
        self.assertEqual(veh_guard.register_sites(pack("<I", 0x0FFFFFFF)), [])
        for word in (0x0000B821, 0x0000E021, 0x8FB70004, 0xAF9C0000):
            self.assertEqual(veh_guard.register_sites(pack("<II", 0, word)), [(4, word)])

    def test_vehicle_requires_both_gp_domains(self):
        game = dict(name="_gp", value=veh_guard.combined.GP, binding=0, section=0xFFF1)
        module = dict(game, value=veh_guard.MODULE)
        values = (game["value"], module["value"])
        with patch.object(vehicle_link.c, "read_elf", return_value={"symbols": [game, module]}):
            vehicle_link.require_gp(None, *values)
        for symbols in ([game], [module], [game, game], [game, dict(module, binding=1)],
                        [game, dict(module, section=2)], [game, dict(module, value=module["value"] + 4)]):
            with self.subTest(symbols=symbols), patch.object(
                    vehicle_link.c, "read_elf", return_value={"symbols": symbols}):
                with self.assertRaisesRegex(ValueError, "Incorrect GP"):
                    vehicle_link.require_gp(None, *values)

    def test_vehicle_cannot_count_support_twice(self):
        report = dict(gp=veh_guard.combined.GP, closed_objects=[veh_guard.CALLBACK])
        retail = SimpleNamespace(base=veh_guard.MODULE)
        domains = {veh_guard.QUEUE: retail.base}
        with patch.object(veh_guard, "verify"):
            for prior in ([], [veh_guard.CALLBACK, veh_guard.DRIVE], [veh_guard.CALLBACK, veh_guard.QUEUE]):
                with self.assertRaisesRegex(ValueError, "primary VEH"):
                    vehicle_link.build(None, dict(report, closed_objects=prior), [], domains, {}, retail)
            for name in (veh_guard.QUEUE, veh_guard.CALLBACK, veh_guard.DRIVE):
                wrong = dict(domains)
                wrong[name] = report["gp"] if name == veh_guard.QUEUE else retail.base
                with self.assertRaisesRegex(ValueError, "primary VEH"):
                    vehicle_link.build(None, report, [], wrong, {}, retail)

    def test_vehicle_queue_requires_s7_copy(self):
        from struct import pack
        expected = (0x02E02021, 0x24840000)
        for copy, add in ((0x03802021, 0x24840000), (0x02E02021, 0x27840000),
                          (0x02E02021, 0x24841250)):
            with self.assertRaisesRegex(ValueError, "VEH instruction"):
                veh_guard._words(pack("<II", copy, add), 0, *expected)
