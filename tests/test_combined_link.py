import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined


def unit(name, address, refs, section=".text"):
    return combined.Unit(name, Path(name + ".o"), {section: (address, 4, "")},
                         {name: address}, refs, 0)


class CombinedLinkTests(unittest.TestCase):
    def test_dependency_closure_preserves_cycles_but_not_external_addresses(self):
        units = [unit("a", 4, {"b": 8}), unit("b", 8, {"alias_a": 4}),
                 unit("c", 12, {"missing": 20}), unit("d", 16, {"c": 12})]
        owners, _, conflicts, aliases, missing = combined.resolve(units)
        self.assertEqual(aliases, {"alias_a": "a"})
        self.assertEqual(missing, {"missing": 20})
        self.assertEqual(combined.select_group(units, owners, conflicts, aliases, missing), units[:2])

    def test_conflicting_bindings_do_not_silently_pick_one_definition(self):
        units = [unit("a", 4, {"same": 12}), unit("b", 8, {"same": 16}), unit("same", 12, {})]
        owners, _, conflicts, aliases, missing = combined.resolve(units)
        self.assertEqual(conflicts, {"same": [12, 16]})
        self.assertEqual(combined.select_group(units, owners, conflicts, aliases, missing), units[2:])

    def test_overlapping_table_is_not_counted_twice_or_left_as_dependency(self):
        code = unit("switch", 4, {})
        code.parts[".rodata"] = (16, 4, "")
        mirror = unit("table", 16, {}, ".rodata")
        caller = unit("caller", 12, {"table": 16})
        units = [code, mirror, caller]
        owners, _, conflicts, aliases, missing = combined.resolve(units)
        self.assertEqual(combined.select_group(units, owners, conflicts, aliases, missing), [code])

    def test_requires_second_disc_and_rejects_unresolved_output_relocations(self):
        data = b"test"
        section = dict(name=".data.u1", address=100, size=4, type=1, flags=3, data=data)
        expected = {section["name"]: ("sample", (100, 4, combined.digest(data)))}
        elf = {"type": 2, "sections": [section]}
        with patch.object(combined, "read_elf", return_value=elf):
            self.assertEqual(combined.check_link(None, expected, [data, data], 100), {".data": 4})
            for images in ([data], [data, b"diff"]):
                with self.assertRaises(ValueError):
                    combined.check_link(None, expected, images, 100)
            elf["sections"].append(dict(type=9, size=8))
            with self.assertRaisesRegex(ValueError, "relocations"):
                combined.check_link(None, expected, [data, data], 100)
