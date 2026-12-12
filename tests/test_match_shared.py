import hashlib
import json
import os
import sys
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match_shared import validate_overlay_absolute_symbols, alignment_pad_ok, text_overrun, compile_function, linker_script, rdata_address, rdata_matches, source_body, worker
from overlay_progress import (CONFIG_PATH, expected_overlay_units, mission_function_scope,
                              mission_functions, validate_mission_functions)


def mission_fixture():
    raw = bytes(16)
    overlay = {
        "id": "FIXTURE", "file": "MISSION/FIXTURE.OVL",
        "input": "analysis/mission_overlays/FIXTURE.OVL",
        "file_size": len(raw), "file_sha256": hashlib.sha256(raw).hexdigest(),
        "code": {"start": "0x4", "end": "0xC",
                 "sha256": hashlib.sha256(raw[4:12]).hexdigest()},
        "data": {"start": "0x0", "end": "0x4",
                 "sha256": hashlib.sha256(raw[:4]).hexdigest()},
    }
    function = {
        "name": "caller", "scope": "mission_overlay", "address": "0x80010000",
        "size": 4, "target_sha256": hashlib.sha256(raw[4:8]).hexdigest(),
        "source_path": "fixture.c", "target_file": overlay["file"],
        "target_file_offset": "0x4", "target_file_sha256": overlay["file_sha256"],
        "address_role": "nominal_link_anchor_only",
    }
    return overlay, function, raw


class AbsoluteSymbolTests(unittest.TestCase):
    ASM = "\tlui\t$6,%hi(_SN_OVL_tcache_size)\n\taddiu\t$6,$6,%lo(_SN_OVL_tcache_size)\n"

    def test_absolute_symbol_is_assigned_when_only_materialised(self):
        script = linker_script(0x8002B2A0, "f", {}, self.ASM,
                               absolute_symbols={"_SN_OVL_tcache_size": "0x00009800"})
        self.assertIn("_SN_OVL_tcache_size = 0x00009800;", script)

    def test_absolute_symbol_rejects_addresses_memory_use_and_clashes(self):
        with self.assertRaises(ValueError):
            linker_script(0x8002B2A0, "f", {}, self.ASM,
                          absolute_symbols={"_SN_OVL_tcache_size": "0x80009800"})
        with self.assertRaises(ValueError):
            linker_script(0x8002B2A0, "f", {}, "\tlw\t$2,_SN_OVL_tcache_size\n",
                          absolute_symbols={"_SN_OVL_tcache_size": "0x00009800"})
        with self.assertRaises(ValueError):
            linker_script(0x8002B2A0, "f", {"x": "0x80010000"}, self.ASM,
                          absolute_symbols={"x": "0x00009800"})


class OverlayAbsoluteSymbolTests(unittest.TestCase):
    def row(self, value="0x00011B90", evidence="lui/addiu constant materialised and shifted, retail INIT.OVL 0x4720"):
        row = {"name": "ClearHeapBelow", "absolute_symbols": {"D_00011B90": value}}
        if evidence is not None:
            row["absolute_symbol_evidence"] = {"D_00011B90": evidence}
        return row

    def test_accepts_an_evidenced_link_constant(self):
        validate_overlay_absolute_symbols(self.row())

    def test_rejects_missing_or_short_evidence(self):
        for row in (self.row(evidence=None), self.row(evidence="size")):
            with self.assertRaises(ValueError):
                validate_overlay_absolute_symbols(row)
        row = self.row()
        row["absolute_symbol_evidence"] = {"other": "x" * 20}
        with self.assertRaises(ValueError):
            validate_overlay_absolute_symbols(row)

    def test_rejects_addresses_zero_and_unaligned_values(self):
        for value in ("0x80011B90", "0x00200000", "0x00000000", "0x00011B92", "11B90"):
            with self.assertRaises(ValueError):
                validate_overlay_absolute_symbols(self.row(value=value))


