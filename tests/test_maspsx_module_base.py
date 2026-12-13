import shutil
import subprocess
import tempfile
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
ADAPTER = ROOT / "tools" / "maspsx_adapter.py"
MASPSX = ROOT / "local" / "toolchain" / "maspsx" / "maspsx" / "__init__.py"

HEADER = "\t.text\n\t.align\t2\n\t.globl\tf\n\t.ent\tf\nf:\n\t.frame\t$sp,0,$31\n"
FOOTER = "\tj\t$31\n\t.end\tf\n"


def run_adapter(body, *flags):
    process = subprocess.run(
        ["python3", str(ADAPTER), "--aspsx-version=2.77", *flags],
        input=HEADER + body + FOOTER, capture_output=True, text=True, cwd=ROOT)
    return process


def instructions(output):
    lines = []
    for line in output.splitlines():
        text = line.split("#", 1)[0].strip()
        if text and not text.startswith(".") and not text.endswith(":"):
            lines.append(" ".join(text.split()))
    return lines


@unittest.skipUnless(MASPSX.exists(), "pinned maspsx checkout not present")
class ModuleBaseSymbolTests(unittest.TestCase):
    FLAG = "--module-base-symbols=MOD_D_11D8,MOD_D_2160,MOD_Func"

    def test_gas_reorder_rejects_mixed_modes(self):
        out = run_adapter("", "--gas-reorder", "--gas-indexed-loads")
        self.assertNotEqual(out.returncode, 0)
        self.assertIn("standalone assembler", out.stderr)

    @unittest.skipUnless(shutil.which("mipsel-linux-gnu-as"), "MIPS assembler required")
    def test_gas_reorder_move_and_delay_slot(self):
        with tempfile.TemporaryDirectory() as tmp:
            obj = Path(tmp) / "test.o"
            out = run_adapter("\tmove\t$2,$4\n", "--run-assembler", "--gas-reorder", "-o", str(obj))
            self.assertEqual(out.returncode, 0, out.stderr)
            subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text",
                            str(obj), str(obj.with_suffix(".bin"))], check=True)
            # jr ra followed by addu v0,a0,zero in the return delay slot.
            self.assertEqual(obj.with_suffix(".bin").read_bytes()[:8], bytes.fromhex("0800e00321108000"))

    def test_without_flag_module_symbols_stay_absolute(self):
        out = run_adapter("\tsb\t$3,MOD_D_11D8\n")
        self.assertEqual(out.returncode, 0, out.stderr)
        self.assertIn("sb $3,MOD_D_11D8", instructions(out.stdout))
        self.assertNotIn("$23", out.stdout)

    def test_direct_access_keeps_the_hi16_slot_as_nop(self):
        out = run_adapter("\tli\t$3,1\n\tsb\t$3,MOD_D_11D8\n\tsw\t$2,MOD_D_2160+4\n", self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        code = instructions(out.stdout)
        i = code.index("sb $3,%gp_rel(MOD_D_11D8)($23)")
        self.assertEqual(code[i - 1], "nop")
        j = code.index("sw $2,%gp_rel(MOD_D_2160+4)($23)")
        self.assertEqual(code[j - 1], "nop")

    def test_indexed_access_uses_base_plus_index_then_nop(self):
        out = run_adapter("\tlw\t$2,MOD_D_2160($6)\n\taddu\t$4,$4,$5\n", self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        code = instructions(out.stdout)
        i = code.index("addu $at,$23,$6")
        self.assertEqual(code[i + 1], "lw $2,%gp_rel(MOD_D_2160)($at)")
        self.assertEqual(code[i + 2], "nop")
        self.assertFalse(any(c.startswith("lui") for c in code))

    def test_indexed_load_reuses_existing_load_delay(self):
        out = run_adapter("\tlw\t$2,MOD_D_2160($6)\n\taddu\t$2,$2,$23\n", self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        code = instructions(out.stdout)
        i = code.index("lw $2,%gp_rel(MOD_D_2160)($at)")
        self.assertEqual(code[i + 1:i + 3], ["nop", "addu $2,$2,$23"])

    def test_indexed_store_uses_base_plus_index_then_nop(self):
        out = run_adapter("\tsw\t$16,MOD_D_2160($2)\n\taddu\t$4,$4,$5\n", self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        code = instructions(out.stdout)
        i = code.index("addu $at,$23,$2")
        self.assertEqual(code[i + 1], "sw $16,%gp_rel(MOD_D_2160)($at)")
        self.assertEqual(code[i + 2], "nop")
        self.assertFalse(any(c.startswith("lui") for c in code))

    def test_address_of_module_symbol_is_base_copy_plus_offset(self):
        out = run_adapter("\tla\t$4,MOD_Func\n", self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        code = instructions(out.stdout)
        i = code.index("addu $4,$23,$0")
        self.assertEqual(code[i + 1], "addiu $4,$4,%gp_rel(MOD_Func)")

    def test_other_symbols_are_untouched(self):
        out = run_adapter("\tlw\t$3,gGobjArray\n\tla\t$4,gOther\n", self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        code = instructions(out.stdout)
        self.assertIn("lw $3,gGobjArray", code)
        self.assertIn("la $4,gOther", code)
        self.assertNotIn("$23", out.stdout)

    def test_unsupported_uses_fail_closed(self):
        for body in ("\tlui\t$2,%hi(MOD_D_11D8)\n", "\taddiu\t$2,$2,MOD_D_11D8\n",
                     "\tlw\t$2,MOD_D_11D8-4\n"):
            out = run_adapter(body, self.FLAG)
            self.assertNotEqual(out.returncode, 0, body)

    def test_rejects_invalid_names(self):
        out = run_adapter("\tnop\n", "--module-base-symbols=MOD,1bad")
        self.assertNotEqual(out.returncode, 0)


@unittest.skipUnless(MASPSX.exists(), "pinned maspsx checkout not present")
class UnalignedLoadDelayTests(unittest.TestCase):
    def adapt(self, lines, enabled=True):
        flags = ["--unaligned-load-delay"] if enabled else []
        out = run_adapter("".join("\t" + line + "\n" for line in lines), *flags)
        self.assertEqual(out.returncode, 0, out.stderr)
        return instructions(out.stdout)[:-2]  # omit the fixture's jr and delay slot

    def test_real_gcc_packed_field_copy(self):
        load, store = "ulw $2,0($19)", "usw $2,0($22)"
        body = [load, "#nop", store]
        self.assertEqual(self.adapt(body, enabled=False), [load, store])
        self.assertEqual(self.adapt(body), [load, "nop", store])

    def test_consumers_of_unaligned_loads_and_stores(self):
        for load, use in (("ulw $5,8($8)", "addu $7,$5,$2"),
                          ("ulw $5,8($8)", "usw $2,4($5)"),
                          ("ulw $5,8($8)", "sw $5,0($9)"),
                          ("lw $5,4($8)", "usw $5,4($9)")):
            with self.subTest(load=load, use=use):
                self.assertEqual(self.adapt([load, use]), [load, "nop", use])

    def test_independent_or_already_scheduled_access(self):
        for body in (["ulw $2,0($19)", "usw $3,0($22)"],
                     ["ulw $2,0($19)", "ulw $3,4($19)", "usw $2,0($22)"],
                     ["ulw $2,0($19)", "nop", "usw $2,0($22)"]):
            with self.subTest(body=body):
                self.assertEqual(self.adapt(body), body)


@unittest.skipUnless(MASPSX.exists(), "pinned maspsx checkout not present")
class IndexedLoadTests(unittest.TestCase):
    FLAG = "--gas-indexed-loads"

    def test_indexed_loads_keep_delay_slots(self):
        body = ("\tlw\t$2,Array($3)\n\taddu\t$4,$2,$5\n"
                "\tlhu\t$3,Array+8($3)\n\taddu\t$5,$4,$6\n"
                "\tlb\t$6,Flags($4)\n\tsb\t$6,0($3)\n")
        out = run_adapter(body, self.FLAG)
        self.assertEqual(out.returncode, 0, out.stderr)
        self.assertEqual(instructions(out.stdout)[:8], [
            "lw $2,Array($3)", "nop", "addu $4,$2,$5",
            "lhu $3,Array+8($3)", "addu $5,$4,$6",
            "lb $6,Flags($4)", "nop", "sb $6,0($3)"])
        default = run_adapter(body)
        self.assertEqual(default.returncode, 0, default.stderr)
        self.assertIn("lw $2,%lo(Array)($at)", instructions(default.stdout))

    def test_other_memory_accesses_unchanged(self):
        body = "\tlw\t$2,Array\n\tlb\t$3,8($4)\n\tsw\t$2,Other($6)\n"
        default = run_adapter(body)
        out = run_adapter(body, self.FLAG)
        self.assertEqual(default.returncode, 0, default.stderr)
        self.assertEqual(out.returncode, 0, out.stderr)
        self.assertEqual(instructions(default.stdout), instructions(out.stdout))

    def test_module_relative_mode_rejected(self):
        out = run_adapter("\tlw\t$2,Array($3)\n", self.FLAG, "--module-base-symbols=Array")
        self.assertNotEqual(out.returncode, 0)
        self.assertIn("conflict with module-base addressing", out.stderr)



if __name__ == "__main__":
    unittest.main()
