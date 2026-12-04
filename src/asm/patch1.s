# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x8001125C, 88 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x8001132C) except: _patch1Array 0x800112FC -> 0x8001122C; 0x8001132C, 88 bytes -> 0x8001132C (SF2 0x8001125C), 88 bytes; ..0x8001132B) -> ..0x8001125B, SF2 addresses).
# _Patch1 - SF3 retail SCUS_946.40 0x8001132C (SF2 0x8001125C), 88 bytes (SF2 SYPHON.MAP name and size). Split out of the
# EGSDeviceProtectedCall module (src/asm/egs_device_protected_call.s) so that the 48-byte zero buffer _patch1Array
# between them (0x8001122C..0x8001125B, SF2 addresses) is in-text data, credited neither as C nor assembly and excluded
# from the main_code denominator in config/main_code_exclusions.json. It is reached through the linker symbol _patch1Array.
#
# Judged hand-written assembly: inputs in t0/t5-t8 (non-ABI), a trapping add, li into $at, and it returns through
# jr t0 instead of jr ra. Records a patch (address t5, old word, and a halfword-merged value) in slot t6 of
# _patch1Array. Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	_Patch1
	.ent	_Patch1
_Patch1:
	lui	$t1, %hi(_patch1Array)
	addiu	$t1, $t1, %lo(_patch1Array)
	sll	$t6, $t6, 0x2
	add	$t6, $t6, $t1
	lw	$t1, 0($t5)
	lw	$t3, 0($t7)
	sw	$t5, 0($t6)
	sw	$t1, 4($t6)
	addiu	$at, $zero, 1
	bne	$t8, $at, .Lother_half
	lui	$t4, 0xffff
	and	$t3, $t3, $t4
	andi	$t4, $t1, 0xffff
	or	$t3, $t3, $t4
.Lstore:
	sw	$zero, -8($t0)
	jr	$t0
	sw	$t3, 8($t6)
.Lother_half:
	beq	$t8, $zero, .Lstore
	and	$t1, $t1, $t4
	andi	$t4, $t3, 0xffff
	j	.Lstore
	or	$t3, $t1, $t4
	.end	_Patch1