class JumpTableTests(unittest.TestCase):
    def test_rdata_is_placed_at_its_retail_address_only_when_configured(self):
        self.assertNotIn(".rdata", linker_script(0x8002D4FC, "f", {}))
        script = linker_script(0x8002D4FC, "f", {}, rdata_address=0x80109164)
        self.assertIn(".rdata 0x80109164 : SUBALIGN(4) { *(.rdata) *(.rodata) }", script)
        for bad in (0x80109166, 0x7FFFFFFC, 0x80200000):
            with self.assertRaises(ValueError):
                linker_script(0x8002D4FC, "f", {}, rdata_address=bad)

    def test_rdata_accepts_only_trailing_zero_section_padding(self):
        table = bytes(range(1, 61))
        digest = hashlib.sha256(table).hexdigest()
        self.assertEqual(rdata_matches(table, digest), table)
        self.assertEqual(rdata_matches(table + bytes(4), digest), table)
        self.assertEqual(rdata_matches(table + bytes(12), digest), table)
        self.assertIsNone(rdata_matches(table + bytes(16), digest))
        self.assertIsNone(rdata_matches(table + b"\0\0\0\1", digest))
        self.assertIsNone(rdata_matches(table[:-4], digest))
        self.assertIsNone(rdata_matches(b"", digest))

    def test_rdata_address_requires_a_table_fingerprint(self):
        row = {"name": "f", "rdata_address": "0x80109164"}
        with self.assertRaises(ValueError):
            rdata_address(row)
        row["rdata_sha256"] = "0" * 64
        self.assertEqual(rdata_address(row), 0x80109164)
        self.assertIsNone(rdata_address({"name": "g"}))


