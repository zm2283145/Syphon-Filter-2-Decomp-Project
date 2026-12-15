import sys
import struct
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "link"))
import combined
import completion


def unit(name, address, refs, section=".text"):
    return combined.Unit(name, Path(name + ".o"), {section: (address, 4, "")},
                         {name: address}, refs, 0)


class CombinedLinkTests(unittest.TestCase):
    def test_archive_origins_reject_gaps_and_nonzero_alignment(self):
        blocks = [("AMGA.TIM", i * 20, 20) for i in range(87)]
        with patch.object(combined.hog, "parse", return_value=(0, blocks)), \
                patch.object(combined.psximg, "parse_tim", return_value={"size": 20}):
            with self.assertRaisesRegex(ValueError, "archive alignment"):
                combined.archive_origins(bytes(1740) + b"\1\0\0\0", 0, 0)
            blocks[0] = ("AMGA.TIM", 0, 24)
            with self.assertRaisesRegex(ValueError, "TIM extent"):
                combined.archive_origins(bytes(1744), 0, 0)

    def test_title_views_retain_each_pointer_even_for_repeated_callbacks(self):
        def data(*relocations, payload=bytes(64)):
            return {"sections": [{"name": ".data", "data": payload},
                                 {"name": ".rel.data", "data": b"".join(
                                     struct.pack("<II", pos, info) for pos, info in relocations)}],
                    "symbols": [{}, {"name": "leave"}, {"name": "update"}]}
        original = data((28, 0x102), (60, 0x102))
        combined.verify_title_data(original, data((60, 0x102), (28, 0x102)), 64)
        for changed in [data((28, 0x102)), data((28, 0x102), (60, 0x202)),
                        data((28, 0x102), (60, 0x104)), data((28, 0x102), (64, 0x102)),
                        data((28, 0x102), (60, 0x102), payload=bytes(63) + b"X")]:
            with self.assertRaisesRegex(ValueError, "TITLE"):
                combined.verify_title_data(original, changed, 64)

    def test_subdivision_stride_alone_does_not_prove_capacity(self):
        count, array = "D_8011F4D8", "D_80121340"
        reader = unit("sf_func_80013E9C", 0, {count: combined.GP + 0x874, array: 0x80121340})
        writer = unit("EGSDisplaySortSector", 0, {})
        writer.parts[".text"] = (0, 6172, "")
        reset = unit("EGSDisplaySort", 0, {count: combined.GP + 0x874})
        runtime = unit("runtime", 0, {})
        runtime.parts = {".bss." + count: (0x8011F4D8, 4, None)}
        image = bytearray(6172)
        struct.pack_into("<4I", image, 0x118C, 0x3C088012, 0x8D08F4D8, 0x3C0B8012, 0x256B1340)
        struct.pack_into("<5I", image, 0x11A4, 0x2901005F, 0x1020FEFF, 0x00085140, 0x11A00003, 0x016A5820)
        images = (bytes(image), image)
        image[0x11A4] += 1
        for capacity, error in ((96, "layout"), (95, "EGSDisplaySortSector")):
            runtime.parts[".bss." + array] = (0x80121340, capacity * 32, None)
            with self.assertRaisesRegex(ValueError, error):
                combined.verify_subdivisions([reader, writer, reset], runtime, images, 0)

    def test_loader_names_require_their_own_verified_origin(self):
        strings = unit("strings", 0x80158878, {}, ".rodata")
        heap = unit("heap", 100, {"sf2_static_chunk_start": 0x80158878})
        self.assertEqual(combined.resolve([strings, heap])[-1], heap.references)
        runtime = unit("runtime", 200, {}, ".bss")
        runtime.definitions.update(heap.references)
        other = unit("other", 300, {"unknown": 0x80158878})
        self.assertEqual(combined.resolve([runtime, heap, other])[-1], other.references)
        heap.references["sf2_static_chunk_start"] += 4
        self.assertIn("sf2_static_chunk_start", combined.resolve([runtime, heap])[2])

    def test_init_size_requires_both_extent_and_absolute_reference(self):
        bounds = (0x80168AA8, 0x8016A408)
        uses = {"D_00011B90": {0x11B90}}
        self.assertEqual(combined.loader_symbols("INIT", uses, bounds), {"D_00011B90": 0x11B90})
        with self.assertRaisesRegex(ValueError, "load extent"):
            combined.loader_symbols("INIT", uses, (bounds[0], bounds[1] - 4))
        with self.assertRaisesRegex(ValueError, "loader references"):
            combined.loader_symbols("INIT", {}, bounds)

    def test_init_globals_require_unique_references_and_correct_main_neighbors(self):
        uses = {"gCASActionData": {100}, "gCASAnimData": {104},
                "npcVisibilityDistance": {200}, "D_8011F870": {204}, "D_8011F874": {208},
                "msggameDamageSenderID": {212}, "generatedIDTick": {300}, "D_8011F89C": {304},
                "npcGenSlotInc": {308}, "gVRAMMap": {400}, "gTexturePageMap": {1456},
                "terrainHogName": {1520}, "D_80136BB4": {1560}, "gStreamReqs": {1600}}
        combined.verify_init_globals(uses)
        for name, addresses in uses.items():
            for bad in (set(), {None}, {next(iter(addresses)) + 4}, addresses | {0}):
                with self.subTest(name=name, bad=bad), self.assertRaises(ValueError):
                    combined.verify_init_globals(uses | {name: bad})

    def test_menu_storage_requires_active_internal_anchors_and_both_suffixes(self):
        uses = {"MenuSource_8014B128": {0}, "mSelectionRect": {0x90},
                "mPrevMenuModes": {0x260}, "mMenuStringTable": {0x3b0}}
        combined.verify_storage_anchors("MENU", uses, (0, 0x588))
        uses["mSelectionRect"].add(0x94)
        with self.assertRaisesRegex(ValueError, "storage anchors"):
            combined.verify_storage_anchors("MENU", uses, (0, 0x588))
        scope = {"confirmed_bss": [dict(file="MENU.OVL", start=1, end=3)]}
        with patch.object(combined, "config", return_value=scope):
            with self.assertRaisesRegex(ValueError, "zero suffix"):
                combined.overlay_storage("MENU", [bytes(3), b"\0\0x"], 0)

    def test_pickup_retarget_requires_both_original_pairs(self):
        text = bytearray(256)
        rels = bytearray()
        elf = {"sections": [dict(name=".text", type=1, data=text),
                            dict(name=".rel.text", type=9, data=rels)]}
        for offset in (136, 160):
            struct.pack_into("<II", text, offset, 0x3C080000, 0x25083974)
            rels.extend(struct.pack("<IIII", offset, 0x105, offset + 4, 0x106))
        self.assertEqual(combined.pickup_queue_refs(elf, 1), [140, 164])
        text[164] ^= 1
        with self.assertRaisesRegex(ValueError, "addend"):
            combined.pickup_queue_refs(elf, 1)
        del rels[-8:]
        with self.assertRaisesRegex(ValueError, "relocations"):
            combined.pickup_queue_refs(elf, 1)

    def test_patch_storage_must_end_at_patch_entry(self):
        patch_unit = unit("_Patch1", 152, {"_patch1Array": 100})
        region = dict(start="0x64", end="0x94", size=48, sha256=combined.digest(bytes(48)))
        with patch.object(combined, "config", return_value={"ranges": [region]}):
            with self.assertRaisesRegex(ValueError, "Invalid _patch1Array"):
                combined.patch_storage(Path("."), [patch_unit])

    def test_dispatch_descriptors_follow_padded_names_and_exclude_scenery(self):
        header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0)
        first = header + b"OBJ_GEN\0"
        second = header + b"OBJ_RAIN\0\0\0\0"
        modules = ["OBJ_SCEN", "OBJ_GEN", "OBJ_RAIN"]
        fields = combined.dispatch_views(bytes(32) + first + second, modules)
        self.assertIn("OBJ_RAIN_descriptor, D_80108AF0, 64, 36", fields)
        for records in (first, first + first, first + second[:-1] + b"x", first + bytes(36)):
            with self.assertRaises(ValueError):
                combined.dispatch_views(bytes(32) + records, modules)

    def test_overlay_caller_needs_selected_provider_at_recorded_destination(self):
        for target, callers in combined.REVERSE_CALLS.items():
            for name, exports in callers.items():
                caller = dict(parts={".text": (100, 4, "")}, references=dict.fromkeys(exports, 200))
                main = dict(objects_by_name={name: caller}, closed_objects=[], closed_sections={".text": 0})
                objects = {symbol: dict(definitions={symbol: 200}) for symbol in exports}
                overlay = dict(target=target, reverse_main=[name], support_objects=[name],
                               objects_by_name={name: caller, **objects})
                for export in exports:
                    overlay["closed_objects"] = [s for s in exports if s != export]
                    with self.assertRaisesRegex(ValueError, f"Invalid {target}"):
                        combined.include_overlay_callers(main, overlay)
                    overlay["closed_objects"] = list(exports)
                    objects[export]["definitions"][export] += 4
                    with self.assertRaisesRegex(ValueError, f"Invalid {target}"):
                        combined.include_overlay_callers(main, overlay)
                    objects[export]["definitions"][export] -= 4
                self.assertEqual(main["closed_objects"], [])

    def test_playback_rejects_other_banks_and_unrelated_callers(self):
        with self.assertRaisesRegex(ValueError, "bank"):
            combined.playback_calls(([], [], 0), {"target": "MENU"}, {})
        wrong = unit("other", 0x8002C188, {"MovieSetStreamBufferNumSectors": 0x80142E50})
        with self.assertRaisesRegex(ValueError, "playback edge"):
            combined.playback_calls(([wrong], [], 0), {"target": "MOVIE"}, {})

    def test_assembly_cache_keeps_pristine_objects_and_rejects_corruption(self):
        with TemporaryDirectory() as tmp, patch.object(combined, "BUILD", Path(tmp)), \
                patch.object(combined, "assembler_key", b"compiler"), \
                patch.object(combined.subprocess, "run") as assemble:
            output = Path(tmp) / "working.o"
            assemble.side_effect = lambda cmd, input, check: output.write_bytes(input)
            combined.assemble_sdk("first", output)
            output.write_bytes(b"renamed")
            combined.assemble_sdk("first", output)
            self.assertEqual(output.read_bytes(), b"first")
            assemble.assert_called_once()
            combined.assemble_sdk("second", output)
            self.assertEqual(output.read_bytes(), b"second")
            for entry in (Path(tmp) / "combined" / "asm-cache").iterdir():
                entry.write_bytes(b"broken")
            with self.assertRaisesRegex(ValueError, "Corrupt"):
                combined.assemble_sdk("second", output)

    def test_joint_cycle_requires_real_callback_and_every_dependency(self):
        table = unit("table", 100, {"callback": 200}, ".data")
        post = unit("post", 104, {"table": 100})
        callback = unit("init", 200, {"post": 104})
        selected, aliases = combined.joint_group([table, post], [callback])
        self.assertEqual(selected, [table, post, callback])
        self.assertEqual(aliases, {"callback": "init"})
        callback.references["missing"] = 300
        independent = unit("other", 108, {})
        selected, _ = combined.joint_group([table, post, independent], [callback])
        self.assertEqual(selected, [independent])

    def test_joint_group_rejects_coincident_overlay_data_address(self):
        heap = unit("heap", 100, {"heapStart": 200})
        strings = unit("strings", 200, {}, ".rodata")
        selected, aliases = combined.joint_group([heap], [strings])
        self.assertEqual(selected, [strings])
        self.assertNotIn("heapStart", aliases)

    def test_movie_keeps_its_local_card_callback(self):
        card = unit("MemCardCallback", 100, {})
        stream = unit("StUnSetRing", 200, {"DsReadyCallback": 100})
        movie = [unit("MemCardCallback", 300, {}), unit("caller", 400, {"StUnSetRing": 200})]
        with patch.object(Path, "read_bytes", return_value=b""), patch.object(Path, "write_bytes"), \
                patch.object(combined, "rename_symbols") as rename:
            imported = combined.main_dependencies(Path("out"), movie, [card, stream])
            rename.assert_called_once_with(imported[0].path, {"MemCardCallback": "DsReadyCallback"}, defined=True)
            self.assertEqual(imported[0].definitions, {"DsReadyCallback": 100})
            self.assertEqual(card.definitions, {"MemCardCallback": 100})
            self.assertEqual(combined.resolve(movie + imported)[1:], ({}, {}, {}, {}))
            stream.references["MemCardCallback"] = 100
            with self.assertRaisesRegex(ValueError, "Ambiguous MAIN"):
                combined.main_dependencies(Path("out"), movie, [card, stream])

    def test_private_cdread_callback_uses_its_own_start(self):
        name = "LIBCD_CDREAD_private"
        expr = ("secbase", 2)
        patches = [(0, 0x52, expr), (4, 0x54, expr)]
        for low in (0, 4):
            routine = struct.pack("<II", 0x3C040000, 0x24840000 | low), patches, {}, {1: (name, 2, 0)}
            result = combined.sdk_assembly(name, routine, {})
            if low:
                self.assertIsNone(result)
            else:
                self.assertIn(f"addiu $4, $4, %lo({name})", result[0])
                self.assertEqual(result[1], {})

    def test_callback_fingerprint_requires_aligned_unmodified_pointer(self):
        owner = unit("D_8011CE58", 100, {"handler": 200}, ".data")
        data = dict(name=".data", data=bytes(4))
        rel = dict(name=".rel.data", data=struct.pack("<II", 0, 2))
        elf = dict(sections=[data, rel], symbols=[dict(name="handler")])
        args = owner, elf, ".data", owner.name, 104
        self.assertEqual(combined.declaration_fingerprint(*args),
                         (combined.digest(struct.pack("<I", 200)), {0: "handler"}))
        self.assertEqual(data["data"], bytes(4))
        for offset, kind, addend in [(1, 2, 0), (0, 4, 0), (0, 2, 4)]:
            rel["data"] = struct.pack("<II", offset, kind)
            data["data"] = struct.pack("<I", addend)
            with self.assertRaisesRegex(ValueError, "relocated declaration"):
                combined.declaration_fingerprint(*args)

    def test_cas_sequence_fingerprint_keeps_neighboring_callbacks_out(self):
        owner = combined.Unit("MainDataCASLists", Path("cas.o"), {".data": (100, 8, "")},
                              {"gCASAnimSeqList": 100, "gCASFuncList": 104}, {"sequence": 200}, 0)
        original = {
            "sections": [
                dict(name=".data", data=bytes(8)),
                dict(name=".rel.data", data=struct.pack("<IIII", 0, 2, 4, 258)),
            ],
            "symbols": [dict(name="sequence"), dict(name="unavailableCallback")],
        }
        self.assertEqual(combined.declaration_fingerprint(owner, original, ".data", "gCASAnimSeqList", 104),
                         (combined.digest(struct.pack("<I", 200)), {0: "sequence"}))
        with self.assertRaisesRegex(ValueError, "relocated declaration"):
            combined.declaration_fingerprint(owner, original, ".data", "gCASAnimSeqList", 108)

    def test_title_tally_fingerprint_keeps_main_and_title_relocations(self):
        names = ("arenaLoaded", "format", "arenaNames", "playerLoaded", "modelNames")
        words = (0, 0, 0, 0, 20, 0, 0, 0, 40, 28)
        destinations = (0x801565D4, 0x8014C0C4, 0x8010C8D0, 0x801565DC, 0x8015655C)
        slots = {0: 0, 4: 1, 8: 2, 20: 3, 24: 1, 28: 4}
        start = 0x8014C09C
        owner = combined.Unit("TitleRdata_00008", Path("title.o"),
                              {".rodata": (start - 4, 48, "")},
                              {"D_8014C09C": start}, dict(zip(names, destinations)), 0)
        original = {
            "sections": [
                dict(name=".rodata", data=struct.pack("<12I", 0, *words, 0)),
                dict(name=".rel.rodata", data=b"".join(
                    struct.pack("<II", 4 + off, index << 8 | 2) for off, index in slots.items())),
            ],
            "symbols": [dict(name=name) for name in names],
        }
        linked = tuple(destinations[slots[i * 4]] if i * 4 in slots else word
                       for i, word in enumerate(words))
        self.assertEqual(combined.declaration_fingerprint(
            owner, original, ".rodata", "D_8014C09C", start + 40),
            (combined.digest(struct.pack("<10I", *linked)), {off: names[i] for off, i in slots.items()}))

    def test_internal_helper_must_stay_within_export(self):
        expr = (("op", 44), ("const", 128), ("secbase", 2))
        exports = {1: ("caller", 2, 0), 2: ("owner", 2, 100), 3: ("next", 2, 140)}
        routine = struct.pack("<I", 0x0C000020), [(0, 0x4A, expr)], {}, exports
        args = "caller", routine, {"owner": 200}
        refs = {expr: ("owner", 28, 128)}
        self.assertIn("jal owner+28\n", combined.sdk_assembly(*args, section_refs=refs)[0])
        exports[3] = ("next", 2, 128)
        self.assertIsNone(combined.sdk_assembly(*args, section_refs=refs))
        del exports[3]
        self.assertIsNone(combined.sdk_assembly(*args, section_refs=refs))
        self.assertIsNone(combined.sdk_assembly(*args, section_refs=refs, text_end=128))
        self.assertIn("jal owner+28\n", combined.sdk_assembly(*args, section_refs=refs, text_end=132)[0])

    def test_switch_offsets_use_module_origin_and_compiled_table_position(self):
        row = dict(address="0x80010000", module="PADENTRY")
        table = SimpleNamespace(data=struct.pack("<I", 752),
                                patches=[(0, 16, (("op", 44), ("const", 752), ("secbase", 0xF002)))])
        entries = {4: "L_80010080"}
        self.assertEqual(combined.switch_labels(row, table, entries, 4, 624), {128: "L_80010080"})
        for bias, origin in [(0, 624), (4, 0)]:
            with self.assertRaisesRegex(ValueError, "jump table"):
                combined.switch_labels(row, table, entries, bias, origin)

    def test_local_callback_address_stays_inside_original_export(self):
        def translate(offset, field, external=False):
            expr = (("op", 44), ("const", offset), ("secbase", 2))
            code = struct.pack("<II", 0x3C030000, 0x24630000 | field)
            routine = code, [(0, 0x52, expr), (4, 0x54, expr)], {}, {1: ("entry", 2, 100)}
            refs = {expr: ("callback", 0, offset)} if external else {}
            return combined.sdk_assembly("entry", routine, {"callback": 200}, section_refs=refs)

        asm, bindings = translate(104, 104)
        self.assertIn("%hi(entry+4)", asm)
        self.assertIn("%lo(entry+4)", asm)
        self.assertEqual(bindings, {})
        self.assertEqual(translate(108, 108, external=True)[1], {"callback": "0xc8"})
        for offset, field in [(96, 96), (102, 102), (108, 108), (104, 100)]:
            self.assertIsNone(translate(offset, field))

    def test_cd_prefix_requires_unmodified_jal_and_interrupt_owner(self):
        expr = ("secbase", 0xF002)
        exports = {1: ("CD_sync", 0xF002, 1372)}
        refs = {expr: ("CdBiosReadInterrupt", 0, 0)}

        def translate(word, definitions):
            routine = (struct.pack("<I", word), [(0, 0x4A, expr)], {}, exports)
            return combined.sdk_assembly("CD_sync", routine, definitions, section_refs=refs)

        owner = {"CdBiosReadInterrupt": 100}
        self.assertIn("jal CdBiosReadInterrupt\n", translate(0x0C000000, owner)[0])
        self.assertIsNone(translate(0x0C000001, owner))
        self.assertIsNone(translate(0x08000000, owner))
        self.assertIsNone(translate(0x0C000000, {}))
        refs[expr] = ("other", 0, 0)
        self.assertIsNone(translate(0x0C000000, {"other": 100}))

    def test_vsync_binds_counter_fields_but_not_archive_version_tag(self):
        owner = unit("D_80117D70", 100, {}, ".data")
        owner.parts[".data"] = (100, 40, "")
        owner.definitions["Hcount"] = 124
        counter = (("op", 44), ("const", 16), ("secbase", 0xF003))
        data = SimpleNamespace(name=".data", data=b"archivet" + bytes(24), patches=[])
        module = SimpleNamespace(
            xdefs={1: ("Hcount", 0xF003, 16)},
            sections={0xF001: SimpleNamespace(data=bytes(16)),
                      0xF002: SimpleNamespace(data=bytes(528), patches=[
                          (0, 82, ("secbase", 0xF003)), (4, 84, counter)]),
                      0xF003: data})
        sections = [{"name": ".data", "data": bytes(40)}]
        with patch.object(combined, "read_elf", return_value={"sections": sections}):
            self.assertEqual(combined.sdk_data_refs(module, owner, "D_80117D70", 16, 24),
                             {counter: ("D_80117D70", 24, 560)})
            data.data = data.data[:16] + b"\x01" + data.data[17:]
            with self.assertRaisesRegex(ValueError, "Unverified SDK data"):
                combined.sdk_data_refs(module, owner, "D_80117D70", 16, 24)

    def test_sdk_data_view_excludes_neighbors_and_relocated_storage(self):
        owner = unit("GEnv", 100, {}, ".data")
        expr = (("op", 44), ("const", 6), ("secbase", 0xF003))
        data = SimpleNamespace(name=".data", data=b"skipview", patches=[(0, 16, ())])
        module = SimpleNamespace(
            xdefs={1: ("GEnv", 0xF003, 4), 2: ("_qin", 0xF003, 8)},
            sections={0xF001: SimpleNamespace(data=bytes(12)),
                      0xF002: SimpleNamespace(data=bytes(8), patches=[
                          (0, 82, ("secbase", 0xF003)), (4, 84, expr)]),
                      0xF003: data})
        sections = [{"name": ".data", "data": b"view"}]
        with patch.object(combined, "read_elf", return_value={"sections": sections}):
            self.assertEqual(combined.sdk_data_refs(module, owner, "GEnv", 0, 4),
                             {expr: ("GEnv", 2, 26)})
            data.patches.append((4, 16, ()))
            with self.assertRaisesRegex(ValueError, "Unverified SDK data"):
                combined.sdk_data_refs(module, owner, "GEnv", 0, 4)
            data.patches.pop()
            sections.append({"name": ".rel.data", "data": struct.pack("<II", 0, 2)})
            with self.assertRaisesRegex(ValueError, "Unverified SDK data"):
                combined.sdk_data_refs(module, owner, "GEnv", 0, 4)

    def test_common_binding_requires_unique_archive_record_with_expected_width(self):
        exports = {4: ("state", 0xF006, None)}
        layout = {"state": (100, 2)}
        record = struct.pack("<BHHIB", 48, 4, 0xF006, 2, 5) + b"state"
        self.assertEqual(combined.common_bindings(record, exports, layout), {"state": 100})
        with self.assertRaisesRegex(ValueError, "common declaration"):
            combined.common_bindings(record, exports, {"state": (100, 4)})
        with self.assertRaisesRegex(ValueError, "common declaration"):
            combined.common_bindings(record * 2, exports, layout)

    def test_cross_export_jump_needs_original_section_and_exact_export_offset(self):
        expr = (("op", 44), ("const", 896), ("secbase", 2))
        exports = {1: ("start", 2, 208), 2: ("clear", 2, 896)}
        routine = (struct.pack("<I", 0x0C0000E0), [(0, 0x4A, expr)], {}, exports)
        refs = {expr: ("clear", 0, 896)}
        args = ("start", routine, {"clear": 100})
        asm, bindings = combined.sdk_assembly(*args, section_refs=refs)
        self.assertIn("jal clear\n", asm)
        self.assertEqual(bindings, {"clear": "0x64"})
        for invalid in [("clear", 2, 900), ("clear", 3, 896), ("other", 2, 896)]:
            exports[2] = invalid
            self.assertIsNone(combined.sdk_assembly(*args, section_refs=refs))

    def test_sdk_jump_uses_symbol_or_local_offset_not_retail_bits(self):
        patches = [(0, 0x4A, ("sym", 1)),
                   (4, 0x4A, (("op", 44), ("const", 16), ("secbase", 2)))]
        routine = (struct.pack("<II", 0x0C000000, 0x08000004), patches,
                   {1: "helper"}, {2: ("entry", 2, 12)})
        self.assertIsNone(combined.sdk_assembly("entry", routine, {}))
        asm, bindings = combined.sdk_assembly("entry", routine, {"helper": 100})
        self.assertIn("jal helper\nj entry+4", asm)
        self.assertEqual(bindings, {"helper": "0x64"})
        patches[1] = (4, 0x4A, (("op", 44), ("const", 16), ("secbase", 3)))
        self.assertIsNone(combined.sdk_assembly("entry", routine, {"helper": 100}))

    def test_sdk_signed_addends_must_agree_with_archive_fields(self):
        expr = (("op", 46), ("const", 8), ("sym", 1))
        patches = [(0, 0x52, expr), (4, 0x54, expr)]
        for low in (0xFFF8, 0):
            routine = (struct.pack("<II", 0x3C010000, 0x84220000 | low), patches,
                       {1: "table"}, {2: ("entry", 2, 0)})
            result = combined.sdk_assembly("entry", routine, {"table": 100})
            if low:
                self.assertIn("lh $2, %lo(table-8)($1)", result[0])
            else:
                self.assertIsNone(result)

    def test_sdk_section_base_requires_the_export_at_zero(self):
        expr = ("secbase", 3)
        exports = {1: ("ratan2", 2, 0), 2: ("ratan_tbl", 3, 0)}
        routine = (struct.pack("<II", 0x3C030000, 0x84630180),
                   [(0, 0x52, expr), (4, 0x54, expr)], {}, exports)
        definitions = {"ratan_tbl": 100}
        asm, bindings = combined.sdk_assembly("ratan2", routine, definitions)
        self.assertIn("lh $3, %lo(ratan_tbl)($3)", asm)
        self.assertEqual(bindings, {"ratan_tbl": "0x64"})
        exports[2] = ("ratan_tbl", 3, 4)
        self.assertIsNone(combined.sdk_assembly("ratan2", routine, definitions))

    def test_shared_helper_requires_an_actual_adjacent_export(self):
        patches = [(0, 0x4A, (("op", 44), ("const", 256), ("secbase", 2)))]
        exports = {1: ("VectorNormal", 2, 160), 2: ("VectorNormalSS", 2, 208)}
        routine = (struct.pack("<I", 0x0C000040), patches, {}, exports)
        self.assertIsNone(combined.sdk_assembly("VectorNormal", routine, {}))
        asm, bindings = combined.sdk_assembly("VectorNormal", routine, {"VectorNormalSS": 100})
        self.assertIn("jal VectorNormalSS+48", asm)
        self.assertEqual(bindings, {"VectorNormalSS": "0x64"})

    def test_positive_sdk_offset_is_preserved_on_address_and_store(self):
        expr = (("op", 44), ("const", 8), ("sym", 1))
        routine = (struct.pack("<IIII", 0x3C020000, 0x24420008, 0xAC430008, 0xA4430008),
                   [(0, 0x52, expr), (4, 0x54, expr), (8, 0x54, expr), (12, 0x54, expr)],
                   {1: "state"}, {2: ("entry", 2, 0)})
        asm, _ = combined.sdk_assembly("entry", routine, {"state": 80})
        self.assertIn("addiu $2, $2, %lo(state+8)\nsw $3, %lo(state+8)($2)\nsh $3, %lo(state+8)($2)", asm)

    def test_sdk_switch_labels_must_land_on_real_instructions(self):
        routine = (bytes(8), [], {}, {1: ("entry", 2, 0)})
        asm, _ = combined.sdk_assembly("entry", routine, {}, labels={4: "L_80010004"})
        self.assertIn(".word 0x0\n.globl L_80010004\nL_80010004:\n.word 0x0", asm)
        for offset in (2, 8):
            with self.assertRaisesRegex(ValueError, "switch target"):
                combined.sdk_assembly("entry", routine, {}, labels={offset: "L_80010004"})

    def test_only_whole_units_of_the_correct_kind_count(self):
        image = b"abcdefgh"
        plan = [dict(address=100 + i, name=str(i), kind="data", size=4,
                     recovered=True, target_sha256=combined.digest(image[i:i + 4])) for i in (0, 4)]
        spans = [(100, 106, "data"), (106, 108, "code")]
        self.assertEqual(completion.covered(plan, spans, image, 100), {"0"})
        adjacent = [(104, 106, "data"), (106, 108, "data")]
        self.assertEqual(completion.covered(plan, adjacent, image, 100), {"4"})
        self.assertFalse(completion.covered(plan, [(104, 105, "data"), adjacent[1]], image, 100))
        with self.assertRaisesRegex(ValueError, "Overlapping"):
            completion.covered(plan, spans + adjacent, image, 100)
        with self.assertRaisesRegex(ValueError, "allocation"):
            completion.covered(plan, spans, b"mismatch", 100)

    def test_verified_main_declaration_can_complete_but_not_replace_a_switch(self):
        image = b"abcdefgh"
        plan = [dict(address=100, name="switch", kind="data", size=8,
                     recovered=True, target_sha256=combined.digest(image))]
        audit = dict(target="MAIN", image_base=100, closed_objects=["function"],
                     support_objects=["word"], objects_by_name={
                         "function": dict(parts={".rodata": (104, 4, "")}),
                         "word": dict(parts={".rodata": (100, 4, "")})})
        with patch.object(completion.bytematch, "expected_units", return_value=[]), \
                patch.object(completion, "expected_main_data_units", return_value=plan):
            self.assertEqual(completion.linked_units(audit, image, {}), {"switch"})
            audit["objects_by_name"]["word"]["parts"] = {".bss.word": (100, 4, "")}
            self.assertFalse(completion.linked_units(audit, image, {}))

    def test_movie_switch_requires_local_declarations_not_main_imports(self):
        image = b"abcdefghijkl"
        plan = [dict(file="BIN/MOVIE.OVL", file_offset=0, name="table", kind="data", size=12,
                     recovered=True, target_sha256=combined.digest(image))]
        left, right = "MovieRdata_00008.D_80142158", "MovieRdata_00008.D_801422CC"
        audit = dict(target="MOVIE", image_base=100, closed_objects=["callback"],
                     support_objects=[left, "main"], objects_by_name={
                         "callback": dict(parts={".rodata": (104, 4, "")}),
                         left: dict(parts={".rodata": (100, 4, "")}),
                         right: dict(parts={".rodata": (108, 4, "")}),
                         "main": dict(parts={".rodata": (108, 4, "")})})
        with patch.object(completion, "expected_overlay_units", return_value=plan):
            self.assertFalse(completion.linked_units(audit, image, {}))
            audit["support_objects"].append(right)
            self.assertEqual(completion.linked_units(audit, image, {}), {"table"})

    def test_category_membership_does_not_multiply_link_credit(self):
        def row(name):
            return dict(name=name, measures=dict(total_code="8", matched_code="8"),
                        metadata=dict(progress_categories=["main", "sdk"]))

        report = dict(units=[row("a"), row("b")], categories=[dict(row(k), id=k) for k in ("main", "sdk")],
                      measures=dict(total_code="16", matched_code="16"))
        completion.apply(report, {"a"})
        self.assertEqual(report["measures"]["complete_code_percent"], 50)
        self.assertEqual([c["measures"]["complete_code"] for c in report["categories"]], ["8", "8"])
        completion.apply(report, {"b"})
        self.assertNotIn("complete", report["units"][0]["metadata"])
        self.assertEqual(report["measures"]["complete_units"], 1)

    def test_dependency_closure_preserves_cycles_but_not_external_addresses(self):
        units = [unit("a", 4, {"b": 8}), unit("b", 8, {"alias_a": 4}),
                 unit("c", 12, {"missing": 20}), unit("d", 16, {"c": 12})]
        owners, _, conflicts, aliases, missing = combined.resolve(units)
        self.assertEqual(aliases, {"alias_a": "a"})
        self.assertEqual(missing, {"missing": 20})
        self.assertEqual(combined.select_group(units, owners, conflicts, aliases, missing), units[:2])

    def test_conflicting_bindings_do_not_silently_pick_one_definition(self):
        units = [unit("a", 4, {"same": 12}), unit("b", 8, {"same": 16}), unit("same", 12, {})]
        owners, _, conflicts, aliases, missing = combined.resolve(units)
        self.assertEqual(conflicts, {"same": [12, 16]})
        self.assertEqual(combined.select_group(units, owners, conflicts, aliases, missing), units[2:])

    def test_overlapping_table_is_not_counted_twice_or_left_as_dependency(self):
        code = unit("switch", 4, {})
        code.parts[".rodata"] = (16, 4, "")
        mirror = unit("table", 16, {}, ".rodata")
        caller = unit("caller", 12, {"table": 16})
        units = [code, mirror, caller]
        owners, _, conflicts, aliases, missing = combined.resolve(units)
        self.assertEqual(combined.select_group(units, owners, conflicts, aliases, missing), [code])

    def test_requires_second_disc_and_rejects_unresolved_output_relocations(self):
        data = b"test"
        section = dict(name=".data.u1", address=100, size=4, type=1, flags=3, data=data)
        expected = {section["name"]: ("sample", (100, 4, combined.digest(data)))}
        elf = {"type": 2, "sections": [section]}
        with patch.object(combined, "read_elf", return_value=elf):
            self.assertEqual(combined.check_link(None, expected, [data, data], 100), {".data": 4})
            for images in ([data], [data, b"diff"]):
                with self.assertRaises(ValueError):
                    combined.check_link(None, expected, images, 100)
            elf["sections"].append(dict(type=9, size=8))
            with self.assertRaisesRegex(ValueError, "relocations"):
                combined.check_link(None, expected, [data, data], 100)

    def test_bss_requires_a_real_owner_and_receives_no_byte_credit(self):
        start = combined.BSS[0]
        section = dict(name=".bss.state.runtime", address=start, size=4, type=8, flags=3)
        expected = {section["name"]: ("runtime", (start, 4, None))}
        owner = dict(name="state", value=start, size=4, binding=1, section=1)
        elf = dict(type=2, symbols=[owner], sections=[dict(type=0, flags=0), section])
        with patch.object(combined, "read_elf", return_value=elf):
            self.assertEqual(combined.check_link(None, expected, [b"", b""], 0), {})
            owner["section"] = 0
            with self.assertRaisesRegex(ValueError, "BSS"):
                combined.check_link(None, expected, [b"", b""], 0)

    def test_overlay_bss_cannot_use_main_or_cross_its_own_boundary(self):
        start = 0x80147710
        section = dict(name=".bss.state.movie_runtime", address=start, size=4, type=8, flags=3)
        expected = {section["name"]: ("movie_runtime", (start, 4, None))}
        owner = dict(name="state", value=start, size=4, binding=1, section=1)
        elf = dict(type=2, symbols=[owner], sections=[dict(type=0, flags=0), section])
        with patch.object(combined, "read_elf", return_value=elf):
            args = (None, expected, [b"", b""], 0)
            self.assertEqual(combined.check_link(*args, overlay_bss=(start, start + 4)), {})
            for bounds in (None, combined.BSS, (start, start + 3)):
                with self.assertRaisesRegex(ValueError, "BSS"):
                    combined.check_link(*args, overlay_bss=bounds)
            expected[section["name"]] = ("runtime", (start, 4, None))
            with self.assertRaisesRegex(ValueError, "BSS"):
                combined.check_link(*args, overlay_bss=(start, start + 4))
