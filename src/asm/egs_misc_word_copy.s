# SF2 MAIN SCUS_944.51 0x8001072C, 36 bytes: assembled and linked byte-exact from the SF3 source.
# Provenance: SF3 src/asm/egs_misc_word_copy.s (SF3 retail SCUS_946.40 0x8001072C), a labeled hand-written-assembly
# reconstruction; the SF2 retail bytes equal it exactly.
# Credit as main_asm, not C; the symbol and local labels retain their SF3 address suffixes for source continuity.
# EGSMiscWordCopy - SF3 retail SCUS_946.40 0x8001072C, 36 bytes. NAME IS A GUESS (no SF1/SF2 map symbol; SF2 has EGSMiscMemcpy directly after EGSMathFIXDiv).
#
# Judged hand-written assembly: leaf word copy that keeps its temporaries in t0/t1 while v0/v1 are free; gcc 2.7.2
# compiling the same C loop (tested, both compilers) uses v0/v1 and reuses a2 for the byte count. No callers found in
# the retail image (no jal and no stored pointer to 0x8001072C); it sits in the hand-written EGSMath/EGSMisc block.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMiscWordCopy
	.ent	EGSMiscWordCopy
EGSMiscWordCopy:
	# int EGSMiscWordCopy(u_long *dst /*a0*/, u_long *src /*a1*/, int words /*a2*/): copies words (at least one), returns 0.
	sll	$t1, $a2, 2		# byte count
	addu	$t0, $t1, $a1		# t0 = end of source
.L_734:
	lw	$t1, 0($a1)
	addiu	$a1, $a1, 4
	sw	$t1, 0($a0)
	bne	$t0, $a1, .L_734
	addiu	$a0, $a0, 4
	jr	$ra
	addu	$v0, $zero, $zero		# return 0
	.end	EGSMiscWordCopy
