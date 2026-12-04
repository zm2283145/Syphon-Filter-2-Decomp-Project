# SF2 MAIN SCUS_944.51 0x8001D50C, 224 bytes: assembled and linked byte-exact from the SF3 source.
# Provenance: SF3 src/asm/iegs_display_8001db40.s (SF3 retail SCUS_946.40 0x8001DB40), a labeled hand-written-assembly
# reconstruction; the SF2 retail bytes equal it except relocated call/address fields.
# Credit as main_asm, not C; the symbol and local labels retain their SF3 address suffixes for source continuity.
# iegsDisplay_8001DB40 (NAME IS A GUESS: unnamed local routine of the hand-written display module; no SF1/SF2 counterpart found)
# SF3 retail SCUS_946.40 0x8001DB40, 224 bytes
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsAddColorSaturate=0x8001D634 (SF2 addresses)
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_8001DB40
	.ent	iegsDisplay_8001DB40
iegsDisplay_8001DB40:
	bltz	$t5, .LiegsDisplay_8001DB40_DC18
	nop
	slti	$at, $t9, 256
	bne	$at, $zero, .LiegsDisplay_8001DB40_DBD0
	nop
	beq	$v0, $zero, .LiegsDisplay_8001DB40_DBB8
	srav	$t7, $t4, $v0
	bgtz	$t7, .LiegsDisplay_8001DB40_DB68
	nop
	neg	$t7, $t7
.LiegsDisplay_8001DB40_DB68:
	sll	$t4, $t4, 0x10
	srav	$t4, $t4, $v0
	sra	$t4, $t4, 0x1
	bgtz	$t4, .LiegsDisplay_8001DB40_DB80
	nop
	neg	$t4, $t4
.LiegsDisplay_8001DB40_DB80:
	sub	$t4, $t3, $t4
	srl	$at, $v0, 0x10
	srlv	$t9, $t9, $at
	sub	$t4, $t4, $t9
	sub	$t4, $t4, $t7
	bltz	$t4, .LiegsDisplay_8001DB40_DC18
	nop
	slt	$at, $t4, $t8
	bne	$at, $zero, .LiegsDisplay_8001DB40_DC18
	sll	$t4, $t4, 0x1
	slti	$at, $t4, 255
	bne	$at, $zero, .LiegsDisplay_8001DB40_DBB8
	nop
	addiu	$t4, $zero, 255
.LiegsDisplay_8001DB40_DBB8:
	sll	$t7, $t4, 0x8
	or	$t4, $t4, $t7
	sll	$t7, $t4, 0x8
	or	$t4, $t4, $t7
	j	iegsAddColorSaturate
	and	$t4, $t4, $t6
.LiegsDisplay_8001DB40_DBD0:
	beq	$t9, $zero, .LiegsDisplay_8001DB40_DC18
	andi	$t7, $v0, 0xff
	slti	$at, $t9, 128
	beq	$at, $zero, .LiegsDisplay_8001DB40_DBE8
	addi	$t7, $t7, 1
	addi	$t7, $t7, 1
.LiegsDisplay_8001DB40_DBE8:
	addu	$t9, $t7, $zero
	srav	$t7, $t4, $t9
	bgtz	$t7, .LiegsDisplay_8001DB40_DBFC
	nop
	neg	$t7, $t7
.LiegsDisplay_8001DB40_DBFC:
	sll	$t4, $t4, 0x10
	srav	$t4, $t4, $t9
	sra	$t4, $t4, 0x1
	bgtz	$t4, .LiegsDisplay_8001DB40_DB80
	nop
	j	.LiegsDisplay_8001DB40_DB80
	neg	$t4, $t4
.LiegsDisplay_8001DB40_DC18:
	jr	$ra
	nop
	.end	iegsDisplay_8001DB40
