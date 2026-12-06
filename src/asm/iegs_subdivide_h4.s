# iegsSubdivideH4 - SF2 retail SCUS_944.51 0x8001F7C4, 3616 bytes.
#
# Name from the SF2 prototype SYPHON.MAP by neighbour anchors (iegsSubdivideH4, prototype 0x8001F14C), as SF3 names its copy.
# Same routine as SF1 src/asm/iegs_display_800d5b50.s (SF1 0x800D5B50, 3596 bytes, hand-written assembly match) and
# SF3 src/asm/iegs_subdivide_h4.s (4000 bytes): SF2 differs from SF1 by four extra 'addi s6,s6,2' steps, one more delay-slot
# nop and the SF2 address of the global at 0x8011ECC8. Recursive subdivision of a textured quad through the GTE; calls
# iegsDisplay_800D5824 (0x8001F498) and iegsDisplay_800D7110 (0x80020E44).
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=135@0x8001F810,0x8001F824,0x8001F870,0x8001F878|at_arith=34@0x8001F828,0x8001F82C,0x8001FAD4,0x8001FB00|gte=7|addi_sp=0|frame=-84|first=addiu $29,$29,-84
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: iegsDisplay_800D5824=0x8001F498 iegsSubdivideH4=0x8001F7C4 iegsDisplay_800D7110=0x80020E44
	.set	noreorder
	.set	noat
	.text
	.globl	iegsSubdivideH4
	.ent	iegsSubdivideH4
iegsSubdivideH4:
	addiu	$sp, $sp, -84
	sw	$zero, 0($sp)
	sw	$zero, 4($sp)
	sw	$zero, 8($sp)
	sw	$zero, 12($sp)
	sw	$zero, 16($sp)
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	sw	$a0, 64($sp)
	sw	$a1, 68($sp)
	sw	$a2, 72($sp)
	sw	$v1, 76($sp)
	addi	$a3, $a3, -1
	sw	$a3, 80($sp)
	lui	$t0, 0x8012
	lw	$t0, -4916($t0)
	addu	$t1, $s3, $zero
	addi	$t1, $t1, 260
	slt	$at, $t0, $t1
	bne	$at, $zero, .LiegsSubdivideH4_5D4
	nop
	lbu	$a1, 7($a0)
	sb	$zero, 3($a0)
	andi	$a1, $a1, 0x8
	bne	$a1, $zero, .LiegsSubdivideH4_F84C
	addu	$v0, $zero, $zero
	addiu	$v0, $zero, 1
.LiegsSubdivideH4_F84C:
	mthi	$v0
	lhu	$t0, 12($a0)
	lhu	$t1, 24($a0)
	lhu	$t2, 36($a0)
	beq	$v0, $zero, .LiegsSubdivideH4_F868
	lhu	$t3, 48($a0)
	lhu	$t3, 12($a0)
.LiegsSubdivideH4_F868:
	andi	$a1, $t0, 0xff
	andi	$v0, $t1, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t4, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t1, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t4, $t4, $a1
	andi	$a1, $t0, 0xff
	andi	$v0, $t2, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t5, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t2, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t5, $t5, $a1
	andi	$a1, $t1, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t6, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t6, $t6, $a1
	andi	$a1, $t2, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t7, $a1, $a3
	srl	$a1, $t2, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t7, $t7, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_F96C
	nop
	andi	$a1, $t1, 0xff
	andi	$v0, $t2, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t8, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t2, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t8, $t8, $a1
	j	.LiegsSubdivideH4_F99C
	nop
.LiegsSubdivideH4_F96C:
	andi	$a1, $t0, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t8, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t8, $t8, $a1
.LiegsSubdivideH4_F99C:
	addu	$a2, $s3, $zero
	lw	$v0, 12($a0)
	lw	$a3, 24($a0)
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t0
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t4
	sw	$a1, 24($a2)
	sw	$t5, 36($a2)
	sw	$t8, 48($a2)
	addiu	$a2, $a2, 52
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t4
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t1
	sw	$a1, 24($a2)
	sw	$t8, 36($a2)
	sw	$t6, 48($a2)
	mfhi	$a1
	bne	$a1, $zero, .LiegsSubdivideH4_FA04
	addiu	$a2, $a2, 40
	addiu	$a2, $a2, 12
.LiegsSubdivideH4_FA04:
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t5
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t8
	sw	$a1, 24($a2)
	sw	$t2, 36($a2)
	sw	$t7, 48($a2)
	mfhi	$a1
	bne	$a1, $zero, .LiegsSubdivideH4_FA38
	addiu	$a2, $a2, 40
	addiu	$a2, $a2, 12
