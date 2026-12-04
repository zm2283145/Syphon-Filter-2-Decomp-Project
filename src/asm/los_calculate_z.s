# LOSCalculateZ - SF2 retail SCUS_944.51 0x80099EB4, 60 bytes. Name from the SF2 prototype SYPHON.MAP.
#
# Judged hand-written assembly: trapping neg (1 instructions: neg@0x80099EB8); no stack frame; t-registers / s-registers used without saves; raw cop2 instructions. SF3 main-b matched the same routine as assembly
# (SF3 src/asm/los_calculate_z.s); the SF1/SF2/SF3 C-matched functions never show trapping add/addi/sub (calibration in
# SF3 agents/_wip/main-a/asm/EVIDENCE.md).
# Packs (x, -y) into VXY0 and z into VZ0, runs RTPS with the LOS matrix loaded by LOSSetupGTE and returns SZ3.
# Draft by SF2 main-b (round 6) from the retail disassembly (dis2s.py), verified byte-exact with GNU as
# -march=r3000 -mabi=32 -EL -no-pad-sections.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSCalculateZ
	.ent	LOSCalculateZ
LOSCalculateZ:
	addu	$t0, $a1, $zero
	neg	$t0, $t0
	sll	$t0, $t0, 0x10
	andi	$a0, $a0, 0xffff
	or	$t0, $t0, $a0
	mtc2	$t0, $0
	mtc2	$a2, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	mfc2	$t0, $19
	nop
	jr	$ra
	addu	$v0, $t0, $zero
	.end	LOSCalculateZ
