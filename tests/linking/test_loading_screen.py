import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import combined as c
import frame_storage
import loading_screen
import shared_title as shared


def unit(name, addr, size, section=".rodata"):
    return c.Unit(name, Path(name + ".o"), {section: (addr, size, c.digest(bytes(size)))},
                  {name: addr}, {}, 0)


class LoadingTests(unittest.TestCase):
    def test_switch_prefix_once_and_both_copies_required(self):
        base = 0x80108AA0
        loop = unit("MainLoop", base, 80)
        prefix = unit("MainRdataStrings_80108AA0", base, 20)
        tail = unit("MainRdata_80108AB4", base + 20, 4)
        images = [bytes(80)] * 2
        self.assertEqual(shared.physical_sections("MAIN", [loop, prefix, tail], images, base), {".rodata": 80})
        with self.assertRaisesRegex(ValueError, "unverified section"):
            shared.physical_sections("MAIN", [loop, prefix], [images[0], b"x" + bytes(79)], base)
        for other in (unit(prefix.name, base, 21), unit("other", base, 20)):
            with self.assertRaisesRegex(ValueError, "Unexpected overlap"):
                shared.physical_sections("MAIN", [loop, other], images, base)

    def test_state_8_fields_belong_to_init(self):
        text = unit("InitData_0FEF8", 0x80168770, 818, ".data")
        plasma = unit("init_runtime", 0x80169BC0, 1, ".bss")
        for name, owner in (("gLoadingString", text), ("D_80169BC0", plasma)):
            self.assertTrue(shared.allowed("MAIN", "INIT", "MainLoop", name, owner))
            self.assertFalse(shared.allowed("MAIN", "MENU", "MainLoop", name, owner))
            self.assertFalse(shared.allowed("MAIN", "INIT", "SysInit", name, owner))

    def test_loading_checks_cannot_ignore_second_disc(self):
        word = 0x24040008
        original = struct.pack("<I", word)
        for images in ([original], [original, bytes(4)], [original, original[:3]]):
            with self.assertRaisesRegex(ValueError, "evidence mismatch"):
                loading_screen.check(images, {0: (word,)})

    def test_demo_string_requires_word_storage_and_gp_relocation(self):
        display = unit("iSysDisplayWindows", 0x8000F800, 0x1AB00, ".text")
        name = "sf_sys_demo_string_8011F52C"
        addr = display.references[name] = 0x8011F52C
        owner = unit(name, addr, 4, ".bss." + name)
        data = bytearray(0x1AB00)
        for off, word in ((0x1A9D0, 0xAF8408C8), (0x1AA04, 0x8F8408C8), (0x1AA18, 0xAF8208C8),
                          (0x1AA28, 0x8F8408C8), (0x1AA34, 0xAF8208C8), (0x1AAB0, 0x8F8408C8)):
            struct.pack_into("<I", data, off, word)
        with patch.object(frame_storage, "_relocations", return_value={}):
            for size, reason in ((1, "storage"), (4, "GP relocation")):
                owner.parts[".bss." + name] = (addr, size, None)
                with self.assertRaisesRegex(ValueError, reason):
                    frame_storage.verify_small_data({display.name: display}, [data, data], 0x8000F800, owner)
