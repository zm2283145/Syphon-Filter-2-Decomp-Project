"""Disc-free tests for the PAL unchanged-data ledger."""
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "regional"))
import data_carryover as carry


class CarryoverTests(unittest.TestCase):
    def test_repeated_words_need_consistent_neighbors(self):
        start = carry.LOAD
        first, last = bytes(range(16)), bytes(range(16, 32))
        middle = bytes(4)
        data = first + middle + last
        parts = [{"address": hex(start + off), "size": size}
                 for off, size in ((0, 16), (16, 4), (20, 16))]
        us = bytes(2048) + data
        pal = bytes(2048) + first + middle * 2 + last
        found = carry.section_locations(parts, us, pal, start, start + len(data),
                                        start, start + len(data) + 4)
        self.assertEqual(found, {start: start, start + 20: start + 24})
        self.assertIsNone(carry.unique(b"aaaa", b"aaa"))

    def test_sections_rebase_independently(self):
        row = dict(name="mixed", symbols={"first": "0x14", "second": "0x20"},
                   parts=[dict(section="data", address="0x10", size=8),
                          dict(section="sdata", address="0x20", size=8)])
        result = carry.rebase(row, {16: 64, 32: 100})
        self.assertEqual(result["symbols"], {"first": "0x44", "second": "0x64"})
        self.assertEqual(row["parts"][0]["address"], "0x10")

    def test_different_bytes_never_reach_linker(self):
        row = dict(name="table", section="data", address="0x10", size=4,
                   target_sha256=carry.sha256(b"same"))
        with patch.object(carry, "assemble_object") as assembler:
            self.assertEqual(carry.match(row, (b"same", 16), {"PAL": {16: 32}},
                                         {"PAL": (b"sAme", 32)}), [])
            assembler.assert_not_called()

    def test_relink_must_reproduce_the_entire_object(self):
        row = dict(name="table", section="data", address="0x10", size=4,
                   target_sha256=carry.sha256(b"same"))
        with patch.object(carry, "assemble_object", return_value=(None, None)), patch.object(
                carry, "link_object", side_effect=[{"table": b"same"}, {"table": b"samX"}]):
            with self.assertRaisesRegex(ValueError, "PAL relink"):
                carry.match(row, (b"same", 16), {"PAL": {16: 32}}, {"PAL": (b"same", 32)})

    def test_overlaps_rejected_but_touching_ranges_allowed(self):
        carry.nonoverlapping({"one": (12, 4), "two": (16, 8)})
        with self.assertRaises(ValueError):
            carry.nonoverlapping({"one": (12, 5), "two": (16, 8)})

    def test_script_deduplication_requires_all_copies(self):
        row = next(r for r in carry.level_scripts() if len(r["instances"]) > 1)
        built = carry.assemble(carry.level_script_source(row).read_text(encoding="latin-1"))
        us = {({1: 1, 3: 2}[i["disc"]], i["fog"], i["entry"]): built for i in row["instances"]}
        pal = {key: built + b"\xcd" for key in us}
        self.assertEqual(carry.script_matches([row], us, pal), {row["id"]: len(built)})
        pal[next(iter(pal))] = built[:-1]
        self.assertEqual(carry.script_matches([row], us, pal), {})

    def test_ledger_counts_once_per_build_and_matches_us_scope(self):
        report = carry.load(carry.LEDGER)
        main = {p["name"]: p["size"] for p in carry.main_data_objects() if p["section"] != "sdk"}
        overlays = {r["name"]: r["size"] for r in carry.overlay_rows()[1]}
        scripts = {r["id"]: r["size"] for r in carry.level_scripts()}
        self.assertEqual(sum(main.values()), report["us_main_bytes"])
        self.assertEqual(sum(overlays.values()), report["us_overlay_bytes"])
        self.assertEqual(sum(scripts.values()), report["us_script_bytes"])
        self.assertEqual(report["us_tracked_bytes"], sum(main.values()) + sum(overlays.values())
                         + sum(scripts.values()) + 24 + 80)
        versions = []
        for layout in report["layouts"]:
            versions.extend(layout["versions"])
            units = layout["addresses"].keys()
            self.assertFalse(units - main.keys() - overlays.keys())
            self.assertEqual(layout["main_units"], len(units & main.keys()))
            self.assertEqual(layout["main_bytes"], sum(main[u] for u in units & main.keys()))
            self.assertEqual(layout["overlay_bytes"], sum(overlays[u] for u in units & overlays.keys()))
            self.assertEqual(layout["scripts"], {u: scripts[u] for u in layout["scripts"]})
            self.assertEqual(layout["script_bytes"], sum(layout["scripts"].values()))
            self.assertEqual(layout["total_bytes"], layout["main_bytes"] + layout["overlay_bytes"]
                             + layout["script_bytes"])
        registry = carry.load(carry.HERE / "versions.json")
        self.assertCountEqual(versions, [b["version"] for b in registry["builds"]])


if __name__ == "__main__":
    unittest.main()
