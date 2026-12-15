import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import combined
import dispatch_banks as banks
import scenery


def world():
    data = bytearray(192)
    struct.pack_into("<11I", data, 0, 0x00990318, 0, 1, 2, 1, 0, 0, 48, 88, 164, 164)
    struct.pack_into("<H", data, 48, 112)
    struct.pack_into("<H", data, 68, 3)
    data[169] = 1
    struct.pack_into("<I", data, 176, 180)
    data[180] = 1
    return data


def group(name, section, content, reference=None):
    definitions = {name: banks.BASE}
    parts = {section: [banks.BASE, len(content), combined.digest(content)]}
    unit = combined.Unit(name, Path("unused.o"), parts, definitions, reference or {}, 0)
    return [unit], (content,), banks.BASE


class DispatchBankTests(unittest.TestCase):
    def test_resident_scenery_and_train_copies_have_separate_ownership(self):
        levels = [dict(disc=1, bank=n, fog=f"FOG/{n}.FOG") for n in ("TRAIN", "TRAIN2")]
        row = dict(index=113, bank="MAIN", provider="RELOC_OBJ_SCEN", status="resident", placed=12)
        report = dict(file=scenery.FILE, placements=2, bnr_placements=levels,
                      closed_objects=["OBJ_SCEN_05A0", "Obj_ScenData_00BD8"])
        witnesses = dict(levels=levels, scenery=row)
        scenery.verify_placements(report, witnesses)
        for change in (dict(bank="TRAIN"), dict(provider="OBJ_SCEN_0000"), dict(placed=6)):
            with self.assertRaisesRegex(ValueError, "scenery dispatch"):
                scenery.verify_placements(report, dict(levels=levels, scenery=row | change))
        for copies in (levels[:1], levels[:1] * 2, levels + levels[:1]):
            with self.assertRaisesRegex(ValueError, "placements"):
                scenery.verify_placements(report | dict(bnr_placements=copies), witnesses)
        for offset in (0, 0x390, 0x560, 0x5C0):
            changed = dict(closed_objects=report["closed_objects"] + [f"OBJ_SCEN_{offset:04X}"])
            with self.assertRaisesRegex(ValueError, "native credit"):
                scenery.verify_placements(report | changed, witnesses)

    def test_player_and_generator_indices_resolve_through_model_table(self):
        data = world()
        self.assertEqual(banks._world(data), ((112, 3), (112,), (3,)))
        for offset in (88, 180):
            bad = data.copy()
            bad[offset] = 2
            with self.assertRaisesRegex(ValueError, "model index"):
                banks._world(bad)

    def test_reject_invalid_class_extent_and_variant_count(self):
        for offset, value in ((48, 132), (12, 3), (169, 0), (169, 13), (176, 0)):
            data = world()
            data[offset] = value
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                banks._world(data)

    def test_inventory_needs_unique_worlds_even_if_count_is_right(self):
        row = banks.Witness(1, "FOG/A.FOG", "A", "A.SS", 4, (0,), (0,), ())
        with patch.object(banks, "_inventory", return_value={}):
            with self.assertRaisesRegex(ValueError, "one witness"):
                banks._levels(None, None, [row] * 43, {})

    def test_pointer_needs_exact_live_relocation(self):
        data = struct.pack("<I", banks.BASE + 4)
        units = group("table", ".data", data, {"callback": banks.BASE + 4})

        def read(relocations):
            with patch.object(banks, "_relocations", return_value=relocations):
                return list(banks._table(units, "table", ".data", "table", banks.BASE, 1))

        self.assertEqual(read({0: (2, "callback")}), [banks.BASE + 4])
        for rel in ({}, {4: (2, "callback")}, {0: (4, "callback")}, {0: (2, "other")}):
            with self.assertRaisesRegex(ValueError, "pointer relocation"):
                read(rel)
        units[0][0].references["callback"] += 4
        with self.assertRaisesRegex(ValueError, "pointer relocation"):
            read({0: (2, "callback")})

    def test_dormant_fingerprint_rejects_modified_or_missing_body(self):
        name = "iSlums2Empty_220"
        units = group(name, ".text", bytes(8))
        with patch.object(banks, "_relocations", return_value={}):
            with self.assertRaisesRegex(ValueError, "callback identity"):
                banks._signature(units, name, 0)
            with self.assertRaisesRegex(ValueError, "noncontiguous"):
                banks._signature(units, name, 4)
        with patch.object(banks, "_relocations", return_value={0: (2, "sym")}):
            with self.assertRaisesRegex(ValueError, "unexpected code relocation"):
                banks._signature(units, name, 0)

    def test_empty_body_requires_both_neighbors_and_unique_run(self):
        def probe(units, name, offset):
            return b"\xff" * 4, name[:4].encode("ascii")

        def bank(start, pattern):
            return [], (bytes(start) + pattern,), banks.BASE

        modules = {"MISSION/COLO.OVL": bank(0x304, b"SF2M"),
                   "MISSION/DISCO.OVL": bank(0x10C, b"FLOO"),
                   "MISSION/SLUMS2.OVL": bank(0x208, b"SlumiSluiSlu"),
                   "MISSION/OTHER.OVL": bank(0, b"iSluiSlu")}
        with patch.object(banks, "_signature", side_effect=probe):
            banks._dormant(modules)
            for other in (b"SlumiSluiSlu", b"FLOO", b"SF2M"):
                modules["MISSION/OTHER.OVL"] = bank(0, other)
                with self.assertRaisesRegex(ValueError, "ambiguous dormant"):
                    banks._dormant(modules)
            modules["MISSION/OTHER.OVL"] = bank(0, b"")
            modules["MISSION/SLUMS2.OVL"] = bank(0x208, b"SlumiSlu")
            with self.assertRaisesRegex(ValueError, "ambiguous dormant"):
                banks._dormant(modules)


if __name__ == "__main__":
    unittest.main()
