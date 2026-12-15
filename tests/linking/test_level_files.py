import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import level_files as levels
import script_dispatch as vm


class LevelFilesTests(unittest.TestCase):
    def test_complete_package_uses_new_script_and_recalculates_directory(self):
        world = SimpleNamespace(fog="FOG/TEST.FOG", bank="TEST", script="TEST.SS", extent=4, bnr=())
        overlays = {name: b"demo" for name in levels.names("TEST", "TEST") if name.endswith(".OVL")}
        dlf = bytearray(2048)
        struct.pack_into("<II", dlf, 20, 184, 4)
        dlf[184:188] = b"demo"
        script = bytes(2048)
        contents = {name: data + b"\xcd" * 2044 for name, data in overlays.items()}
        contents.update({"DLF.RFF": dlf, "TEST.SS": script})
        entries = [(name, contents.get(name, b"")) for name in levels.names("TEST", "TEST")]
        archive = levels.directory(entries) + b"".join(data for _, data in entries) + b"\xcd" * 29
        self.assertEqual(levels.rebuild(archive, world, overlays, {}, script), (archive, 0, 0))
        for pos in (0, 4, 16, 16 + 14*28 + 20, 2048 + 184, len(archive) - 1):
            changed = bytearray(archive)
            changed[pos] ^= 1
            with self.subTest(pos=pos), self.assertRaises(ValueError):
                levels.rebuild(changed, world, overlays, {}, script)
        with self.assertRaisesRegex(ValueError, "FOG differs"):
            levels.rebuild(archive, world, overlays, {}, bytes([1]) + script[1:])
        with self.assertRaisesRegex(ValueError, "FOG differs"):
            levels.rebuild(archive, world, overlays | {"INIT.OVL": b"oops"}, {}, script)

    def test_dlf_rejects_missing_bnr_and_inherited_module_outside_train(self):
        dlf = bytearray(2048)
        struct.pack_into("<II", dlf, 20, 184, 4)
        dlf[184:188] = b"demo"
        modules = {"OBJ_TEST.BNR": b"code", "OBJ_SCEN.BNR": b"kept"}
        hog = levels.pack(123, list(modules.items()))
        struct.pack_into("<II", dlf, 0x6C, 256, len(hog))
        dlf[256:256 + len(hog)] = hog
        world = SimpleNamespace(bank="TRAIN", extent=4, bnr=[(k, 0, v) for k, v in modules.items()])
        self.assertEqual(levels.rebuild_dlf(dlf, b"demo", world, modules), (dlf, 1, 1))
        with self.assertRaisesRegex(ValueError, "linked module"):
            levels.rebuild_dlf(dlf, b"demo", world, {})
        for changes in ({"OBJ_TEST.BNR": b"code"}, {**modules, "OBJ_SCEN.BNR": b"diff"}):
            with self.assertRaisesRegex(ValueError, "inherited scenery reconstruction"):
                levels.rebuild_dlf(dlf, b"demo", world, changes)
        world.bank = "ARENA1"
        with self.assertRaisesRegex(ValueError, "inherited"):
            levels.rebuild_dlf(dlf, b"demo", world, modules)

    def test_dictionary_has_live_functions_and_no_alias_only_targets(self):
        source = SimpleNamespace(references={"handler": 0x80010000})
        owner = SimpleNamespace(parts={".text": (0x80010000, 64, None)}, path=Path("entry.o"))
        symbol = dict(type=2, size=64, section=1, value=0x80010000)
        sections = [{}, dict(name=".text.entry", flags=6, address=0x80010000, size=64)]
        header = struct.pack("<Ihh", 0x80010000, 1, 255) + bytes(8)

        def verify(data=header, target=symbol, refs=None):
            refs = {0: (2, "handler")} if refs is None else refs
            with patch.object(vm, "_relocations", return_value=refs):
                return vm.table([("handler", 1, 255), ("0", 0, 0)], source, data,
                                {"handler": target}, sections, {"handler": owner})

        self.assertEqual(verify(), {"handler"})
        for bad in ({}, {0: (2, "other")}, {0: (4, "handler")}, {8: (2, "handler")}):
            with self.assertRaisesRegex(ValueError, "relocations"):
                verify(refs=bad)
        for updated in (dict(section=0xFFF1), dict(size=0), dict(type=1), dict(value=0x80010004)):
            with self.assertRaisesRegex(ValueError, "handler"):
                verify(target=symbol | updated)
        for pos in (0, 4, 6, 8):
            data = bytearray(header)
            data[pos] ^= 1
            with self.assertRaises(ValueError):
                verify(data=data)