.LiegsSubdivideH4_FA38:
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t8
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t6
	sw	$a1, 24($a2)
	sw	$t7, 36($a2)
	sw	$t3, 48($a2)
	lw	$t0, 8($a0)
	lw	$t1, 20($a0)
	lw	$t2, 32($a0)
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_FA78
	lw	$t3, 44($a0)
	lw	$t3, 8($a0)
.LiegsSubdivideH4_FA78:
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t1, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t4, $a1, $a3
	sra	$a1, $t0, 0x10
	sra	$v0, $t1, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FAC0
	nop
	bgtz	$v0, .LiegsSubdivideH4_FAB8
	nop
	j	.LiegsSubdivideH4_FAC0
	addi	$t4, $t4, -1
.LiegsSubdivideH4_FAB8:
	j	.LiegsSubdivideH4_FAC0
	addi	$t4, $t4, 1
.LiegsSubdivideH4_FAC0:
	andi	$t4, $t4, 0xffff
	sra	$a1, $t0, 0x10
	sra	$v0, $t1, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t1, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FB0C
	nop
	bgtz	$v0, .LiegsSubdivideH4_FB04
	nop
	j	.LiegsSubdivideH4_FB0C
	addi	$at, $at, 1
.LiegsSubdivideH4_FB04:
	j	.LiegsSubdivideH4_FB0C
	addi	$at, $at, -1
.LiegsSubdivideH4_FB0C:
	sll	$a1, $at, 0x10
	or	$t4, $t4, $a1
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t5, $a1, $a3
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FB5C
	nop
	bgtz	$v0, .LiegsSubdivideH4_FB54
	nop
	j	.LiegsSubdivideH4_FB5C
	addi	$t5, $t5, -1
.LiegsSubdivideH4_FB54:
	j	.LiegsSubdivideH4_FB5C
	addi	$t5, $t5, 1
.LiegsSubdivideH4_FB5C:
	andi	$t5, $t5, 0xffff
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FBA8
	nop
	bgtz	$v0, .LiegsSubdivideH4_FBA0
	nop
	j	.LiegsSubdivideH4_FBA8
	addi	$at, $at, 1
.LiegsSubdivideH4_FBA0:
	j	.LiegsSubdivideH4_FBA8
	addi	$at, $at, -1
.LiegsSubdivideH4_FBA8:
	sll	$a1, $at, 0x10
	or	$t5, $t5, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t6, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FBF8
	nop
	bgtz	$v0, .LiegsSubdivideH4_FBF0
	nop
	j	.LiegsSubdivideH4_FBF8
	addi	$t6, $t6, -1
.LiegsSubdivideH4_FBF0:
	j	.LiegsSubdivideH4_FBF8
	addi	$t6, $t6, 1
.LiegsSubdivideH4_FBF8:
	andi	$t6, $t6, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FC44
	nop
	bgtz	$v0, .LiegsSubdivideH4_FC3C
	nop
	j	.LiegsSubdivideH4_FC44
	addi	$at, $at, 1
.LiegsSubdivideH4_FC3C:
	j	.LiegsSubdivideH4_FC44
	addi	$at, $at, -1
.LiegsSubdivideH4_FC44:
	sll	$a1, $at, 0x10
	or	$t6, $t6, $a1
	sll	$a1, $t3, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t7, $a1, $a3
	sra	$a1, $t3, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FC94
	nop
	bgtz	$v0, .LiegsSubdivideH4_FC8C
	nop
	j	.LiegsSubdivideH4_FC94
	addi	$t7, $t7, -1
.LiegsSubdivideH4_FC8C:
	j	.LiegsSubdivideH4_FC94
	addi	$t7, $t7, 1
.LiegsSubdivideH4_FC94:
	andi	$t7, $t7, 0xffff
	sra	$a1, $t3, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t3, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FCE0
	nop
	bgtz	$v0, .LiegsSubdivideH4_FCD8
	nop
	j	.LiegsSubdivideH4_FCE0
	addi	$at, $at, 1
.LiegsSubdivideH4_FCD8:
	j	.LiegsSubdivideH4_FCE0
	addi	$at, $at, -1
.LiegsSubdivideH4_FCE0:
	sll	$a1, $at, 0x10
	or	$t7, $t7, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_FD98
	nop
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t8, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FD3C
	nop
	bgtz	$v0, .LiegsSubdivideH4_FD34
	nop
	j	.LiegsSubdivideH4_FD3C
	addi	$t8, $t8, -1
.LiegsSubdivideH4_FD34:
	j	.LiegsSubdivideH4_FD3C
	addi	$t8, $t8, 1
.LiegsSubdivideH4_FD3C:
	andi	$t8, $t8, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FD88
	nop
	bgtz	$v0, .LiegsSubdivideH4_FD80
	nop
	j	.LiegsSubdivideH4_FD88
	addi	$at, $at, 1
.LiegsSubdivideH4_FD80:
	j	.LiegsSubdivideH4_FD88
	addi	$at, $at, -1
