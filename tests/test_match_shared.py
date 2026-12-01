import sys
from pathlib import Path
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match_shared import linker_script, source_body


class SourceBodyTests(unittest.TestCase):
    def test_extracts_recursive_function_without_counting_its_call(self):
        source = "int walk(int x) { if (x) return walk(x - 1); return 0; }"
        with patch.object(Path, "read_text", return_value=source):
            self.assertEqual(source_body(Path("fixture.c"), "walk"), source)

    def test_ignores_prototype_and_conditional_call_before_definition(self):
        definition = "int walk(int x) { return x; }"
        source = ("int walk(int);\n"
                  "int caller(void) { if (walk(1)) { return 1; } return 0; }\n"
                  + definition)
        with patch.object(Path, "read_text", return_value=source):
            self.assertEqual(source_body(Path("fixture.c"), "walk"), definition)

    def test_rejects_multiple_definitions(self):
        source = "int walk(int x) { return x; }\nint walk(int x) { return 0; }"
        with patch.object(Path, "read_text", return_value=source):
            with self.assertRaisesRegex(ValueError, "Expected one source definition"):
                source_body(Path("fixture.c"), "walk")


class LinkerSymbolsTests(unittest.TestCase):
    def test_external_callee_is_resolved_without_changing_text_address(self):
        script = linker_script(
            0x8007C30C, "NPCPathDeltaToAction",
            {"GTEMath_VectorNormal": "0x80010B14"},
        )
        self.assertIn("GTEMath_VectorNormal = 0x80010B14;", script)
        self.assertIn(".text 0x8007C30C", script)

    def test_rejects_invalid_or_redefined_symbol_names(self):
        for symbol in ("bad; injected", "", "NPCPathDeltaToAction"):
            with self.subTest(symbol=symbol), self.assertRaises(ValueError):
                linker_script(
                    0x8007C30C, "NPCPathDeltaToAction",
                    {symbol: "0x80010B14"},
                )

    def test_rejects_non_address_values_and_out_of_range_targets(self):
        for value in (0x80010B14, "0x80010B14; injected", "0x80010B15",
                      "0x8000FFFC", "0x80200000"):
            with self.subTest(value=value), self.assertRaises(ValueError):
                linker_script(0x8007C30C, "NPCPathDeltaToAction", {"callee": value})
        with self.assertRaises(ValueError):
            linker_script(0x8007C30C, "NPCPathDeltaToAction", [])


if __name__ == "__main__":
    unittest.main()
