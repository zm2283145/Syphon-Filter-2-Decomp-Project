# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x80010750, 100 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/egs_misc_memcpy.s.
# EGSMiscMemcpy - SF3 retail SCUS_946.40 0x80010750, 100 bytes (SF2 SYPHON.MAP name: EGSMiscMemcpy, same address in SF2)
#
# Judged hand-written assembly: word copy unrolled by four with the trapping addi counter, a second tail loop entered
# by falling out of the first, two separate jr returns; not gcc 2.7.2 output.
# int EGSMiscMemcpy(u_long *dst /*a0*/, u_long *src /*a1*/, int words /*a2*/): copies words, returns 0.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with dis2s.py; then commented by hand (round 6). Evidence: EVIDENCE.md.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMiscMemcpy
	.ent	EGSMiscMemcpy
EGSMiscMemcpy:
.LEGSMiscMemcpy_750:
	# --- main loop: 4 words per pass while at least 4 remain (trapping addi counter)
	addi	$a2, $a2, -4
	bltz	$a2, .LEGSMiscMemcpy_790		# fewer than 4 left -> tail loop
	nop
	lw	$t1, 0($a1)
	lw	$t2, 4($a1)
	lw	$t3, 8($a1)
	lw	$t4, 12($a1)
	sw	$t1, 0($a0)
	sw	$t2, 4($a0)
	sw	$t3, 8($a0)
	sw	$t4, 12($a0)
	addiu	$a0, $a0, 16
	bne	$a2, $zero, .LEGSMiscMemcpy_750		# exactly a multiple of 4 -> done here
	addiu	$a1, $a1, 16
	jr	$ra
	addu	$v0, $zero, $zero		# return 0
.LEGSMiscMemcpy_790:
	# --- tail: restore the count and copy the remaining 1..3 words one at a time
	addi	$a2, $a2, 4		# undo the last -4
.LEGSMiscMemcpy_794:
	lw	$t1, 0($a1)
	addiu	$a1, $a1, 4
	sw	$t1, 0($a0)
	addi	$a2, $a2, -1
	bne	$a2, $zero, .LEGSMiscMemcpy_794
	addiu	$a0, $a0, 4
	jr	$ra
	addu	$v0, $zero, $zero
	.end	EGSMiscMemcpy
