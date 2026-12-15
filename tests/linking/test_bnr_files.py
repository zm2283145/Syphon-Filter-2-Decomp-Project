import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parents[2] / d) for d in ("link", "tools")]
import bnr_files as files
from dispatch_banks import Witness


class BnrFileTests(unittest.TestCase):
    def test_function_needs_a_real_section_and_complete_named_symbol(self):
        unit = dict(parts={".text": (0x80180000, 4, files.c.digest(b"abcd"))},
                    definitions={"entry": 0x80180000})
        symbol = dict(name="entry", binding=1, value=0x80180000, size=4, section=1, type=2)
        section = dict(name=".text.root", address=0x80180000, size=4, type=1,
                       flags=6, data=b"abcd")

        def checked(symbols, part=section):
            proof = files.index(dict(type=2, symbols=symbols, sections=[dict(type=0), part]))
            return files.section(proof, "entry", unit, ".text")

        self.assertEqual(checked([symbol]), (0x80180000, b"abcd", "code"))
        for change in (dict(binding=0), dict(value=0x80180004), dict(section=0xFFF1),
                       dict(type=1), dict(name="other"), dict(size=3)):
            with self.assertRaisesRegex(ValueError, "section owner"):
                checked([symbol | change])
        with self.assertRaisesRegex(ValueError, "section owner"):
            checked([symbol, symbol])
        for change in (dict(flags=2), dict(data=b"abcd" * 2), dict(type=8)):
            with self.assertRaisesRegex(ValueError, "allocation"):
                checked([symbol], section | change)

    def test_isolated_body_requires_the_compiled_symbol_and_zero_padding(self):
        name, address, body = "OBJ_SCEN_05C0", 0x801805C0, b"abcdefgh"
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp) / files.c.unit_dir(name)

            def write(filename="function.elf", data=body, pad=bytes(8), base=address, owner=name):
                files.c.write_text_elf(directory / filename, data + pad, base,
                                       functions=[(owner, 0, len(data))])

            def extract():
                return files.isolated(Path(tmp), name, address, len(body), files.c.digest(body))

            write("target.elf")
            with self.assertRaises(FileNotFoundError):
                extract()
            write()
            self.assertEqual(extract(), (address, body, "code"))
            for changes in (dict(data=b"abcdefgh" + bytes(4), pad=bytes(4)),
                            dict(data=b"ABCDEFGH"), dict(base=address + 4),
                            dict(owner="other"), dict(pad=bytes(24)), dict(pad=b"x" * 8)):
                write(**changes)
                with self.assertRaises(ValueError):
                    extract()

    def test_class_table_must_use_the_linked_descriptors(self):
        base = 0x80108B10
        names = [f"OBJ_{i:03d}" for i in range(37)]
        inventory = {"BNR/" + name + ".BNR" for name in names}
        header = struct.pack("<6I", 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0)
        raw = b"".join(header + name.encode() + bytes(1) for name in names)
        slots = [base + i % 37 * 32 for i in range(104)] + [0] * 28
        slots[113] = 0x800C2A24
        desc = dict(name=".rodata.modules", type=1, address=base, data=raw)
        table = dict(name=".data.table", type=1, address=0x8010C3D4, size=528)
        resident = dict(address=slots[113], flags=6)
        symbols = {"gDispatchFunctions": [dict(section=2, value=table["address"])],
                   "RELOC_OBJ_SCEN": [dict(section=3, type=2, value=slots[113])]}
        for i, name in enumerate(names):
            symbols[name + "_descriptor"] = [dict(section=1, type=1, value=base + 32 * i, size=32)]

        def resolve():
            table["data"] = struct.pack("<132I", *slots)
            return files.class_modules((dict(sections=[{}, desc, table, resident]), symbols), inventory)

        self.assertEqual(resolve()[37], "BNR/OBJ_000.BNR")
        desc["data"] = raw[:24] + b"OBJ_BAD" + raw[31:]
        with self.assertRaisesRegex(ValueError, "descriptor"):
            resolve()
        desc["data"] = raw
        # Remove a resident class, target a descriptor interior, or orphan one module.
        for changes in ({113: base}, {0: base + 4}, {32: base, 69: base}):
            saved = slots.copy()
            for index, value in changes.items():
                slots[index] = value
            with self.assertRaises(ValueError):
                resolve()
            slots[:] = saved

    def test_presence_follows_placed_classes_and_generator_variants(self):
        classes = {1: "BNR/ONE.BNR", 2: "BNR/TWO.BNR", 3: "BNR/THREE.BNR"}
        one, two, three, scene = [(n + ".BNR", 0, b"") for n in ("ONE", "TWO", "THREE", "OBJ_SCEN")]

        def check(bank, copies):
            world = Witness(1, "FOG/" + bank + ".FOG", bank, "", 0, (1, 2, 3, 113),
                            (1, 1, 113), (2,), copies)
            return files.check_world(world, classes)

        self.assertEqual(check("TRAIN", (one, two, scene)), 2)
        for copies in ((one, scene), (one, two), (one, two, three, scene), (one, two, two, scene)):
            with self.assertRaisesRegex(ValueError, "BNR placement"):
                check("TRAIN2", copies)
        with self.assertRaisesRegex(ValueError, "BNR placement"):
            check("OTHER", (one, two, scene))

    def test_efx_requires_both_verified_banks(self):
        report = dict(file=files.efx_banks.MODULE, closed_objects=[files.efx_banks.ROOT],
                      bank_proofs=[dict(file=files.efx_banks.BANKS[0].file, linked=True)])
        with self.assertRaisesRegex(ValueError, "EFX bank"):
            list(files.proofs(report, None, None, {}))


if __name__ == "__main__":
    unittest.main()
