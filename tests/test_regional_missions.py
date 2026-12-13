"""Regional matches must own a complete reviewed allocation and bind to the actual source."""

import copy
import json
from pathlib import Path
import struct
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
        cls.full = m.full_rows(cls.build, cls.inv)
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
                                          self.version, m.expected(self.full))
        self.assertEqual(report["measures"]["matched_code"], "130152")
        self.assertEqual(report["measures"]["matched_functions"], 289)
        self.assertEqual(report["measures"]["matched_data"], "7784")
        self.assertEqual(report["categories"][2]["measures"]["matched_data"], "7784")
        self.assertEqual(int(report["measures"]["total_data"]), 11852)
        with self.assertRaises(ValueError):
            m.overlay_report.project({"units": [], "categories": []}, self.inv,
                                     self.version, m.expected(self.full[:-1]))
        self.assertEqual([u["measures"]["matched_code"] for u in report["categories"][:2]],
                         ["35872", "94280"])
        rain = next(row for row in self.rows if row["name"] == m.bnr_storage.OWNER)
        self.assertEqual(m.allocation(rain), [(0x3D4, 0x458), (0x4B8, 0xC18)])

    def test_mission_data_bindings_and_unowned_targets(self):
        data = [r for r in self.full if "section" in r and r["target_file"].startswith("MISSION/")]
        self.assertEqual(len(data), 41)
        source = next(r for r in data if r["name"] == "Moscow3Fog")
        address = int(source["address"], 16)
        self.assertEqual(int(source["symbols"]["fogScrim"], 16), address + 0x9B0)
        table, = [r for r in data if "owner" in r]
        self.assertEqual((table["owner"], table["size"]), ("MultiPlayerWpnSnd", 80))
        objects = m.load(m.ROOT / "config/overlay_data_objects.json")
        key = ("mission", source["target_file_sha256"], "data", 0x730)
        for extra in (False, True):
            plan = self.units.copy()
            if extra:
                plan[key[:-1] + (0x731,)] = plan[key]
            else:
                del plan[key]
            with self.assertRaises(ValueError):
                m.mission_data.expand(self.rows, plan, objects)
        source = next(o for o in objects["objects"] if o["name"] == "Moscow3Fog")
        source["external_symbols"]["bad"] = "0x80140000"
        with self.assertRaises(ValueError):
            m.mission_data.expand(self.rows, self.units, objects)

    def test_rejects_wrong_compiled_data_or_wrong_retail_allocation(self):
        data = next(r for r in self.full if r["name"] == "TrainParticleWind")
        payload = struct.pack("<iii", 3200, 0, 0)
        m.mission_data.check(data, payload, None, None)
        with self.assertRaises(ValueError):
            m.mission_data.check(data, payload + bytes(4), None, None)
        with self.assertRaises(ValueError):
            m.mission_data.check(data, bytes(12), None, None)
        with self.assertRaises(ValueError):
            m.mission_data.check(data, payload, None, {data["target_file"]: payload})

    def test_standalone_data_is_complete_and_excludes_the_sdk_tail(self):
        owners = {r["name"]: r for r in self.full if r["target_file"].startswith("BIN/")}
        self.assertEqual(len(owners), 24)
        self.assertEqual(sum(r["size"] for r in owners.values()), 2080)
        for name, size in (("mMpModelFilenames", 112), ("mTitleModeMovies", 244),
                           ("movieGlobals", 84), ("movieFrameLimits", 8)):
            self.assertEqual(owners[name]["size"], size)
        frame = owners["movieFrameLimits"]
        key = ("standalone", frame["target_file_sha256"], "data",
               int(frame["target_file_offset"], 16) + 8)
        self.assertEqual(self.units[key][0], 4068)
        directory = owners["mFilenameArray"]
        self.assertEqual(int(directory["external_symbols"]["mFileList"], 16),
                         int(owners["mTitleCheatKeys"]["address"], 16) + 48)

    def test_standalone_objects_reject_partial_owners_and_overlaps(self):
        for path in ("BIN/TITLE.OVL", "BIN/MOVIE.OVL"):
            data = copy.deepcopy(self.inv)
            group = data["standalone"][path]
            payload = group["payloads"][group["builds"][self.version]]
            payload["initialized_objects"][2]["size"] -= 4
            with self.assertRaises(ValueError):
                m.overlay_report.plan(data, self.version)
        data = copy.deepcopy(self.inv)
        group = data["standalone"]["BIN/MOVIE.OVL"]
        payload = group["payloads"][group["builds"][self.version]]
        payload["confirmed_data"]["start"] -= 4
        with self.assertRaises(ValueError):
            m.overlay_report.plan(data, self.version)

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
                patch.object(m, "full_rows", return_value=self.full):
            directory = Path(tmp) / self.version
            directory.mkdir()
            with self.assertRaises(ValueError):
                m.accepted(self.build, self.inv, retail=False)
            proof = m.binding(self.build, self.inv, self.full)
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
