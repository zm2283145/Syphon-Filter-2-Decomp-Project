# iegsGetFaceUVs - SF2 retail SCUS_944.51 0x8001F264, 124 bytes.
#
# Name used by SF1 (src/asm/iegs_get_face_uvs.s, 92 bytes) and SF3 (156 bytes) for the same leaf routine, both hand-written
# assembly matches; SF2's matched iegsDisplay_800D5680 (0x8001F2E0) already links iegsGetFaceUVs = 0x8001F264. Lies between
# the 0x8001F1xx display routines and iegsDisplay_800D5680 (0x8001F2E0 = 0x8001F264 + 124).
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=4@0x8001F2C4,0x8001F2C8,0x8001F2D0,0x8001F2D4|at_arith=0@|gte=0|addi_sp=0|frame=None|first=lw $24,944($3)
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsGetFaceUVs
	.ent	iegsGetFaceUVs
iegsGetFaceUVs:
	lw	$t8, 944($v1)
	lw	$t1, 948($v1)
	lw	$t2, 952($v1)
	srl	$t0, $t1, 0x16
	andi	$t0, $t0, 0x3fc
	srl	$t1, $t2, 0xe
	andi	$t1, $t1, 0x3fc
	sll	$t9, $t2, 0x2
	andi	$t9, $t9, 0x3fc
	srl	$t2, $t2, 0x16
	andi	$t2, $t2, 0x3fc
	addu	$t0, $t0, $v1
	addu	$t1, $t1, $v1
	addu	$t2, $t2, $v1
	addu	$t9, $t9, $v1
	lh	$t4, 4($t0)
	lh	$t5, 4($t1)
	lh	$t6, 4($t2)
	bgez	$t8, .LiegsGetFaceUVs_F2B8
	addu	$t7, $zero, $zero
	lh	$t7, 4($t9)
.LiegsGetFaceUVs_F2B8:
	sll	$t8, $t8, 0x3
	bgez	$t8, .LiegsGetFaceUVs_F2D8
	addiu	$t8, $zero, 160
	add	$t4, $t4, $t8
	add	$t5, $t5, $t8
	beq	$t7, $zero, .LiegsGetFaceUVs_F2D8
	add	$t6, $t6, $t8
	add	$t7, $t7, $t8
.LiegsGetFaceUVs_F2D8:
	jr	$ra
	nop
	.end	iegsGetFaceUVs