.LiegsSubdivideH4_FD88:
	sll	$a1, $at, 0x10
	or	$t8, $t8, $a1
	j	.LiegsSubdivideH4_FF6C
	nop
.LiegsSubdivideH4_FD98:
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$fp, $a1, $a3
	sra	$a1, $t0, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FDE0
	nop
	bgtz	$v0, .LiegsSubdivideH4_FDD8
	nop
	j	.LiegsSubdivideH4_FDE0
	addi	$fp, $fp, -1
.LiegsSubdivideH4_FDD8:
	j	.LiegsSubdivideH4_FDE0
	addi	$fp, $fp, 1
.LiegsSubdivideH4_FDE0:
	andi	$fp, $fp, 0xffff
	sra	$a1, $t0, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FE2C
	nop
	bgtz	$v0, .LiegsSubdivideH4_FE24
	nop
	j	.LiegsSubdivideH4_FE2C
	addi	$at, $at, 1
.LiegsSubdivideH4_FE24:
	j	.LiegsSubdivideH4_FE2C
	addi	$at, $at, -1
.LiegsSubdivideH4_FE2C:
	sll	$a1, $at, 0x10
	or	$fp, $fp, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$s7, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FE7C
	nop
	bgtz	$v0, .LiegsSubdivideH4_FE74
	nop
	j	.LiegsSubdivideH4_FE7C
	addi	$s7, $s7, -1
.LiegsSubdivideH4_FE74:
	j	.LiegsSubdivideH4_FE7C
	addi	$s7, $s7, 1
.LiegsSubdivideH4_FE7C:
	andi	$s7, $s7, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FEC8
	nop
	bgtz	$v0, .LiegsSubdivideH4_FEC0
	nop
	j	.LiegsSubdivideH4_FEC8
	addi	$at, $at, 1
.LiegsSubdivideH4_FEC0:
	j	.LiegsSubdivideH4_FEC8
	addi	$at, $at, -1
.LiegsSubdivideH4_FEC8:
	sll	$a1, $at, 0x10
	or	$s7, $s7, $a1
	sll	$a1, $fp, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $s7, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t8, $a1, $a3
	sra	$a1, $fp, 0x10
	sra	$v0, $s7, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FF18
	nop
	bgtz	$v0, .LiegsSubdivideH4_FF10
	nop
	j	.LiegsSubdivideH4_FF18
	addi	$t8, $t8, -1
.LiegsSubdivideH4_FF10:
	j	.LiegsSubdivideH4_FF18
	addi	$t8, $t8, 1
.LiegsSubdivideH4_FF18:
	andi	$t8, $t8, 0xffff
	sra	$a1, $fp, 0x10
	sra	$v0, $s7, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $fp, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $s7, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_FF64
	nop
	bgtz	$v0, .LiegsSubdivideH4_FF5C
	nop
	j	.LiegsSubdivideH4_FF64
	addi	$at, $at, 1
.LiegsSubdivideH4_FF5C:
	j	.LiegsSubdivideH4_FF64
	addi	$at, $at, -1
.LiegsSubdivideH4_FF64:
	sll	$a1, $at, 0x10
	or	$t8, $t8, $a1
.LiegsSubdivideH4_FF6C:
	lw	$s0, 4($a0)
	lw	$s1, 16($a0)
	lw	$s2, 28($a0)
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_FF88
	lw	$a3, 40($a0)
	lw	$a3, 4($a0)
.LiegsSubdivideH4_FF88:
	lui	$s5, 0xff
	and	$a1, $s0, $s5
	and	$v0, $s1, $s5
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s5, $a1, $s5
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$s5, $s5, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s1, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s5, $s5, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s1, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s5, $s5, $a1
	lui	$v1, 0xff
	and	$a1, $s0, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$v1, $v1, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$s7, 0xff
	and	$a1, $s1, $s7
	and	$v0, $a3, $s7
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s7, $a1, $s7
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$s7, $s7, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s7, $s7, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s7, $s7, $a1
	lui	$fp, 0xff
	and	$a1, $s2, $fp
	and	$v0, $a3, $fp
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$fp, $a1, $fp
	lui	$at, 0xff00
	and	$v0, $s2, $at
	or	$fp, $fp, $v0
	andi	$a1, $s2, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$fp, $fp, $a1
	andi	$a1, $s2, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$fp, $fp, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_140
	nop
	lui	$t9, 0xff
	and	$a1, $s1, $t9
	and	$v0, $s2, $t9
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$t9, $a1, $t9
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$t9, $t9, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$t9, $t9, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$t9, $t9, $a1
	j	.LiegsSubdivideH4_24C
	nop