class MissionScopeTests(unittest.TestCase):
    def test_mission_ledger_must_bind_the_configured_main_image(self):
        config = json.loads(CONFIG_PATH.read_text())
        manifest = {key: config[key] for key in ("version", "target_executable_sha256")}
        manifest["functions"] = []
        with patch("overlay_progress.MISSION_FUNCTIONS") as path:
            path.read_text.return_value = json.dumps(manifest)
            self.assertEqual(mission_functions(), [])
            for changes in ({"version": "another image"},
                            {"target_executable_sha256": "0" * 64}):
                path.read_text.return_value = json.dumps(dict(manifest, **changes))
                with self.subTest(changes=changes), self.assertRaisesRegex(
                        ValueError, "configured retail EXE"):
                    mission_functions()

    def test_requires_full_module_identity_and_reviewed_aligned_code(self):
        overlay, function, _ = mission_fixture()
        with patch("overlay_progress.mission_scopes", return_value=(overlay,)):
            self.assertEqual(mission_function_scope(function), overlay)
            for changes in (
                    {"scope": "title_overlay"}, {"target_file": "MISSION/OTHER.OVL"},
                    {"target_file_sha256": "0" * 64}, {"target_file_offset": "0x0"},
                    {"target_file_offset": "0x6"}, {"target_file_offset": "0xC"},
                    {"size": 12}, {"size": -4}, {"size": True}, {"size": 2},
                    {"target_sha256": "unverified"}, {"address_role": ""}):
                with self.subTest(changes=changes), self.assertRaises(ValueError):
                    mission_function_scope(dict(function, **changes))

    def test_separates_modules_at_same_link_address_but_rejects_same_module_overlap(self):
        overlay, first, _ = mission_fixture()
        other = dict(overlay, id="OTHER", file="MISSION/OTHER.OVL")
        second = dict(first, name="other", target_file=other["file"])
        with patch("overlay_progress.mission_scopes", return_value=(overlay, other)):
            validate_mission_functions([first, second])
            with self.assertRaisesRegex(ValueError, "Duplicate mission"):
                validate_mission_functions([first, dict(second, name=first["name"])])
            with self.assertRaisesRegex(ValueError, "Overlapping mission"):
                validate_mission_functions([first, dict(second, target_file=first["target_file"])])

    def test_disjoint_code_scope_admits_only_wholly_contained_functions(self):
        overlay, function, _ = mission_fixture()
        overlay["file_size"] = 32
        overlay["additional_code"] = [dict(overlay["code"], start="0x14", end="0x20")]
        second = dict(function, name="second", target_file_offset="0x18")
        with patch("overlay_progress.mission_scopes", return_value=(overlay,)), \
                patch("overlay_progress.overlay_data_units", return_value=[]), \
                patch("overlay_progress.mission_functions", return_value=[second]):
            self.assertEqual(mission_function_scope(second), overlay)
            for start, size in (("0xc", 4), ("0x8", 16), ("0x1c", 8)):
                with self.subTest(start=start, size=size), self.assertRaises(ValueError):
                    mission_function_scope(dict(second, target_file_offset=start, size=size))
            code = [row for row in expected_overlay_units() if row["file"] == overlay["file"]
                    and row["kind"] == "code"]
            self.assertEqual([(row["file_offset"], row["size"], row["recovered"]) for row in code],
                             [(4, 8, False), (20, 4, False), (24, 4, True), (28, 4, False)])
            overlay["additional_code"][0]["start"] = "0x8"
            with self.assertRaisesRegex(ValueError, "Invalid mission code interval"):
                mission_function_scope(function)

    def test_report_partitions_once_per_module_without_crediting_gaps_or_ids(self):
        overlay, function, _ = mission_fixture()
        with patch("overlay_progress.mission_scopes", return_value=(overlay,)), \
                patch("overlay_progress.overlay_data_units", return_value=[]), \
                patch("overlay_progress.mission_functions", return_value=[function]):
            units = [row for row in expected_overlay_units() if row["file"] == overlay["file"]]
        self.assertEqual([(row["file_offset"], row["size"], row["recovered"])
                          for row in units], [(4, 4, True), (8, 4, False), (0, 4, False)])
        self.assertEqual(sum(row["size"] for row in units if row["kind"] == "code"), 8)
        self.assertEqual(units[0]["manifest"], "mission_overlay_functions")
        with patch("overlay_progress.mission_scopes", return_value=(overlay,)), \
                patch("overlay_progress.overlay_data_units", return_value=[]), \
                patch("overlay_progress.mission_functions", return_value=[]):
            units = [row for row in expected_overlay_units() if row["file"] == overlay["file"]]
        self.assertEqual(units[0]["name"], "UnrecoveredMission_FIXTURE_Code")
        self.assertEqual(units[0]["target_sha256"], overlay["code"]["sha256"])
        self.assertFalse(any(row["recovered"] for row in units))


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


