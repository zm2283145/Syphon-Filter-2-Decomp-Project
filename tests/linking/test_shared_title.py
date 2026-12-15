import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import combined as c
import completion
import mission_calls
import menu_bank
import overlay_link
import shared_title as shared


def unit(name, address, size, section=".text"):
    return c.Unit(name, Path(name + ".o"), {section: (address, size, c.digest(bytes(size)))},
                  {name: address}, {}, 0)


class SharedBankTests(unittest.TestCase):
    def test_level_initializer_requires_the_complete_ordered_bank_inventory(self):
        parent = unit("InitRdata_00000", 0x80158878, 1376, ".rodata")
        parent.definitions.update(D_80158954=0x80158954, D_80158A00=0x80158A00)
        levels = [dict(level=i, bank=overlay_link.BANKS[1 + i % 22], init=f"init{i}") for i in range(43)]
        for wrong in (levels[:-1], levels[::-1], [dict(r, bank="HWAY") for r in levels]):
            with self.assertRaisesRegex(ValueError, "level table extent"):
                shared.level_table(parent, wrong, {})
        with patch.object(c, "switch_entries", return_value={220: "slot"}):
            parent.references["slot"] = 0x8014B97C
            missions = {levels[0]["bank"]: (None, None, [unit("init0", 0x8014B978, 8)])}
            with self.assertRaisesRegex(ValueError, "level provider"):
                shared.level_table(parent, levels, missions)

    def test_hway_requires_the_only_class_103_placement(self):
        from types import SimpleNamespace
        worlds = [SimpleNamespace(disc=1, fog="FOG/HWAY.FOG", bank="HWAY", models=(), placed=(),
                                  variants=()) for _ in range(43)]
        for count in (0, 2):
            worlds[0].models = worlds[0].placed = (103,) * count
            with self.assertRaisesRegex(ValueError, "class 103"):
                mission_calls.verify_hway(None, worlds, {}, {})
        worlds[0].models = worlds[0].placed = (103,)
        worlds[1].variants = (103,)
        with self.assertRaisesRegex(ValueError, "class 103"):
            mission_calls.verify_hway(None, worlds, {}, {})

    def test_cas_secondary_lookup_rejects_wrong_stride(self):
        owner = unit("MainDataCASLists", 0x80113050, 632, ".data")
        owner.definitions["D_80113230"] = 0x80113230
        user = unit("iCASApplyAction_80042DC8", 0x80010000, 1912)
        with self.assertRaisesRegex(ValueError, "callback index"):
            shared.verify_cas_lookups(owner, {user.name: user}, [bytes(1912)] * 2, 0x80010000)

    def test_cas_color_requires_the_indexed_record_and_both_retail_copies(self):
        name, address = "sf_taser_flash_8012F8F0", 0x8012F8F0
        table = address - 19 * 36 - 32
        field = unit("gWeaponInfo", table, 34 * 36, ".bss.gWeaponInfo")
        field.definitions[name] = address
        fixed = unit("PlayerKnifeTaserCAS", 0x80010000, 0x68)
        indexed = unit("iPlayerShoot", 0x80010200, 0x480)
        effect = unit("EGSAnimGunFlash2", 0x80018000, 64)
        fixed.references[name] = address
        indexed.references["gWeaponInfo"] = table
        for caller in (fixed, indexed):
            caller.references.update(effect.definitions)
        units = [fixed, indexed, effect]
        for offset, size, images in ((4, 1224, (b"", b"")), (0, 1220, (b"", b"")), (0, 1224, (b"",))):
            field.definitions[name] = address + offset
            field.parts[".bss.gWeaponInfo"] = (table, size, None)
            with self.assertRaisesRegex(ValueError, "animation color field"):
                c.verify_cas_flash(units, field, images, 0x8000F800)

    def test_menu_window_uses_its_own_file_range(self):
        start, limit = 0x80142150, 0x8014B950
        a, b = [overlay_link.load_address(tag, start, limit - start) for tag in ("MOVIE", "MENU")]
        self.assertGreaterEqual(abs(a - b), limit - start)
        for address, size in ((start - 1, 1), (limit, 1), (limit - 4, 5), (start, 0)):
            with self.assertRaisesRegex(ValueError, "outside MENU"):
                overlay_link.load_address("MENU", address, size)

    def test_wrong_texture_cache_provider_is_blocked(self):
        provider = unit("D_80142460", 0x80142460, 8, ".rodata")
        caller = unit("iChangeMap", 0x80144A00, 12)
        caller.references = dict(provider.definitions)
        selected, _, rejected = shared.select([caller, provider],
                                               {caller.name: "MENU", provider.name: "MOVIE"})
        self.assertEqual(selected, [provider])
        self.assertEqual(rejected, [(caller.name, provider.name, provider.name)])
        entry = unit("menu_08980", 0x8014AAD0, 348)
        self.assertTrue(shared.allowed("MAIN", "MENU", "MainLoop", entry.name, entry))
        self.assertFalse(shared.allowed("MAIN", "MOVIE", "MainLoop", entry.name, entry))
        self.assertFalse(shared.allowed("MAIN", "MENU", "iAnimateTitle", entry.name, entry))

    def test_menu_both_retail_copies_and_active_relocations_required(self):
        data = struct.pack("<I", 0x0C052AB4)
        menu_bank.words([data, data], {0: (0x0C052AB4,)})
        for images in ([data], [data, bytes(4)], [data, data[:3]]):
            with self.assertRaisesRegex(ValueError, "MENU bank evidence"):
                menu_bank.words(images, {0: (0x0C052AB4,)})
        caller = unit("MainLoop", 0x80010000, 4)
        elf = {"symbols": [{"name": "menu_08980"}],
               "sections": [{"name": ".rel.text", "data": struct.pack("<II", 0, 4)}]}
        with patch.object(c, "read_elf", return_value=elf):
            menu_bank.reloc(caller, 0x8000F800, [0x800], "menu_08980", 4)
            for name, off, kind in (("other", 0x800, 4), ("menu_08980", 0x804, 4),
                                    ("menu_08980", 0x800, 2)):
                with self.assertRaisesRegex(ValueError, "relocation"):
                    menu_bank.reloc(caller, 0x8000F800, [off], name, kind)

    def test_wrong_menu_array_or_cosine_definition_is_rejected(self):
        flash = unit("iFlashMapMarkers", 0x80148A10, 744)
        flash.references = {"rsin": 0x800F64D4}
        sine = unit("rcos", 0x800F6574, 32)
        with self.assertRaisesRegex(ValueError, "cosine import"):
            menu_bank.qualify_menu([flash, sine], {flash.name: "MENU", sine.name: "MAIN"})
        row = unit("menu_0645C", 0x801485AC, 340)
        row.references = {"menuRows_8014B1F4": 0x8014B1F4, "menuItems_8014B1F8": 0x8014B1F4}
        elf = {"sections": [{"name": ".text"}, {"name": ".rel.text", "data": b""}]}
        with patch.object(c, "read_elf", return_value=elf), self.assertRaisesRegex(ValueError, "last-row"):
            menu_bank.previous_row(row)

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
        with self.assertRaisesRegex(ValueError, "Unexpected overlap"):
            shared.physical_sections("MAIN", pair, (bytes(140),) * 2, base)
        base = 0x80108AA0
        pair = [unit("MainLoop", base, 80, ".rodata"),
                unit("MainRdata_80108AB4", base + 20, 4, ".rodata")]
        images = (bytes(80), bytes(80))
        self.assertEqual(shared.physical_sections("MAIN", pair, images, base), {".rodata": 80})
        with self.assertRaisesRegex(ValueError, "unverified section"):
            shared.physical_sections("MAIN", pair, (images[0], bytes(20) + b"x" + bytes(59)), base)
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
