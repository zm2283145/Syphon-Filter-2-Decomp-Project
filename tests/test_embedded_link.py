import sys
import struct
from tempfile import TemporaryDirectory
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined
import completion
import efx_banks
import embedded
import mission_storage


class EmbeddedLinkTests(unittest.TestCase):
    def test_arena_main_references_require_both_consumers(self):
        scope = {"file": "MISSION/ARENA1.OVL"}
        rows = [dict(name=name, target_file=scope["file"])
                for name in ("MultiPlayerDamageRadius", "MultiPlayerDoDeath")]
        with patch.object(embedded, "mission_scopes", return_value=[scope]), \
                patch.object(embedded, "read_module"), \
                patch.object(combined, "config", return_value={"functions": rows}):
            for absent in range(2):
                rows[absent]["target_file"] = "MISSION/OTHER.OVL"
                with self.assertRaisesRegex(ValueError, "Incomplete ARENA1"):
                    embedded.arena_main_references(None, 0, 0)
                rows[absent]["target_file"] = scope["file"]

    def test_parachute_lists_require_both_transfer_directions(self):
        scope = {"file": "BNR/OBJ_PARA.BNR"}
        rows = [dict(name="OBJ_PARA_" + code, target_file=scope["file"])
                for code in ("01BC", "01D4", "1B74", "1F8C")]
        with patch.object(embedded, "mission_scopes", return_value=[scope]), \
                patch.object(embedded, "read_module"), \
                patch.object(combined, "config", return_value={"functions": rows}):
            for absent in range(4):
                rows[absent]["target_file"] = "BNR/OTHER.BNR"
                with self.assertRaisesRegex(ValueError, "Incomplete OBJ_PARA"):
                    embedded.para_list_references(None)
                rows[absent]["target_file"] = scope["file"]

    def test_module_requires_every_listed_archive_placement(self):
        image = b"demo"
        row = dict(file="MISSION/EXAMPLE.OVL", input="first", file_size=4,
                   file_sha256=combined.digest(image), instances=[{"input": "first"}, {"input": "second"}])
        with patch.object(Path, "read_bytes", side_effect=[image, image]):
            self.assertEqual(embedded.read_module(row).images, (image, image))
        with patch.object(Path, "read_bytes", side_effect=[image, b"fail"]):
            with self.assertRaisesRegex(ValueError, "wrong retail archive payload"):
                embedded.read_module(row)
        row["instances"][1]["input"] = "first"
        with self.assertRaisesRegex(ValueError, "instance inventory"):
            embedded.read_module(row)

    def test_complete_credit_is_bound_to_module_and_entire_allocation(self):
        image, base = b"headcode", embedded.BNR_BASE
        filename = "BNR/EXAMPLE.BNR"
        plan = dict(file=filename, name="local", file_offset=4, size=3, allocation_size=4,
                    kind="code", target_sha256=combined.digest(b"code"), recovered=True)
        other = dict(plan, file="BNR/OTHER.BNR", name="other")
        audit = dict(file=filename, image_base=base, closed_objects=["local"], support_objects=["import"],
                     objects_by_name={
                         "local": {"parts": {".text": (base + 4, 4, plan["target_sha256"])}},
                         "import": {"parts": {".data": (base, 4, combined.digest(b"head"))}}})
        imported = dict(plan, name="import", file_offset=0, size=4, allocation_size=4, kind="data",
                        target_sha256=combined.digest(b"head"))
        with patch.object(completion, "expected_overlay_units", return_value=[plan, other, imported]):
            self.assertEqual(completion.linked_units(audit, image, {}), {"local"})
            audit["objects_by_name"]["local"]["parts"][".text"] = (base + 4, 3, plan["target_sha256"])
            self.assertEqual(completion.linked_units(audit, image, {}), set())

    def test_verified_section_sources_do_not_credit_imports(self):
        scope, dependency = b"code", b"view"
        expected = {".text.local": ("local", (100, 4, combined.digest(scope))),
                    ".text.support": ("support", (10, 4, combined.digest(dependency)))}
        elf = {"type": 2, "sections": [
            dict(name=key, address=values[0], size=4, type=1, flags=6, data=data)
            for (key, (_, values)), data in zip(expected.items(), (scope, dependency))]}
        sources = {"local": ((scope,), 100, None, True),
                   "support": ((dependency, dependency), 10, None, False)}
        with patch.object(combined, "read_elf", return_value=elf):
            self.assertEqual(combined.verify_sections(None, expected, sources.__getitem__), {".text": 4})
            sources["support"] = ((dependency, b"fail"), 10, None, False)
            with self.assertRaisesRegex(ValueError, "support"):
                combined.verify_sections(None, expected, sources.__getitem__)

    def test_pic_call_requires_a_bnr_bal_to_a_local_destination(self):
        base = embedded.BNR_BASE
        caller = {"name": "caller", "address": hex(base), "size": 4,
                  "target_sha256": "unused", "linker_symbols": {"callee": hex(base + 8)}}
        text = {"name": ".text", "type": 1, "flags": 6, "size": 4,
                "data": struct.pack("<I", 0x0411FFFF)}
        elf = {"type": 1, "sections": [{"name": "", "size": 0, "type": 0}, text,
                                      {"name": ".rel.text", "type": 9, "size": 8, "flags": 0,
                                       "data": struct.pack("<II", 0, (1 << 8) | 10)}],
               "symbols": [{"name": "caller", "section": 1, "binding": 1, "size": 4, "value": 0},
                           {"name": "callee", "section": 0, "binding": 1}]}
        with TemporaryDirectory() as tmp, patch.object(combined, "read_elf", return_value=elf), \
                patch.object(combined, "trim_fill"):
            source, out = Path(tmp, "input.o"), Path(tmp, "out.o")
            source.write_bytes(b"fixture")
            args = (caller, source, {".text": caller}, out, base)
            unit = combined.prepare(*args, pic_size=12)
            self.assertEqual(unit.references, {"callee": base + 8})
            with self.assertRaisesRegex(ValueError, "unsupported MIPS relocation"):
                combined.prepare(*args)
            for word, span in [(0x0411FFFF, 8), (0x0C000000, 12)]:
                text["data"] = struct.pack("<I", word)
                with self.assertRaisesRegex(ValueError, "same-module BNR BAL"):
                    combined.prepare(*args, pic_size=span)

    def test_para_vector_requires_s7_and_one_relocation_without_addend(self):
        base, field = embedded.BNR_BASE, "OBJ_PARA_D_2A88"
        root = combined.Unit("OBJ_PARA_20F4", None, {".text": (base + 0x20F4, 172, "")},
                             {}, {field: base + 0x2A88}, 0)
        text = bytearray(172)
        struct.pack_into("<I", text, 0x1C, 0x24A50000)
        rel = {"name": ".rel.text", "data": struct.pack("<II", 0x1C, 0x107)}
        elf = {"sections": [rel, {"name": ".text", "data": text}], "symbols": [{}, {"name": field}]}
        image = bytearray(0x20F4 + 172)
        struct.pack_into("<9I", image, 0x210C, 0x02E02821, 0x24A52A88, 0x8CA20000, 0x8CA30004,
                         0x8CA40008, 0xAFA20010, 0xAFA30014, 0xAFA40018, 0x8CA2000C)
        retail = embedded.Retail((bytes(image), image), base)
        with patch.object(combined, "read_elf", return_value=elf):
            embedded.verify_para_vector(root, retail)
            for buf, offset in ((image, 0x210C), (image, 0x2110), (image, 0x212C), (text, 0x1C)):
                buf[offset] ^= 1
                with self.assertRaisesRegex(ValueError, "PARA vector"):
                    embedded.verify_para_vector(root, retail)
                buf[offset] ^= 1
            rel["data"] = b""
            with self.assertRaisesRegex(ValueError, "PARA vector relocation"):
                embedded.verify_para_vector(root, retail)

    def test_separate_link_requires_new_root_and_compatible_dependency(self):
        base = embedded.BNR_BASE
        report = dict(file="BNR/OBJ_RAIN.BNR", gp=base, closed_objects=["OBJ_RAIN_0394"])
        root = combined.Unit("OBJ_RAIN_0394", None, {".text": (base + 0x394, 64, "")},
                             {}, {"ParticleGroupFree": 0x8006CE1C}, 0)
        args = (None, report, [root], {}, {}, {}, embedded.Retail((bytes(1024),), base))
        with self.assertRaisesRegex(ValueError, "primary GP coverage"):
            embedded.separate_link(*args)
        report["closed_objects"].clear()
        with self.assertRaisesRegex(ValueError, "incomplete separate link"):
            embedded.separate_link(*args)
        report.update(file="BNR/OBJ_PARA.BNR", gp=combined.GP)
        with self.assertRaisesRegex(ValueError, "primary GP coverage"):
            embedded.separate_link(*args)

    def test_gp_domains_do_not_cross_in_the_same_elf(self):
        base = embedded.BNR_BASE
        main_address = 0x80010000
        provider = combined.Unit("callee", None, {".text": (main_address, 4, "")},
                                 {"callee": main_address}, {}, 0)
        game_unit = combined.Unit("game", None, {".text": (base, 4, "")},
                                  {"game": base}, {"callee": main_address}, 0)
        bnr_unit = combined.Unit("bnr", None, {".text": (base + 4, 4, "")},
                                 {"bnr": base + 4}, {}, 0)
        args = ([game_unit, bnr_unit], {"bnr": base},
                {"callee": (provider, None)}, {"callee": True}, base, 8)
        roots, selected, *_ = embedded.compatible_group(*args, combined.GP)
        self.assertEqual(roots, [game_unit])
        self.assertEqual(selected, [game_unit, provider])
        roots, selected, *_ = embedded.compatible_group(*args, base)
        self.assertEqual(roots, [bnr_unit])
        self.assertEqual(selected, [bnr_unit])

    def test_mission_storage_view_must_stay_inside_its_owner_and_match_relocations(self):
        filename, base = "MISSION/EXAMPLE.OVL", 0x8014B950
        owner_words = (0x3C018015, 0xAC20B960)
        view_words = (0x3C018015, 0xAC20B964)
        image = struct.pack("<IIII", *owner_words, *view_words) + bytes(8)
        unit = combined.Unit("setup", None, {".text": (base, 16, "")},
                             {}, {"owner": base + 16, "view": base + 20}, 0)
        accesses = (mission_storage.Access("setup", "owner", 0, owner_words),
                    mission_storage.Access("setup", "view", 8, view_words))
        elf = {"sections": [{"name": ".rel.text", "data": struct.pack("<IIIIIIII",
                0, (1 << 8) | 5, 4, (1 << 8) | 6, 8, (2 << 8) | 5, 12, (2 << 8) | 6)}],
               "symbols": [{}, {"name": "owner"}, {"name": "view"}]}
        layout = {filename: ("EXAMPLE", {"owner": (16, 8)}, accesses)}
        views = {"view": ("owner", 4, 4)}
        with patch.object(mission_storage, "LAYOUTS", layout), \
                patch.object(mission_storage, "VIEWS", {filename: views}), \
                patch.object(combined, "read_elf", return_value=elf):
            self.assertEqual(mission_storage.verify(filename, (image,), base, [unit])[1],
                             {"owner": (base + 16, 8)})
            views["view"] = ("owner", 5, 3)
            with self.assertRaisesRegex(ValueError, "storage reference leaves its owner"):
                mission_storage.verify(filename, (image,), base, [unit])
            views["view"] = ("owner", 5, 4)
            with self.assertRaisesRegex(ValueError, "view leaves its storage owner"):
                mission_storage.verify(filename, (image,), base, [unit])

    def test_efx_fog_requires_embedded_mission_and_placed_variant(self):
        bank = efx_banks.BANKS[0]
        fog = bytearray(6144)
        dlf = memoryview(fog)[4096:]
        struct.pack_into("<I", dlf, 0, 0x200)
        struct.pack_into("<I4xII", dlf, 0x0C, 0x100, 0xB8, 0x40)
        world = dlf[0x100:0x200]
        struct.pack_into("<I4xII", world, 0, 0x00990318, 1, 1)
        struct.pack_into("<III", world, 0x1C, 0x30, 0x44, 0x90)
        struct.pack_into("<H", world, 0x30, 79)
        entries = {b"LABS1.OVL": (1, 1), b"DLF.RFF": (2, 1)}
        with patch.object(efx_banks, "fog_entry", side_effect=lambda _, name: entries[name]):
            self.assertEqual(efx_banks.verify_fog(bank, fog), 1)
            struct.pack_into("<H", world, 0x30, 78)
            with self.assertRaisesRegex(ValueError, "no placed class-79 object"):
                efx_banks.verify_fog(bank, fog)
            dlf[0xB8] = 1
            with self.assertRaisesRegex(ValueError, "differs from the FOG member"):
                efx_banks.verify_fog(bank, fog)


if __name__ == "__main__":
    unittest.main()