.LiegsSubdivideH4_140:
	mtc2	$s5, $25
	mtc2	$v1, $26
	lui	$s5, 0xff
	and	$a1, $s0, $s5
	and	$v0, $a3, $s5
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s5, $a1, $s5
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$s5, $s5, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s5, $s5, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s5, $s5, $a1
	lui	$v1, 0xff
	and	$a1, $s1, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$v1, $v1, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$t9, 0xff
	and	$a1, $s5, $t9
	and	$v0, $v1, $t9
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$t9, $a1, $t9
	lui	$at, 0xff00
	and	$v0, $s5, $at
	or	$t9, $t9, $v0
	andi	$a1, $s5, 0xff00
	andi	$v0, $v1, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$t9, $t9, $a1
	andi	$a1, $s5, 0xff
	andi	$v0, $v1, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$t9, $t9, $a1
	mfc2	$s5, $25
	mfc2	$v1, $26
.LiegsSubdivideH4_24C:
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_264
	and	$s0, $s0, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_264:
	or	$s0, $s0, $v0
	sw	$s0, 4($s3)
	sw	$t0, 8($s3)
	sw	$s5, 16($s3)
	sw	$t4, 20($s3)
	sw	$v1, 28($s3)
	sw	$t5, 32($s3)
	sw	$t9, 40($s3)
	sw	$t8, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 16($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s0
	bne	$a1, $zero, .LiegsSubdivideH4_2F4
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_2F8
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_2F4:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_2F8:
	mfhi	$a1
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_310
	and	$s5, $s5, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_310:
	or	$s5, $s5, $v0
	sw	$s5, 4($s3)
	sw	$t4, 8($s3)
	sw	$s1, 16($s3)
	sw	$t1, 20($s3)
	sw	$t9, 28($s3)
	sw	$t8, 32($s3)
	sw	$s7, 40($s3)
	sw	$t6, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 20($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s5
	bne	$a1, $zero, .LiegsSubdivideH4_3A0
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_3A4
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_3A0:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_3A4:
	mfhi	$a1
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_3BC
	and	$v1, $v1, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_3BC:
	or	$v1, $v1, $v0
	sw	$v1, 4($s3)
	sw	$t5, 8($s3)
	sw	$t9, 16($s3)
	sw	$t8, 20($s3)
	sw	$s2, 28($s3)
	sw	$t2, 32($s3)
	sw	$fp, 40($s3)
	sw	$t7, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 24($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $v1
	bne	$a1, $zero, .LiegsSubdivideH4_44C
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_450
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_44C:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_450:
	mfhi	$a1
	bne	$a1, $zero, .LiegsSubdivideH4_504
	nop
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_470
	and	$t9, $t9, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_470:
	or	$t9, $t9, $v0
	sw	$t9, 4($s3)
	sw	$t8, 8($s3)
	sw	$s7, 16($s3)
	sw	$t6, 20($s3)
	sw	$fp, 28($s3)
	sw	$t7, 32($s3)
	sw	$a3, 40($s3)
	sw	$t3, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 28($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $t9
	bne	$a1, $zero, .LiegsSubdivideH4_500
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_504
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_500:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_504:
	lw	$a3, 80($sp)
	lw	$a2, 16($sp)
	andi	$at, $a3, 0xff
	beq	$at, $zero, .LiegsSubdivideH4_590
	srl	$a2, $a2, 0x2
	addu	$v1, $sp, $zero
.LiegsSubdivideH4_51C:
	beq	$a2, $zero, .LiegsSubdivideH4_590
	lw	$a0, 0($v1)
	nop
	lw	$t7, 4($a0)
	lwc2	$12, 8($a0)
	lwc2	$13, 20($a0)
	lwc2	$14, 32($a0)
	lw	$t3, 44($a0)
	lui	$t6, 0x800
	and	$t7, $t7, $t6
	xor	$t7, $t7, $zero
	sltiu	$t7, $t7, 1
	jal	iegsDisplay_800D5824
	nop
	beq	$v0, $zero, .LiegsSubdivideH4_574
	nop
	jal	iegsSubdivideH4
	nop
.LiegsSubdivideH4_564:
	lw	$a3, 80($sp)
	addi	$a2, $a2, -1
	j	.LiegsSubdivideH4_51C
	addiu	$v1, $v1, 4
.LiegsSubdivideH4_574:
	andi	$at, $a3, 0x2000
	beq	$at, $zero, .LiegsSubdivideH4_564
	nop
	jal	iegsDisplay_800D7110
	nop
	j	.LiegsSubdivideH4_564
	nop
.LiegsSubdivideH4_590:
	lw	$a3, 80($sp)
	lw	$v1, 76($sp)
	lw	$a2, 72($sp)
	lw	$a1, 68($sp)
	lw	$a0, 64($sp)
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 84
	jr	$ra
	nop
.LiegsSubdivideH4_5D4:
	lui	$at, 0x8012
	sw	$s3, -4920($at)
	j	.LiegsSubdivideH4_590
	nop
	.end	iegsSubdivideH4
