# LOSOnScreen - SF2 retail SCUS_944.51 0x80099EF0, 120 bytes. Name from the SF2 prototype SYPHON.MAP.
#
# Judged hand-written assembly: trapping add/neg/sub (5 instructions: sub@0x80099F1C, neg@0x80099F44, sub@0x80099F48, add@0x80099F54, add@0x80099F58); no stack frame; t-registers / s-registers used without saves; raw cop2 instructions. SF3 main-b matched the same routine as assembly
# (SF3 src/asm/los_on_screen.s); the SF1/SF2/SF3 C-matched functions never show trapping add/addi/sub (calibration in
# SF3 agents/_wip/main-a/asm/EVIDENCE.md).
# Screen-bounds test of a projected point (trapping sub against the clip window) returning a 0..3 weighted code.
# Draft by SF2 main-b (round 6) from the retail disassembly (dis2s.py), verified byte-exact with GNU as
# -march=r3000 -mabi=32 -EL -no-pad-sections.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSOnScreen
	.ent	LOSOnScreen
LOSOnScreen:
	mtc2	$zero, $0
	mtc2	$zero, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	mfc2	$t1, $19
	nop
	addu	$t3, $t1, $zero
	blez	$t1, .LLOSOnScreen_9F60
	addu	$v0, $zero, $zero
	sub	$t1, $t1, $a0
	bgtz	$t1, .LLOSOnScreen_9F60
	addu	$v0, $zero, $zero
	mfc2	$t1, $14
	nop
	andi	$t2, $t1, 0xffff
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LLOSOnScreen_9F48
	nop
	neg	$t2, $t2
.LLOSOnScreen_9F48:
	sub	$t2, $t2, $a1
	bgez	$t2, .LLOSOnScreen_9F60
	addu	$v0, $zero, $zero
	add	$v0, $t3, $t3
	add	$v0, $v0, $t3
	srl	$v0, $v0, 0x2
.LLOSOnScreen_9F60:
	jr	$ra
	nop
	.end	LOSOnScreen
