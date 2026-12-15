import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import combined as c
import completion
import mission_calls
import shared_title as shared


def unit(name, address, size, section=".text"):
    return c.Unit(name, Path(name + ".o"), {section: (address, size, c.digest(bytes(size)))},
                  {name: address}, {}, 0)


class SharedBankTests(unittest.TestCase):
    def test_init_table_requires_the_null_slot_and_all_twenty_two_pointers(self):
        owner = unit("InitData_0FEF8", 0x80168770, 818, ".data")
        owner.definitions.update(LoadLevFileBlock=0x8016881C, mBorderPaletteColors=0x80168878)
        fragments = [unit("InitData_0FEF8.gLevelOverlays", 0x80168770, 172, ".data"),
                     unit("InitData_0FEF8.mBorderPaletteColors", 0x80168878, 554, ".data")]
        rels = b"".join(struct.pack("<II", off, 0x102) for off in range(176, 264, 4))
        section = {"name": ".data", "data": bytes(818)}
        reloc = {"name": ".rel.data", "data": rels}
        with patch.object(c, "read_elf", return_value={"sections": [section, reloc]}):
            shared.verify_init_table(owner, fragments)
            for bad in (rels[8:], rels + struct.pack("<II", 172, 0x102)):
                reloc["data"] = bad
                with self.assertRaisesRegex(ValueError, "reader pointers"):
                    shared.verify_init_table(owner, fragments)

    def test_title_rdata_needs_the_last_byte_in_the_same_proof(self):
        image, base = bytes(5), 0x8014B950
        plan = dict(file="BIN/TITLE.OVL", name="table", file_offset=0, size=5, kind="data",
                    recovered=True, target_sha256=c.digest(image))
        fragment = "TitleRdata_00008.final"
        audit = dict(target="TITLE", image_base=base, closed_objects=["switch"], support_objects=[],
                     objects_by_name={
                         "switch": dict(parts=unit("switch", base, 4, ".rodata").parts),
                         fragment: dict(parts=unit(fragment, base + 4, 1, ".rodata").parts)})
        with patch.object(completion, "expected_overlay_units", return_value=[plan]):
            self.assertEqual(completion.linked_units(audit, image, {}), set())
            audit["support_objects"].append(fragment)
            self.assertEqual(completion.linked_units(audit, image, {}), {"table"})

    def test_mission_destination_requires_the_actual_selected_bank(self):
        caller = unit("ParticleUpdate", 0x80076CFC, 0x284)
        provider = unit("SF2Mission_GarageNearAction", 0x8014C64C, 164)
        caller.references["func_8014C64C"] = 0x8014C64C
        tags = {caller.name: "MAIN", provider.name: "ARENA1"}
        with patch.object(shared, "MISSION_CALLS", {caller.name: shared.MISSION_CALLS[caller.name]}):
            with self.assertRaisesRegex(ValueError, "Invalid mission dependency"):
                shared.qualify_missions([caller, provider], tags)
            tags[provider.name] = "GARAGE"
            caller.references["func_8014C64C"] += 4
            with self.assertRaisesRegex(ValueError, "Invalid mission dependency"):
                shared.qualify_missions([caller, provider], tags)

    def test_cannot_bind_title_data_or_unrelated_caller_by_address(self):
        title = unit("D_8014B980", 0x8014B980, 4, ".rodata")
        self.assertFalse(shared.allowed("MAIN", "TITLE", "MainDataDispatchFunctions", title.name, title))
        card = unit("MemCardStart", 0x80143A40, 112)
        self.assertTrue(shared.allowed("TITLE", "MOVIE", "iTitleStart", card.name, card))
        self.assertFalse(shared.allowed("TITLE", "MENU", "iTitleStart", card.name, card))
        self.assertFalse(shared.allowed("TITLE", "MOVIE", "iTitleStop", card.name, card))

    def test_load_sequence_and_selections_require_complete_retail_evidence(self):
        with self.assertRaisesRegex(ValueError, "load sequence"):
            shared.verify_states((b"", b""))
        levels = [dict(level=n, players=2 if n >= 23 else 1,
                       bank="ARENA1" if n >= 23 else "GARAGE" if n == 20 else "TRAIN")
                  for n in range(43)]
        mission_calls.check_selection(levels)
        levels[20]["bank"] = "ARENA1"
        with self.assertRaisesRegex(ValueError, "selection"):
            mission_calls.check_selection(levels)

    def test_reject_absolute_function_even_at_the_correct_address(self):
        card, caller = unit("MemCardStart", 0x80143A40, 112), unit("iTitleStart", 0x80143800, 4)
        caller.references = dict(card.definitions)
        elf = {"symbols": [dict(name="_gp", binding=0, value=c.GP),
                           dict(name=card.name, value=0x80143A40, binding=1, section=0xFFF1)],
               "sections": [{}]}
        with patch.object(c, "read_elf", return_value=elf), self.assertRaisesRegex(ValueError, "Absolute"):
            shared.verify_exports(None, [card, caller], {card.name: "MOVIE", caller.name: "TITLE"}, {})

    def test_only_identical_approved_switch_words_can_overlap(self):
        base = 0x801090B0
        pair = [unit("iSysStartState", base, 64, ".rodata"),
                unit("MainRdata_801090EC", base + 60, 80, ".rodata")]
        images = (bytes(140), bytes(140))
        self.assertEqual(shared.physical_sections("MAIN", pair, images, base), {".rodata": 140})
        with self.assertRaisesRegex(ValueError, "unverified section"):
            shared.physical_sections("MAIN", pair, (images[0], bytes(60) + b"x" + bytes(79)), base)
        pair[0].name = "unrelated"
        with self.assertRaisesRegex(ValueError, "Unexpected overlap"):
            shared.physical_sections("MAIN", pair, images, base)

    def test_two_partial_elf_proofs_do_not_complete_a_report_unit(self):
        image, base = bytes(8), 0x8014B950
        plan = dict(file="BIN/TITLE.OVL", name="all", file_offset=0, size=8, kind="code",
                    recovered=True, target_sha256=c.digest(image))
        audit = dict(target="TITLE", image_base=base, closed_objects=["a", "b"],
                     objects_by_name={k: dict(parts=unit(k, base+4*i, 4).parts)
                                      for i, k in enumerate(("a", "b"))},
                     bank_proofs_by_image=[dict(closed_objects=[k], support_objects=[]) for k in ("a", "b")])
        with patch.object(completion, "expected_overlay_units", return_value=[plan]):
            self.assertEqual(completion.linked_units(audit, image, {}), set())
            audit["bank_proofs_by_image"][0]["closed_objects"].append("b")
            self.assertEqual(completion.linked_units(audit, image, {}), {"all"})
