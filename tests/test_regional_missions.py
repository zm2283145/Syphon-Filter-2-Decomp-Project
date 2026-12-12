"""Regional matches must own a complete reviewed allocation and bind to the actual source."""

import copy
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional"))
import mission_matches as m


class RegionalMissionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = m.load(m.HERE / "versions.json")["builds"][0]
        cls.version = cls.build["version"]
        cls.inv = m.load(m.HERE / "overlay_inventory.json")
        cls.ledger = m.load(m.LEDGER)
        cls.us = m.mission_functions()
        cls.rows = m.expand(cls.build, cls.inv)
        cls.units = m.overlay_report.plan(cls.inv, cls.version)[0]

    def change_group(self, change):
        ledger = copy.deepcopy(self.ledger)
        entry = ledger["builds"][self.version]
        group = ledger["groups"][entry["group"]]
        change(group)
        entry["group"] = m.digest(group)
        ledger["groups"][entry["group"]] = group
        return ledger

    def test_projection_counts_each_function_and_omits_inline_storage(self):
        report = m.overlay_report.project({"units": [], "categories": []}, self.inv,
                                          self.version, m.expected(self.rows))
        self.assertEqual(report["measures"]["matched_code"], "130152")
        self.assertEqual(report["measures"]["matched_functions"], 289)
        self.assertNotIn("matched_data", report["measures"])
        self.assertEqual([u["measures"]["matched_code"] for u in report["categories"][:2]],
                         ["35872", "94280"])
        rain = next(row for row in self.rows if row["name"] == m.bnr_storage.OWNER)
        self.assertEqual(m.allocation(rain), [(0x3D4, 0x458), (0x4B8, 0xC18)])

    def test_overlap_and_missing_coverage(self):
        for rows in (self.rows[:-1], self.rows + self.rows[:1],
                     [dict(self.rows[0], target_file_offset="0xFFFF")] + self.rows[1:]):
            with self.assertRaises(ValueError):
                m.coverage(rows, self.units)

    def test_refuse_modified_source_flags_and_compiler(self):
        for changes in [{"compiler": "wrong"}, {"compiler_extra_flags": ["-O0"]},
                        {"assembler_flags": ["--other"]}, {"unowned_alignment_pad": {}}]:
            us = [dict(self.us[0], **changes)] + self.us[1:]
            with patch.object(m, "mission_functions", return_value=us), self.assertRaises(ValueError):
                m.expand(self.build, self.inv)
        with patch.object(m, "source_body", return_value="changed"), self.assertRaises(ValueError):
            m.expand(self.build, self.inv)

    def test_executable_and_payload_set_must_match(self):
        with self.assertRaises(ValueError):
            m.expand(dict(self.build, executable_sha256="0" * 64), self.inv)
        with self.assertRaises(ValueError):
            m.expand(self.build, self.inv, self.change_group(lambda g: g.update(payloads="0" * 64)))
        for files in [[("A", "1", "1"), ("A", "2", "2")], [("A", "1", "1"), ("B", "1", "1")]]:
            with patch.object(m, "placements", return_value=dict(enumerate(files))), self.assertRaises(ValueError):
                m.files_for(self.inv, self.version)

    def test_invalid_alias_or_table_even_with_new_group_digest(self):
        for change in (lambda g: g["values"].update({"0x80039ecc": "0x80111111"}),
                       lambda g: g["values"].update({"0x80180000": "0x80180004"}),
                       lambda g: g["tables"].update({"extra": []}),
                       lambda g: g["tables"]["MultiPlayerWpnSnd"].__setitem__(0, "0x80180004"),
                       lambda g: g["tables"]["MultiPlayerWpnSnd"].__setitem__(1, "0" * 64)):
            with self.assertRaises(ValueError):
                m.expand(self.build, self.inv, self.change_group(change))

    def test_no_retail_byte_or_elf_shortcut(self):
        row = dict(name="example", size=12, address="0x80180000", linker_symbols={},
                   target_file_offset="0x4", target_sha256=m.sha(bytes(12)),
                   target_file_sha256=m.sha(bytes(16)))
        elf = {"type": 2, "symbols": [{"type": 2, "value": 0x80180000}], "sections": []}
        with patch.object(m, "read_elf", return_value=elf), \
                patch.object(m, "function_bytes", return_value=bytes(12)), \
                patch.object(m, "text_bytes", return_value=bytes(16)) as emitted:
            self.assertEqual(m.verify_link(row, None, None, bytes(16)), bytes(12))
            for stale in [dict(row, address="0x80180004"), dict(row, target_sha256="0" * 64),
                          dict(row, target_file_offset="0x8"), dict(row, linker_symbols={"bogus": 1})]:
                with self.assertRaises(ValueError):
                    m.verify_link(stale, None, None, bytes(16))
            with self.assertRaises(ValueError):
                m.verify_link(row, None, None, b"x" + bytes(15))
            emitted.return_value = bytes(15) + b"x"
            with self.assertRaises(ValueError):
                m.verify_link(row, None, None)

    def test_missing_stale_or_wrong_mode_verification_blocks_staging(self):
        with tempfile.TemporaryDirectory() as tmp, patch.object(m, "OUTPUT", Path(tmp)), \
                patch.object(m, "expand", return_value=self.rows):
            directory = Path(tmp) / self.version
            directory.mkdir()
            with self.assertRaises(ValueError):
                m.accepted(self.build, self.inv, retail=False)
            proof = m.binding(self.build, self.inv, self.rows)
            (directory / "verified.json").write_text(json.dumps(proof))
            with self.assertRaises(ValueError):
                m.accepted(self.build, self.inv, retail=True)
            (directory / "retail.json").write_text(json.dumps(dict(proof, rows_sha256="0" * 64)))
            with self.assertRaises(ValueError):
                m.accepted(self.build, self.inv, retail=True)
            (directory / "retail.json").write_text(json.dumps(proof))
            (directory / "report.json").write_text('{"units":[]}')
            with self.assertRaises(ValueError):
                m.accepted(self.build, self.inv, retail=True)
