import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match_shared  # noqa: E402
from overlay_progress import category_membership  # noqa: E402


def row(**extra):
    base = {"name": "LOSCalculateZ", "scope": "main_core", "source_path": "src/asm/los_z.s",
            "hand_written_assembly": True,
            "hand_written_evidence": "trapping sub at 0x80099EB8, no frame, raw GTE instructions"}
    base.update(extra)
    return base


class AsmSourceTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        (root / "src/asm").mkdir(parents=True)
        (root / "src/asm/los_z.s").write_text(
            "\t.set noreorder\n\t.globl\tLOSCalculateZ\nLOSCalculateZ:\n\tjr $ra\n\tnop\n")
        self.root = patch.object(match_shared, "ROOT", root)
        self.root.start()

    def tearDown(self):
        self.root.stop()
        self.tmp.cleanup()

    def test_valid_row(self):
        match_shared.validate_asm_item(row())

    def test_rejects_compiler_settings_missing_evidence_and_bad_paths(self):
        for bad in (row(compiler="gcc-2.7.2-psx"), row(assembler_flags=[]),
                    row(hand_written_assembly=False), row(hand_written_evidence="short"),
                    row(source_path="src/recovered/los_z.s"), row(name="Other"),
                    row(scope="init_overlay")):
            with self.assertRaises(ValueError):
                match_shared.validate_asm_item(bad)

    def test_main_asm_category_only_for_assembly_units(self):
        self.assertEqual(category_membership({"category": "main_code",
                                              "source_path": "src/asm/los_z.s"}),
                         ["main_code", "main_asm"])
        self.assertEqual(category_membership({"category": "main_code",
                                              "source_path": "src/recovered/x.c"}),
                         ["main_code"])


if __name__ == "__main__":
    unittest.main()
