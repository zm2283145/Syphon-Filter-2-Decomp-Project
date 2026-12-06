# DecDCTvlcBuild3 - SF2 retail SCUS_944.51 0x800C1BA4, 76 bytes.
#
# SYPHON.MAP name DecDCTvlcBuild3 (PSRM0135.10 prototype 0x800BFB78, exact masked-body match; PROTONAMES.md).
# Builds the 108-entry run/level VLC lookup in the scratchpad (0x1F800000) from the byte-pair table at 0x80116F68 (each
# entry written as two halfwords: hi<<10|lo and hi<<10|(-lo & 0x3FF)). Not PsyQ 4.4 library code (sdk_check 0/19).
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=4@0x800C1BC0,0x800C1BD8,0x800C1BDC,0x800C1BE4|at_arith=0@|gte=0|addi_sp=0|frame=None|first=lui $4,0x1f80
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	DecDCTvlcBuild3
	.ent	DecDCTvlcBuild3
DecDCTvlcBuild3:
	lui	$a0, 0x1f80
	lui	$a1, 0x8011
	addiu	$a1, $a1, 28520
	ori	$t0, $zero, 0xd6
.LDecDCTvlcBuild3_1BB4:
	lbu	$t1, 0($a1)
	lbu	$t2, 1($a1)
	sll	$t1, $t1, 0xa
	neg	$t3, $t2
	andi	$t3, $t3, 0x3ff
	or	$t2, $t1, $t2
	sh	$t2, 0($a0)
	or	$t3, $t1, $t3
	sh	$t3, 2($a0)
	addi	$a1, $a1, 2
	addi	$a0, $a0, 4
	bgez	$t0, .LDecDCTvlcBuild3_1BB4
	addi	$t0, $t0, -2
	jr	$ra
	nop
	.end	DecDCTvlcBuild3
