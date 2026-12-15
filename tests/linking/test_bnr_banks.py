from pathlib import Path
import struct
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import bnr_banks as b
import overlay_link
import shared_title


class BnrLinks(unittest.TestCase):
    def test_module_call_rejects_an_alias_outside_the_jal_region(self):
        self.assertEqual(b.jal(0x8015BD90), 0x0C056F64)
        for address in (0x9015BD90, 0x8015BD91):
            with self.assertRaisesRegex(ValueError, "module call address"):
                b.jal(address)

    def test_distinct_load_ranges_for_the_same_module_origin(self):
        starts = [overlay_link.load_address(key, b.BASE, 0x10000) for key in b.MODULES]
        self.assertEqual(len(set(starts)), len(b.MODULES))
        self.assertTrue(all(x + 0x10000 <= y for x, y in zip(starts, starts[1:])))
        for start, size in ((b.BASE - 4, 4), (b.BASE, 0x10004), (b.BASE, 0)):
            with self.assertRaises(ValueError):
                overlay_link.load_address(b.MODULES[0], start, size)

    def test_snd_init_call_requires_live_jal_and_source_relocation(self):
        symbol, dest, offset = "sf_func_80161850", 0x80161850, 0x204
        owner = SimpleNamespace(name="SOUNDObjInit", parts={".text": (dest, 4, None)},
                                definitions={"SOUNDObjInit": dest})
        user = SimpleNamespace(name="OBJ_SND_0000", path=None, references={symbol: dest},
                               parts={".text": (b.BASE, 548, None)})
        image = bytes(offset) + struct.pack("<I", 0x0C000000 | ((dest >> 2) & 0x3ffffff))
        code = dict(name=".text", data=bytes(offset) + struct.pack("<I", 0x0C000000))
        rel = dict(name=".rel.text", data=struct.pack("<II", offset, 4))
        elf = dict(symbols=[dict(name=symbol)], sections=[code, rel])
        retail = SimpleNamespace(images=(image,))
        with patch.object(b.c, "read_elf", return_value=elf):
            b.verify_call(user, symbol, owner, retail)
            with self.assertRaises(ValueError):
                b.verify_call(user, symbol, owner, SimpleNamespace(images=(image, bytes(len(image)))))
            for off, kind in ((offset, 2), (offset + 4, 4)):
                rel["data"] = struct.pack("<II", off, kind)
                with self.assertRaisesRegex(ValueError, "relocation"):
                    b.verify_call(user, symbol, owner, retail)
        for dst in ("BNR/OBJ_DOOR.BNR", "TITLE", "MOVIE", "ARENA1"):
            self.assertFalse(shared_title.allowed("BNR/OBJ_SND.BNR", dst, user.name, owner.name, owner))
        self.assertFalse(shared_title.allowed("BNR/OBJ_SND.BNR", "INIT", "OBJ_FIRE_0000", owner.name, owner))

    def test_vehicle_secondary_proof_does_not_merge_with_primary(self):
        bank = "BNR/OBJ_VEH.BNR"
        report = dict(primary_objects=["callback"], vehicle_link=dict(roots=["queue"]),
                      closed_objects=["callback", "queue"], closed_sections={".text": 8})
        b.project(bank, (report, None, []), [], {})
        prior, shared = report["bank_proofs_by_image"]
        self.assertEqual([p["closed_objects"] for p in prior["bank_proofs_by_image"]],
                         [["callback"], ["queue"]])
        self.assertEqual(shared["closed_objects"], [])
        report["primary_objects"].append("queue")
        with self.assertRaisesRegex(ValueError, "prior proofs"):
            b.project(bank, (report, None, []), [], {})