class CompilerExtraFlagsTests(unittest.TestCase):
    def test_extra_flags_reach_the_selected_compiler_without_changing_defaults(self):
        with tempfile.TemporaryDirectory() as directory, \
                patch("match_shared.ROOT", Path(directory)), \
                patch("match_shared.subprocess.run") as run:
            root = Path(directory)
            paths = {suffix: root / ("function." + suffix) for suffix in ("i", "s", "ld", "o", "elf")}
            paths["s"].write_text("jr $31\nnop\n")
            row = {"name": "caller", "source_path": "fixture.c", "compiler": "gcc-2.8.1-psx"}
            compile_function(row, paths["i"], paths["s"], paths["ld"], paths["o"],
                             paths["elf"], 0x80010000, "caller")
            default = run.call_args_list[0].args[0]
            run.reset_mock()
            row["compiler_extra_flags"] = ["-fno-schedule-insns2"]
            compile_function(row, paths["i"], paths["s"], paths["ld"], paths["o"],
                             paths["elf"], 0x80010000, "caller")
            configured = run.call_args_list[0].args[0]
            self.assertIn("-fno-schedule-insns2", configured)
            self.assertEqual([arg for arg in configured if arg != "-fno-schedule-insns2"], default)

    def test_changing_compiler_flags_misses_cache_but_restoring_them_reuses_it(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for relative in ("tools/match_shared.py", "tools/maspsx_adapter.py",
                             "config/matching_toolchain.json"):
                path = root / relative
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text("fixture")
            (root / "fixture.c").write_text("int caller(void) { return 0; }\n")
            manifest = root / "config" / "fixture.json"
            row = {"name": "caller", "source_path": "fixture.c", "address": "0x80010000",
                   "size": 4, "target_sha256": hashlib.sha256(bytes(4)).hexdigest()}

            def preprocess(command, **kwargs):
                (root / command[-1]).write_text("int caller(void) { return 0; }\n")

            def compile_stub(function, pp, assembly, linker, obj, elf, address, name):
                for path in (assembly, linker, obj, elf):
                    path.write_bytes(b"fixture")

            with patch("match_shared.ROOT", root), \
                    patch.dict(os.environ, {"SF_MATCH_CACHE": "1", "SF_MATCH_JOBS": "1"}), \
                    patch("match_shared.subprocess.run", side_effect=preprocess), \
                    patch("match_shared.compile_function", side_effect=compile_stub) as compile_mock, \
                    patch("match_shared.read_elf", return_value={"symbols": [
                        {"name": "caller", "type": 2, "value": 0x80010000}]}), \
                    patch("match_shared.function_bytes", return_value=bytes(4)), \
                    patch("match_shared.write_text_elf"), patch("builtins.print"):
                for flags in (None, ["-fno-schedule-insns2"], None):
                    configured = dict(row)
                    if flags is not None:
                        configured["compiler_extra_flags"] = flags
                    manifest.write_text(json.dumps({
                        "version": "fixture", "target_executable_sha256": "unused",
                        "functions": [configured]}))
                    worker(root / "unused.exe", verify_only=True, manifest=manifest)
                self.assertEqual(compile_mock.call_count, 2)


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
                         ".extern _gp, 0x1\nlb $2,_gp\n", ".extern _gp, 2\nsh $0,_gp\n"):
            for value in ("0x80120002", "0x80120003"):
                with self.subTest(assembly=assembly, value=value), self.assertRaisesRegex(
                        ValueError, "Invalid external PS1 address: _gp"):
                    linker_script(0x80010000, "caller", {"_gp": value}, assembly)
        self.assertIn("_gp = 0x80120000;", linker_script(
            0x80010000, "caller", {"_gp": "0x80120000"}, ".extern _gp, 1\n"))

    def test_accepts_naturally_aligned_two_byte_objects_with_halfword_access(self):
        for size in ("2", "0x2"):
            for value in ("0x80120002", "0x801FFFFE"):
                for opcode in ("lh", "lhu", "sh"):
                    with self.subTest(size=size, value=value, opcode=opcode):
                        self.assertIn(f"halfword_count = {value};", linker_script(
                            0x80010000, "caller", {"halfword_count": value},
                            f".extern halfword_count, {size}\n{opcode} $2,halfword_count\n"))
        linker_script(
            0x80010000, "caller", {"halfword_count": "0x80120002"},
            ".extern halfword_count, 2\n.extern halfword_count, 0x2\nsh $0,halfword_count+0\n")

    def test_halfword_evidence_requires_size_and_base_access_not_address_only(self):
        for assembly in (
                "", "sh $0,halfword_count\n", ".extern halfword_count\nsh $0,halfword_count\n",
                ".extern halfword_count, 4\nsh $0,halfword_count\n",
                ".extern halfword_count, 2\n", ".extern halfword_count, 2\nla $2,halfword_count\n",
                ".extern halfword_count, 2\nlbu $2,halfword_count\n",
                ".extern halfword_count, 2\nsh $0,halfword_count+2\n",
                ".extern halfword_count, 2\n.extern halfword_count, 1\nsh $0,halfword_count\n",
                ".extern halfword_count, 2\n.extern halfword_count, 4\nsh $0,halfword_count\n",
                ".extern other_halfword, 2\nsh $0,halfword_count\n"):
            with self.subTest(assembly=assembly), self.assertRaises(ValueError):
                linker_script(0x80010000, "caller", {"halfword_count": "0x80120002"}, assembly)
        with self.assertRaises(ValueError):
            linker_script(
                0x80010000, "caller", {"halfword_count": "0x80120003"},
                ".extern halfword_count, 2\nsh $0,halfword_count\n")

    def test_halfword_access_preserves_wider_code_expression_and_range_guards(self):
        prefix = ".extern halfword_count, 2\nsh $0,halfword_count\n"
        for instruction in (
                "lh $2,halfword_count+1", "lw $2,halfword_count", "sw $2,halfword_count",
                *(f"{op}{cop} $2,halfword_count" for op in ("lwc", "swc") for cop in range(4)),
                "j halfword_count", "jal halfword_count", "jal halfword_count+2",
                "lh $2,halfword_count+(2)", "lbu $2,halfword_count+0xE0000"):
            with self.subTest(instruction=instruction), self.assertRaises(ValueError):
                linker_script(
                    0x80010000, "caller", {"halfword_count": "0x80120002"},
                    prefix + instruction + "\n")
        for instruction in ("lw $2,halfword_count+2", "lwc2 $2,halfword_count+2",
                            "lh $2,halfword_count+2", "la $2,halfword_count"):
            with self.subTest(instruction=instruction):
                linker_script(
                    0x80010000, "caller", {"halfword_count": "0x80120002"},
                    prefix + instruction + "\n")
        for value, offset in (("0x80010002", "-4"), ("0x801FFFFE", "+2")):
            with self.subTest(value=value), self.assertRaises(ValueError):
                linker_script(
                    0x80010000, "caller", {"halfword_count": value},
                    prefix + f"lbu $2,halfword_count{offset}\n")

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

    def test_worker_uses_halfword_compiler_evidence_without_bypassing_exact_entry(self):
        self.run_byte_worker(symbol="halfword_count", value="0x80120002", size=2)
        with self.assertRaisesRegex(ValueError, "Linked function moved"):
            self.run_byte_worker(
                linked_address=0x80010004, symbol="halfword_count", value="0x80120002", size=2)

    def test_worker_binds_actual_mission_bytes_and_preserves_exact_entry_guard(self):
        self.run_byte_worker(mission=True, verify_only=False)
        self.run_byte_worker(mission=True, verify_only=True)
        with self.assertRaisesRegex(ValueError, "Linked function moved"):
            self.run_byte_worker(mission=True, verify_only=False, linked_address=0x80010004)
        with self.assertRaisesRegex(ValueError, "mission module fingerprint changed"):
            self.run_byte_worker(mission=True, verify_only=False, changed_module=True)

    def run_byte_worker(self, linked_address=0x80010000,
                        symbol="byte_flag", value="0x80120003", size=1,
                        mission=False, verify_only=True, changed_module=False):
        repository = Path(__file__).resolve().parents[1]
        code = bytes(4)
        with tempfile.TemporaryDirectory(dir=repository) as folder:
            root = Path(folder)
            source = root / "fixture.c"
            source.write_text(f"void caller(void) {{ {symbol} = 0; }}\n")
            manifest = root / "byte_test.json"
            function = {
                "name": "caller", "address": "0x80010000", "size": 4,
                "target_sha256": hashlib.sha256(code).hexdigest(),
                "source_path": "fixture.c", "linker_symbols": {symbol: value},
            }
            overlay, mission_function, raw = mission_fixture()
            if mission:
                function.update(mission_function)
                path = root / overlay["input"]
                path.parent.mkdir(parents=True)
                path.write_bytes(raw if not changed_module else b"x" + raw[1:])
            image = b"PS-X EXE" + bytes(2040)
            executable = root / "fixture.exe"
            executable.write_bytes(image)
            manifest.write_text(json.dumps({
                "version": "test", "target_executable_sha256": hashlib.sha256(image).hexdigest(),
                "functions": [function],
            }))
            directory = root / "local" / "build" / "byte_test" / "caller"

            def run(args, **kwargs):
                if args[0].endswith("/cc1"):
                    opcode = "sb" if size == 1 else "sh"
                    (directory / "function.s").write_text(
                        f".extern {symbol}, {size}\n{opcode} $0,{symbol}\n")
                if args[0] in ("python3", "mipsel-linux-gnu-ld"):
                    self.assertIn(f"{symbol} = {value};",
                                  (directory / "function.ld").read_text())

            elf = {"symbols": [{"name": "caller", "type": 2, "value": linked_address}]}
            with patch("match_shared.ROOT", root), \
                    patch("match_shared.subprocess.run", side_effect=run) as checked, \
                    patch("match_shared.read_elf", return_value=elf), \
                    patch("match_shared.function_bytes", return_value=code), \
                    patch("match_shared.write_text_elf"), \
                    patch("overlay_progress.mission_scopes", return_value=(overlay,)):
                worker(executable, verify_only=verify_only, manifest=manifest)
                self.assertEqual(checked.call_count, 4)
            report = json.loads((directory.parent / "build.json").read_text())
            self.assertTrue(report["functions"][0]["exact"])
            if mission:
                self.assertEqual(report["functions"][0]["target_file"], overlay["file"])
                self.assertEqual(report["verification_mode"],
                                 "tracked_fingerprints" if verify_only else "retail_bytes")


