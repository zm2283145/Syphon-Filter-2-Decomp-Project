import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined
import mission_storage


class MissionLinkStorageTests(unittest.TestCase):
    def test_module_gp_halfword_access_requires_its_original_relocation(self):
        base = 0x80180000
        image = struct.pack("<I", 0x86E20008) + bytes(8)
        name, owner, symbol = "BNR/TEST.BNR", "owner", "phase"
        u = combined.Unit(owner, None, {".text": (base, 4, "")}, {}, {symbol: base + 8}, 0)
        layout = ("TEST", {symbol: (8, 2)}, (mission_storage.GpAccess(owner, symbol, 0, 0x86E20008),))
        sec = {"name": ".rel.text", "data": struct.pack("<II", 0, 7)}
        elf = {"sections": [sec], "symbols": [{"name": symbol}]}
        with patch.dict(mission_storage.LAYOUTS, {name: layout}), \
                patch.object(combined, "read_elf", return_value=elf):
            self.assertEqual(mission_storage.verify(name, (image,), base, [u]),
                             ("TEST", {symbol: (base + 8, 2)}))
            sec["data"] = struct.pack("<II", 0, 6)
            with self.assertRaisesRegex(ValueError, "missing source relocation"):
                mission_storage.verify(name, (image,), base, [u])

    def test_requires_matching_retail_and_source_relocations_and_local_callback(self):
        base = 0x8014B950
        image = bytearray(32)
        struct.pack_into("<IIII", image, 0, 0x3C028015, 0x2442B960, 0x3C018015, 0xAC20B968)
        # Both signed low halves use the canonical carried high half.
        accesses = (mission_storage.Access("init", "exampleFinishInit", 0, (0x3C028015, 0x2442B960),
                                           local_callback=True),
                    mission_storage.Access("init", "state", 8, (0x3C018015, 0xAC20B968)))
        filename = "MISSION/TEST.OVL"
        layout = ("TEST", {"state": (24, 4)}, accesses)
        init = combined.Unit("init", None, {".text": (base, 16, "")}, {},
                             {"exampleFinishInit": base + 16, "state": base + 24}, 0)
        cb = combined.Unit("exampleFinishInit", None, {".text": (base + 16, 8, "")},
                           {"exampleFinishInit": base + 16}, {}, 0)
        rel = [(0, 5), (4, 6), (8, (1 << 8) | 5), (12, (1 << 8) | 6)]
        sec = {"name": ".rel.text"}
        elf = {"sections": [sec], "symbols": [{"name": "exampleFinishInit"}, {"name": "state"}]}
        sec["data"] = b"".join(struct.pack("<II", *r) for r in rel)
        with patch.dict(mission_storage.LAYOUTS, {filename: layout}), \
                patch.object(combined, "read_elf", return_value=elf):
            args = (filename, (image, image), base, [init, cb])
            self.assertEqual(mission_storage.verify(*args), ("TEST", {"state": (base + 24, 4)}))
            corrupt = bytearray(image)
            corrupt[0] ^= 1
            with self.assertRaisesRegex(ValueError, "invalid retail reference"):
                mission_storage.verify(filename, (image, corrupt), base, [init, cb])
            cb.definitions["exampleFinishInit"] += 4
            with self.assertRaisesRegex(ValueError, "callback not defined in its own image"):
                mission_storage.verify(*args)
            cb.definitions["exampleFinishInit"] -= 4
            sec["data"] = sec["data"][:-8]
            with self.assertRaisesRegex(ValueError, "missing source relocation"):
                mission_storage.verify(*args)
