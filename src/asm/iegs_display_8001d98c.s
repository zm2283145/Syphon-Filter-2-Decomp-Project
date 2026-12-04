# SF2 MAIN SCUS_944.51 0x8001D358, 436 bytes: assembled and linked byte-exact from the SF3 source.
# Provenance: SF3 src/asm/iegs_display_8001d98c.s (SF3 retail SCUS_946.40 0x8001D98C), a labeled hand-written-assembly
# reconstruction; SF2 differs only in relocated calls and SF2 operands applied here: data base 0x8013CC50 (SF3 0x80141450).
# Credit as main_asm, not C; the symbol and local labels retain their SF3 address suffixes for source continuity.
# iegsDisplay_8001D98C (NAME IS A GUESS: unnamed local routine of the hand-written display module; no SF1/SF2 counterpart found)
# SF3 retail SCUS_946.40 0x8001D98C, 436 bytes
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_8001D98C
	.ent	iegsDisplay_8001D98C
iegsDisplay_8001D98C:
	addiu	$sp, $sp, -36
	sw	$s0, 0($sp)
	sw	$s1, 4($sp)
	sw	$s2, 8($sp)
	sw	$s3, 12($sp)
	sw	$s4, 16($sp)
	sw	$s5, 20($sp)
	sw	$s6, 24($sp)
	sw	$s7, 28($sp)
	sw	$fp, 32($sp)
	lui	$fp, 0x8014
	addiu	$fp, $fp, -13232
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
	ctc2	$t0, $0
	ctc2	$t1, $1
	ctc2	$t2, $2
	ctc2	$t3, $3
	ctc2	$t4, $4
	lwc2	$9, 20($a0)
	lwc2	$10, 24($a0)
	lwc2	$11, 28($a0)
	nop
	nop
	.word	0x4a49e012		# MVMVA
	mfc2	$s5, $25
	mfc2	$s6, $26
	mfc2	$s7, $27
	lhu	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 12($a0)
	lui	$t8, 0xffff
	and	$t1, $t1, $t8
	or	$t0, $t0, $t1
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lhu	$t0, 2($a0)
	lw	$t1, 8($a0)
	lh	$t2, 14($a0)
	sll	$t1, $t1, 0x10
	or	$t0, $t0, $t1
	mfc2	$t3, $9
	mfc2	$t4, $10
	mfc2	$t5, $11
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lhu	$t0, 4($a0)
	lw	$t1, 8($a0)
	lw	$t2, 16($a0)
	and	$t1, $t1, $t8
	or	$t0, $t0, $t1
	mfc2	$t6, $9
	mfc2	$t7, $10
	mfc2	$t8, $11
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	andi	$t3, $t3, 0xffff
	sll	$t6, $t6, 0x10
	or	$s0, $t6, $t3
	andi	$t5, $t5, 0xffff
	sll	$t8, $t8, 0x10
	or	$s3, $t5, $t8
	mfc2	$t0, $9
	mfc2	$t1, $10
	andi	$t0, $t0, 0xffff
	sll	$t4, $t4, 0x10
	or	$s1, $t0, $t4
	andi	$t7, $t7, 0xffff
	sll	$t1, $t1, 0x10
	or	$s2, $t1, $t7
	mfc2	$s4, $11
	lw	$t0, 20($fp)
	lw	$t1, 24($fp)
	lw	$t2, 28($fp)
	add	$s5, $s5, $t0
	add	$s6, $s6, $t1
	add	$s7, $s7, $t2
	ctc2	$s0, $0
	ctc2	$s1, $1
	ctc2	$s2, $2
	ctc2	$s3, $3
	ctc2	$s4, $4
	ctc2	$s5, $5
	ctc2	$s6, $6
	ctc2	$s7, $7
	lw	$fp, 32($sp)
	lw	$s7, 28($sp)
	lw	$s6, 24($sp)
	lw	$s5, 20($sp)
	lw	$s4, 16($sp)
	lw	$s3, 12($sp)
	lw	$s2, 8($sp)
	lw	$s1, 4($sp)
	lw	$s0, 0($sp)
	addiu	$sp, $sp, 36
	jr	$ra
	nop
	.end	iegsDisplay_8001D98C
