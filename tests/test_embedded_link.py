import sys
import struct
from tempfile import TemporaryDirectory
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined
import completion
import embedded


class EmbeddedLinkTests(unittest.TestCase):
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


if __name__ == "__main__":
    unittest.main()
