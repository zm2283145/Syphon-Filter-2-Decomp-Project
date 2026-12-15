import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "link"))
import bnr_files as files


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

    def test_efx_requires_both_verified_banks(self):
        report = dict(file=files.efx_banks.MODULE, closed_objects=[files.efx_banks.ROOT],
                      bank_proofs=[dict(file=files.efx_banks.BANKS[0].file, linked=True)])
        with self.assertRaisesRegex(ValueError, "EFX bank"):
            list(files.proofs(report, None, None, {}))


if __name__ == "__main__":
    unittest.main()
