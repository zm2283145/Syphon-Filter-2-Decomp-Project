import hashlib
import json
import sys
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match_shared import linker_script, source_body, worker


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

    def test_accepts_only_compiler_proven_byte_data_at_unaligned_address(self):
        for size in ("1", "0x1"):
            for value in ("0x80120003", "0x801FFFFF"):
                with self.subTest(size=size, value=value):
                    script = linker_script(
                        0x80010000, "caller", {"byte_flag": value},
                        f".extern byte_flag, {size}\nsb $2,byte_flag\nlbu $3,byte_flag\n")
                    self.assertIn(f"byte_flag = {value};", script)
                    self.assertIn(".text 0x80010000 : SUBALIGN(4)", script)
        self.assertIn("byte_flag = 0x80120003;", linker_script(
            0x80010000, "caller", {"byte_flag": "0x80120003"},
            ".extern byte_flag, 1\nla $2,byte_flag\n"))

    def test_byte_evidence_preserves_name_range_and_code_address_checks(self):
        assembly = ".extern byte_flag, 1\nsb $2,byte_flag\n"
        for value in (None, True, 0x80120003, "0x80120003; injected",
                      "0x8000FFFF", "0x80200000"):
            with self.subTest(value=value), self.assertRaises(ValueError):
                linker_script(0x80010000, "caller", {"byte_flag": value}, assembly)
        for symbol in ("bad; injected", "caller", "", 123):
            with self.subTest(symbol=symbol), self.assertRaises(ValueError):
                linker_script(0x80010000, "caller", {symbol: "0x80120003"}, assembly)
        for address in (True, "0x80010000", 0x80010001, 0x8000FFFC, 0x80200000):
            with self.subTest(address=address), self.assertRaises(ValueError):
                linker_script(address, "caller", {"byte_flag": "0x80120003"}, assembly)

    def test_unknown_wider_and_direct_code_uses_stay_word_aligned(self):
        for assembly in ("", ".extern byte_flag\n", ".extern byte_flag, 0\n",
                         ".extern byte_flag, 2\n", ".extern byte_flag, 4\n",
                         ".extern byte_flag, 16\n",
                         ".extern byte_flag, 1\n.extern byte_flag, 4\n",
                         ".extern byte_flag, 1\nj byte_flag\n",
                         ".extern byte_flag, 1\njal byte_flag\n",
                         ".extern byte_flag, 1\njal byte_flag+1\n",
                         ".extern other_byte, 1\nla $2,byte_flag\n"):
            with self.subTest(assembly=assembly), self.assertRaises(ValueError):
                linker_script(0x80010000, "caller", {"byte_flag": "0x80120003"}, assembly)

    def test_reserved_gp_stays_word_aligned_despite_byte_declaration(self):
        for assembly in (".extern _gp, 1\n", ".extern _gp, 1\nla $2,_gp\n",
                         ".extern _gp, 0x1\nlb $2,_gp\n"):
            with self.subTest(assembly=assembly), self.assertRaisesRegex(
                    ValueError, "Invalid external PS1 address: _gp"):
                linker_script(0x80010000, "caller", {"_gp": "0x80120003"}, assembly)
        self.assertIn("_gp = 0x80120000;", linker_script(
            0x80010000, "caller", {"_gp": "0x80120000"}, ".extern _gp, 1\n"))

    def test_byte_data_wider_accesses_need_effective_alignment_and_range(self):
        for instruction in ("lw $2,byte_flag", "sw $2,byte_flag",
                            "lh $2,byte_flag", "lhu $2,byte_flag", "sh $2,byte_flag",
                            "lwc2 $2,byte_flag", "swc2 $2,byte_flag",
                            "lw $2,byte_flag+2", "lw $2,byte_flag+(1)",
                            "lbu $2,byte_flag+0xE0000"):
            with self.subTest(instruction=instruction), self.assertRaises(ValueError):
                linker_script(
                    0x80010000, "caller", {"byte_flag": "0x80120003"},
                    ".extern byte_flag, 1\n" + instruction + "\n")
        for instruction in ("lw $2,byte_flag+1", "lh $2,byte_flag+1",
                            "lwc2 $2,byte_flag+1", "lwl $2,byte_flag", "lwr $2,byte_flag"):
            with self.subTest(instruction=instruction):
                linker_script(
                    0x80010000, "caller", {"byte_flag": "0x80120003"},
                    ".extern byte_flag, 1\n" + instruction + "\n")

    def test_worker_validates_compiler_metadata_before_assembling_and_linking(self):
        self.run_byte_worker()

    def test_byte_metadata_does_not_bypass_exact_linked_entry(self):
        with self.assertRaisesRegex(ValueError, "Linked function moved"):
            self.run_byte_worker(linked_address=0x80010004)

    def run_byte_worker(self, linked_address=0x80010000):
        repository = Path(__file__).resolve().parents[1]
        code = bytes(4)
        with tempfile.TemporaryDirectory(dir=repository) as folder:
            root = Path(folder)
            source = root / "fixture.c"
            source.write_text("void caller(void) { byte_flag = 0; }\n")
            manifest = root / "byte_test.json"
            manifest.write_text(json.dumps({
                "version": "test", "target_executable_sha256": "0" * 64,
                "functions": [{
                    "name": "caller", "address": "0x80010000", "size": 4,
                    "target_sha256": hashlib.sha256(code).hexdigest(),
                    "source_path": "fixture.c", "linker_symbols": {"byte_flag": "0x80120003"},
                }],
            }))
            directory = root / "local" / "build" / "byte_test" / "caller"

            def run(args, **kwargs):
                if args[0].endswith("/cc1"):
                    (directory / "function.s").write_text(".extern byte_flag, 1\nsb $0,byte_flag\n")
                if args[0] in ("python3", "mipsel-linux-gnu-ld"):
                    self.assertIn("byte_flag = 0x80120003;",
                                  (directory / "function.ld").read_text())

            elf = {"symbols": [{"name": "caller", "type": 2, "value": linked_address}]}
            with patch("match_shared.ROOT", root), \
                    patch("match_shared.subprocess.run", side_effect=run) as checked, \
                    patch("match_shared.read_elf", return_value=elf), \
                    patch("match_shared.function_bytes", return_value=code), \
                    patch("match_shared.write_text_elf"):
                worker(root / "unused.exe", verify_only=True, manifest=manifest)
                self.assertEqual(checked.call_count, 4)
            report = json.loads((directory.parent / "build.json").read_text())
            self.assertTrue(report["functions"][0]["exact"])


if __name__ == "__main__":
    unittest.main()
