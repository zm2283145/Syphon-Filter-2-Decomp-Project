import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match_shared import linker_script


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
