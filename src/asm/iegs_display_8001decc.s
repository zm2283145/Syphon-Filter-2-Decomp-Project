# SF2 MAIN SCUS_944.51 0x8001D898, 432 bytes: assembled and linked byte-exact from the SF3 source.
# Provenance: SF3 src/asm/iegs_display_8001decc.s (SF3 retail SCUS_946.40 0x8001DECC), a labeled hand-written-assembly
# reconstruction; SF2 differs only in relocated calls and SF2 operands applied here: record strides 16 and 28 (SF3 12 and 20) in two addiu sites.
# Credit as main_asm, not C; the symbol and local labels retain their SF3 address suffixes for source continuity.
# iegsDisplay_8001DECC (NAME IS A GUESS: unnamed local routine of the hand-written display module; no SF1/SF2 counterpart found)
# SF3 retail SCUS_946.40 0x8001DECC, 432 bytes
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsDisplay_8001DD04=0x8001D6D0 (SF2 addresses)
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_8001DECC
	.ent	iegsDisplay_8001DECC
iegsDisplay_8001DECC:
	addu	$t9, $zero, $zero
	lui	$v0, 0x1f80
	ori	$v0, $v0, 0x3c0
.LiegsDisplay_8001DECC_DED8:
	lh	$t5, 4($v0)
	lh	$t7, 6($v0)
	lh	$t6, 8($v0)
	lh	$t8, 10($v0)
	sll	$t3, $s5, 0x10
	sra	$t3, $t3, 0x10
	sub	$t3, $t3, $t5
	bgez	$t3, .LiegsDisplay_8001DECC_DF00
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DF00:
	sub	$a3, $t3, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DF68
	nop
	lh	$t4, 4($t0)
	nop
	sub	$t4, $t4, $t6
	bgez	$t4, .LiegsDisplay_8001DECC_DF24
	sra	$t3, $s5, 0x10
	neg	$t4, $t4
.LiegsDisplay_8001DECC_DF24:
	sub	$a3, $t4, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DF68
	nop
	sub	$t3, $t3, $t7
	bgez	$t3, .LiegsDisplay_8001DECC_DF40
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DF40:
	sub	$a3, $t3, $s1
	bgtz	$a3, .LiegsDisplay_8001DECC_DF68
	addiu	$t3, $t2, 4
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	addiu	$a2, $t0, 0
	jal	iegsDisplay_8001DD04
	nop
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LiegsDisplay_8001DECC_DF68:
	sll	$t3, $s6, 0x10
	sra	$t3, $t3, 0x10
	sub	$t3, $t3, $t5
	bgez	$t3, .LiegsDisplay_8001DECC_DF80
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DF80:
	sub	$a3, $t3, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DFE8
	nop
	lh	$t4, 12($t0)
	nop
	sub	$t4, $t4, $t6
	bgez	$t4, .LiegsDisplay_8001DECC_DFA4
	sra	$t3, $s6, 0x10
	neg	$t4, $t4
.LiegsDisplay_8001DECC_DFA4:
	sub	$a3, $t4, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DFE8
	nop
	sub	$t3, $t3, $t7
	bgez	$t3, .LiegsDisplay_8001DECC_DFC0
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DFC0:
	sub	$a3, $t3, $s1
	bgtz	$a3, .LiegsDisplay_8001DECC_DFE8
	addiu	$t3, $t2, 16
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	addiu	$a2, $t0, 8
	jal	iegsDisplay_8001DD04
	nop
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LiegsDisplay_8001DECC_DFE8:
	sll	$t3, $s7, 0x10
	sra	$t3, $t3, 0x10
	sub	$t3, $t3, $t5
	bgez	$t3, .LiegsDisplay_8001DECC_E000
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_E000:
	sub	$a3, $t3, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_E068
	nop
	lh	$t4, 20($t0)
	nop
	sub	$t4, $t4, $t6
	bgez	$t4, .LiegsDisplay_8001DECC_E024
	sra	$t3, $s7, 0x10
	neg	$t4, $t4
.LiegsDisplay_8001DECC_E024:
	sub	$a3, $t4, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_E068
	nop
	sub	$t3, $t3, $t7
	bgez	$t3, .LiegsDisplay_8001DECC_E040
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_E040:
	sub	$a3, $t3, $s1
	bgtz	$a3, .LiegsDisplay_8001DECC_E068
	addiu	$t3, $t2, 28
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	addiu	$a2, $t0, 16
	jal	iegsDisplay_8001DD04
	nop
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LiegsDisplay_8001DECC_E068:
	addi	$t9, $t9, 1
	bne	$t9, $s0, .LiegsDisplay_8001DECC_DED8
	addiu	$v0, $v0, 16
	jr	$ra
	nop
	.end	iegsDisplay_8001DECC
