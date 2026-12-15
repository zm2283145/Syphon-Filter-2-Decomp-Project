import struct
import sys
import unittest
from collections import defaultdict
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import english_pal as pal


def unit(name, address, refs=None, section=".text"):
    return pal.c.Unit(name, Path(name + ".o"), {section: (address, 4, "pin")},
                      {name: address}, refs or {}, 0)


class EnglishPalLinkTests(unittest.TestCase):
    def test_level_witness_rejects_a_different_embedded_mission(self):
        file = "MISSION/COLO.OVL"
        placements = {(1, "FOG/COLO.FOG", "fog_overlay/COLO.OVL"): (file, "", "")}
        dlf = bytearray(256)
        struct.pack_into("<I", dlf, 0, len(dlf))
        struct.pack_into("<I4xII", dlf, 12, 192, 184, 4)
        with patch.object(pal, "Disc") as disc, patch.object(
                pal.shared_title.dispatch_banks, "_member", return_value=dlf):
            disc.return_value.inventory.return_value = [dict(path="FOG/COLO.FOG", lba=1, size=2048)]
            with self.assertRaisesRegex(ValueError, "level image"):
                pal.level_witnesses(["disc1"], placements, {file: b"diff"})
            disc.return_value.f.close.assert_called_once()

    def test_shared_loads_separate_equal_addresses_at_the_pal_boundaries(self):
        windows = cache, title, init = (0x80142384, 0x8014BB80, 0x80158AB8)
        for banks, start, end in ((("MENU", "MOVIE"), cache, title), (("TITLE", "TRAIN"), title, init)):
            loads = {pal.overlay_link.load_address(tag, start, end - start, windows=windows) for tag in banks}
            self.assertEqual(len(loads), 2)
            with self.assertRaisesRegex(ValueError, "outside"):
                pal.overlay_link.load_address(banks[0], start, end - start + 4, windows=windows)

    def test_only_reviewed_title_callers_can_import_movie_card_code(self):
        provider = unit("MemCardStart", 4)
        caller = unit("iTitleStart", 8, {"func_80143A40": 4})
        targets = {caller.name: pal.TITLE, provider.name: pal.english_data.FILE}
        roots, group, *_ = pal.select([caller], [provider], targets)
        self.assertEqual(roots, [caller])
        self.assertIn(provider, group)
        targets[caller.name] = "BIN/MENU.OVL"
        with self.assertRaisesRegex(ValueError, "Unverified MOVIE import"):
            pal.select([caller], [provider], targets)

    def test_mission_relocation_distinguishes_resident_callback_and_local_storage(self):
        storage = pal.mission_storage
        local = storage.Access("init", "flag", 0, (0x3C018015, 0xA020C96C))
        callback = storage.Access("init", "gLevelSpecificFinishGobjInitCallback", 8,
                                  (0x3C018012, 0xAC22F558))
        self.assertEqual(storage.english_access(local).words, (0x3C018015, 0xA020CB9C))
        self.assertEqual(storage.english_access(callback).words, (0x3C018012, 0xAC22F624))
        with self.assertRaisesRegex(ValueError, "storage domain"):
            storage.english_access(storage.Access("init", "flag", 0, callback.words))

    def test_loader_rejects_a_gap_between_title_and_init(self):
        bases = {"BIN/MENU.OVL": 4, "BIN/MOVIE.OVL": 4, pal.TITLE: 16, pal.INIT: 32}
        with self.assertRaisesRegex(ValueError, "loader boundaries"):
            pal.loader_symbols([], bases, {pal.MAIN: (0, 4), pal.TITLE: (24, 28)}, b"")

    def test_pal_linker_rounds_the_transfer_not_the_title_address(self):
        runtime = unit("runtime", 4)
        runtime.definitions.update(_SN_OVL_title_org=0x8014BB80, _SN_OVL_tcache_size=0x9800)
        with TemporaryDirectory() as tmp, patch.object(pal.c.subprocess, "run"):
            out = Path(tmp)
            pal.c.link(out, [runtime], {}, "pal", load_expressions=pal.LOAD_EXPRESSIONS)
            script = (out / "pal.ld").read_text()
            self.assertIn("ABSOLUTE(_SN_OVL_tcache_org + 0x97fc)", script)
            self.assertIn("ALIGN(_SN_OVL_title_org - _SN_OVL_tcache_org, 0x800)", script)
            pal.c.link(out, [runtime], {}, "us")
            self.assertIn("ABSOLUTE(_SN_OVL_tcache_org + 0x9800)", (out / "us.ld").read_text())

    def test_movie_rejects_duplicate_exports_and_shifted_extents_before_translation(self):
        rows = pal.c.config("movie_sdk")["functions"]
        pins = [dict(r, address=hex(pal.c.movie_sdk.BASE + int(r["offset"], 16))) for r in rows]
        with self.assertRaisesRegex(ValueError, "MOVIE export set"):
            pal.c.movie_exports(None, None, {}, [], regional_rows=pins + pins[:1])
        with self.assertRaisesRegex(ValueError, "MOVIE extent"):
            pal.c.movie_exports(None, None, {}, [], regional_rows=pins, shift=4)

    def test_particle_credit_excludes_the_inline_storage_label(self):
        self.assertEqual(pal.code_size(dict(name=pal.english.PARTICLE, size=192)), 96)

    def test_movie_card_storage_requires_the_pal_section_shift(self):
        uses = defaultdict(set, mcState={0x801479A0}, mcRetries={0x80147970},
                           mcChannel={0x801479B0}, cardPatchReturn={0x80147D50})
        pal.movie_storage(uses)
        self.assertEqual(uses["cardUserState"], {0x80147A00})
        uses["cardPatchReturn"] = {0x80147D54}
        with self.assertRaisesRegex(ValueError, "MOVIE card storage"):
            pal.movie_storage(uses)

    def test_regional_callback_uses_the_compiled_data_entry_and_pal_target(self):
        row = dict(name="entry", module="PADIF", address="0x2000", us_address="0x1000")
        owner = unit("table", 0x3000, {"L_00001000": 0x2000}, ".data")
        table = SimpleNamespace(data=bytes(20), patches=[(16, 16, ("secbase", 0xF002))])
        with patch.object(pal.c, "switch_entries", return_value={0: "L_00001000"}) as entries:
            self.assertEqual(pal.c.source_labels(row, table, owner, -16, ".data"), {0: "L_00001000"})
            entries.assert_called_once_with(owner, ".data")
            owner.references["L_00001000"] = 0x1000
            with self.assertRaisesRegex(ValueError, "regional switch target"):
                pal.c.source_labels(row, table, owner, -16, ".data")

    def test_player_help_array_and_name_view_need_distinct_witnesses(self):
        uses = defaultdict(set, mStrings={0x801588B0}, mMpMainHStrings={0x80158860},
                           mMpPlayerHStrings={0x801587B0, 0x801589B8})
        pal.title_strings(uses)
        self.assertEqual(uses["mMpPlayerHStrings"], {0x801587B0})
        self.assertEqual(uses["playerNameString"], {0x801589B8})
        with self.assertRaisesRegex(ValueError, "TITLE help"):
            pal.title_strings(uses)

    def test_driver_storage_requires_both_graphics_and_cd_boundaries(self):
        scratch = SimpleNamespace(bss=336, data=b"")
        archives = {"LIBGPU.LIB": {"SYS": SimpleNamespace(sections={0xF006: scratch})}}
        uses = defaultdict(set, GsLIGHTWSMATRIX={0x8013CEC4}, GsDRAWENV={0x8013E878},
                           syncResult={0x80141C44}, readyResult={0x80141C4C}, endResult={0x80141C54})
        pal.driver_storage(uses, archives)
        self.assertEqual(uses["_que"], {0x8013D034})
        self.assertEqual(uses["cdWaitCount"], {0x80141C64})
        uses["readyResult"] = {0x80141C50}
        with self.assertRaisesRegex(ValueError, "CD result"):
            pal.driver_storage(uses, archives)
        scratch.bss -= 4
        with self.assertRaisesRegex(ValueError, "GPU storage"):
            pal.driver_storage(uses, archives)

    def test_trim_only_verified_table_fill_not_a_relocated_word(self):
        image = b"abcd" + bytes(4)
        row = dict(name="caller", rdata_address="0x1000", rdata_sha256=pal.c.digest(image))
        table = dict(size=4, target_sha256=pal.c.digest(image[:4]))
        section = dict(name=".rodata", size=8, data=image)
        rel = dict(name=".rel.rodata", data=struct.pack("<II", 0, 0x102))

        def size():
            parts = pal.code_parts(row, None, image, 0x1000, {(pal.MAIN, 0x1000): table})
            return parts[".rodata"]["size"]

        with patch.object(pal.c, "read_elf", return_value=dict(sections=[section, rel])):
            self.assertEqual(size(), 4)
            section["data"] = b"abcd1234"
            with self.assertRaisesRegex(ValueError, "alignment fill"):
                size()
            section["data"] = image
            rel["data"] += struct.pack("<II", 4, 0x102)
            self.assertEqual(size(), 8)

    def test_switch_requires_both_source_label_and_regional_destination(self):
        row = dict(name="entry", module="TEST", address="0x2000", us_address="0x1000")
        owner = unit("table", 0x3000, {"L_00001004": 0x2004}, ".rodata")
        table = SimpleNamespace(data=b"\x04\0\0\0", patches=[
            (0, 16, (("op", 44), ("const", 4), ("secbase", 0xF002)))])
        module = SimpleNamespace(sections={0xF001: table, 0xF002: SimpleNamespace(data=bytes(8))},
                                 xdefs={1: ("entry", 0xF002, 0)})
        args = row, module, [owner], {}, {}, ("table", 0, 4, 4)
        with patch.object(pal.c, "switch_entries", return_value={0: "L_00001004"}):
            self.assertEqual(pal.c.sdk_switch(*args, regional=True)[1], {4: "L_00001004"})
            with self.assertRaisesRegex(ValueError, "jump table destination"):
                pal.c.sdk_switch(*args)
            owner.references["L_00001004"] = 0x1004
            with self.assertRaisesRegex(ValueError, "regional switch target"):
                pal.c.sdk_switch(*args, regional=True)

    def test_revisions_derive_menu_extent_without_moving_the_load_window(self):
        layouts = []
        for version in sorted(pal.english.BUILDS):
            build = pal.regional.build_entry(version)
            code, _, gaps, tracked = pal.layout(build, pal.regional.overlay_inventory(build))
            origins = pal.origins(code)
            menu = "BIN/MENU.OVL"
            layouts.append((origins[menu], gaps[menu][-1][0]))
            self.assertEqual(origins[menu], origins["BIN/MOVIE.OVL"])
            self.assertEqual(sum(r["size"] for r in code if r["name"] in pal.LEGACY), 3000)
            self.assertEqual(len({r["name"] for r in tracked}), len(tracked))
            self.assertEqual(sum(r["size"] for r in tracked), 128850)
        self.assertEqual(layouts[0][0], layouts[1][0])
        self.assertEqual(layouts[1][1] - layouts[0][1], 0x48)

    def test_inconsistent_offset_cannot_create_a_second_base(self):
        row = dict(target_file="BIN/MENU.OVL", address="0x104", target_file_offset="0x4")
        with self.assertRaisesRegex(ValueError, "Inconsistent load base"):
            pal.origins([row, dict(row, address="0x108")])

    def test_module_flags_must_match_the_tracked_mission_owner(self):
        build = pal.regional.build_entry("pal-e-1.0")
        rows = pal.mission_matches.expand(build, pal.regional.overlay_inventory(build))
        row = next(r for r in rows if r.get("compiler_extra_flags"))
        with self.assertRaisesRegex(ValueError, "Unverified compiler flags"):
            pal.verify.compile_object(dict(row, compiler_extra_flags=["-O0"]))

    def test_only_closed_transitive_providers_enter_an_overlay_link(self):
        support = [unit("leaf", 4), unit("helper", 8, {"leaf": 4}), unit("unused", 12)]
        local = [unit("caller", 16, {"alias": 8}), unit("missing", 20, {"unowned": 32}),
                 unit("blocked", 24, {"missing": 20})]
        roots, group, aliases, _, missing = pal.select(
            local, support, {u.name: "BIN/TITLE.OVL" for u in local})
        self.assertEqual([r.name for r in roots], ["caller"])
        self.assertEqual({r.name for r in group}, {"caller", "leaf", "helper"})
        self.assertEqual(aliases, {"alias": "helper"})
        self.assertEqual(missing, {"unowned": 32})

    def test_data_needs_complete_same_bank_coverage_and_its_own_pin(self):
        data = b"abcdefgh"
        row = dict(name="parent", address=4, size=8, target_file="MENU", target_sha256=pal.c.digest(data))
        first, second = unit("a", 4, section=".data"), unit("b", 8, section=".rodata")
        targets = {"a": "MENU", "b": "MOVIE"}

        def measured():
            return pal.covered_data([row], [first, second], targets, {"MENU": data}, {"MENU": 4})

        self.assertEqual(measured(), {})
        targets["b"] = "MENU"
        self.assertEqual(measured(), {"parent": 8})
        row["target_sha256"] = pal.c.digest(data[::-1])
        with self.assertRaisesRegex(ValueError, "Invalid linked allocation"):
            measured()

    def test_adjacent_input_uses_the_linker_cursor(self):
        units = [unit("a", 4), unit("b", 8), unit("c", 24)]
        with TemporaryDirectory() as tmp, patch.object(pal.c.subprocess, "run"):
            out = Path(tmp)
            pal.c.link(out, units, {}, "pal", gp=100, pack_runs=True)
            script = (out / "pal.ld").read_text()
            self.assertIn(".text.b . :", script)
            self.assertIn(".text.c 0x18 :", script)
            pal.c.link(out, units, {}, "us")
            self.assertIn(".text.b 0x8 :", (out / "us.ld").read_text())