if __name__ == "__main__":
    unittest.main()


class UnownedAlignmentPadTests(unittest.TestCase):
    FLAG = {"bytes": 4, "reason": "GNU as 16-byte .text fill past the routine's end"}

    def test_accepts_only_the_zero_fill_completing_sixteen_bytes(self):
        own = bytes(range(1, 173))
        self.assertTrue(alignment_pad_ok(own + bytes(4), 172, self.FLAG))
        self.assertFalse(alignment_pad_ok(own + b"\0\0\0\1", 172, self.FLAG))
        self.assertFalse(alignment_pad_ok(own + bytes(8), 172, self.FLAG))
        self.assertFalse(alignment_pad_ok(own + bytes(4), 172, {"bytes": 8, "reason": "x"}))

    def test_flag_must_be_explicit_and_complete(self):
        own = bytes(range(1, 173)) + bytes(4)
        self.assertFalse(alignment_pad_ok(own, 172, None))
        self.assertFalse(alignment_pad_ok(own, 172, {"bytes": 4}))
        self.assertFalse(alignment_pad_ok(own, 172, {"bytes": 4, "reason": " "}))
        self.assertFalse(alignment_pad_ok(own, 172, {"bytes": 16, "reason": "x"}))
        self.assertFalse(alignment_pad_ok(bytes(176), 176, {"bytes": 0, "reason": "x"}))


class TextOverrunTests(unittest.TestCase):
    def test_zero_fill_below_sixteen_bytes_is_reported_not_credited(self):
        own = bytes(range(1, 173))
        self.assertEqual(text_overrun(own, 172), 0)
        self.assertEqual(text_overrun(own + bytes(4), 172), 4)
        self.assertEqual(text_overrun(own + bytes(12), 172), 12)

    def test_real_content_past_the_routine_is_rejected(self):
        own = bytes(range(1, 173))
        with self.assertRaises(ValueError):
            text_overrun(own + b"\x08\x00\xe0\x03", 172)
        with self.assertRaises(ValueError):
            text_overrun(own + bytes(16), 172)

