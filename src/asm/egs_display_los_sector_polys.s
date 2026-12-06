# EGSDisplayLOSSectorPolys - SF2 retail SCUS_944.51 0x80020970, 788 bytes.
#
# SYPHON.MAP name by neighbour anchors (EGSDisplayLOSSectorPolys). Same routine as SF3 src/asm/egs_display_los_sector_polys.s
# (792 bytes) and SF1 src/asm/egs_display_los_sector_polys.s (828 bytes), both hand-written assembly matches. Lies between
# EGSDisplaySectorNearestZ (0x8002081C, 340) and iegsDisplay_800213C8 (0x80020C84).
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=8@0x800209E8,0x80020A58,0x80020A5C,0x80020A60|at_arith=6@0x800209BC,0x80020A68,0x80020A6C,0x80020AF4|gte=28|addi_sp=0|frame=-108|first=addiu $29,$29,-108
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayLOSSectorPolys
	.ent	EGSDisplayLOSSectorPolys
EGSDisplayLOSSectorPolys:
	addiu	$sp, $sp, -108
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s3, 32($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	sw	$a0, 76($sp)
	j	.LEGSDisplayLOSSectorPolys_9B0
	addiu	$t1, $a0, -4
.LEGSDisplayLOSSectorPolys_9A8:
	lw	$a0, 76($sp)
	lw	$t1, 104($sp)
.LEGSDisplayLOSSectorPolys_9B0:
	lw	$fp, 100($sp)
	addiu	$t1, $t1, 4
	lw	$t4, 4($t1)
	addiu	$at, $zero, -1
	beq	$t4, $at, .LEGSDisplayLOSSectorPolys_C4C
	nop
	sw	$t1, 104($sp)
	addu	$a0, $t4, $zero
	lh	$t9, 16($a0)
	lh	$t7, 18($a0)
	lh	$s4, 8($a0)
	lh	$s5, 10($a0)
	lh	$s6, 12($a0)
	lh	$s7, 14($a0)
	add	$t7, $t7, $t9
	sra	$t7, $t7, 0x1
	sll	$t7, $t7, 0x10
	andi	$s4, $s4, 0xffff
	or	$s4, $s4, $t7
	andi	$s6, $s6, 0xffff
	or	$s6, $s6, $t7
	mtc2	$s4, $0
	mtc2	$s5, $1
	mtc2	$s4, $2
	mtc2	$s7, $3
	mtc2	$s6, $4
	mtc2	$s5, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	mfc2	$t0, $17
	mfc2	$t1, $18
	mfc2	$t2, $19
	mfc2	$t7, $12
	mfc2	$t8, $13
	mfc2	$t9, $14
	mtc2	$s6, $0
	mtc2	$s7, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	mfc2	$t3, $19
	add	$t4, $t0, $t1
	add	$t4, $t4, $t2
	add	$t4, $t4, $t3
	srl	$t6, $t4, 0x2
	slt	$at, $a3, $t6
	bne	$at, $zero, .LEGSDisplayLOSSectorPolys_9A8
	nop
	bne	$a1, $zero, .LEGSDisplayLOSSectorPolys_AC0
	nop
	beq	$t4, $zero, .LEGSDisplayLOSSectorPolys_9A8
	sll	$t7, $t7, 0x10
	beq	$t0, $zero, .LEGSDisplayLOSSectorPolys_AC0
	sll	$t8, $t8, 0x10
	beq	$t1, $zero, .LEGSDisplayLOSSectorPolys_AC0
	sll	$t9, $t9, 0x10
	mfc2	$t6, $14
	beq	$t2, $zero, .LEGSDisplayLOSSectorPolys_AC0
	sll	$t6, $t6, 0x10
	beq	$t3, $zero, .LEGSDisplayLOSSectorPolys_AC0
	xor	$t0, $t7, $t8
	bltz	$t0, .LEGSDisplayLOSSectorPolys_AC0
	xor	$t0, $t7, $t9
	bltz	$t0, .LEGSDisplayLOSSectorPolys_AC0
	xor	$t0, $t7, $t6
	bgez	$t0, .LEGSDisplayLOSSectorPolys_9A8
	nop
.LEGSDisplayLOSSectorPolys_AC0:
	lh	$t1, 6($a0)
	nop
	addiu	$t1, $t1, 2
	addiu	$t2, $zero, 3
	div	$zero, $t1, $t2
	lui	$v1, 0x1f80
	lw	$s2, 36($a0)
	addiu	$s1, $a0, 44
	add	$s2, $s2, $a0
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
.LEGSDisplayLOSSectorPolys_AF0:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	nop
	nop
	.word	0x4a280030		# RTPT
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	swc2	$12, 0($t2)
	swc2	$13, 12($t2)
	swc2	$14, 24($t2)
	bne	$t1, $zero, .LEGSDisplayLOSSectorPolys_AF0
	addiu	$t2, $t2, 36
	lh	$s7, 4($a0)
	lui	$s0, 0x7fff
	ori	$s0, $s0, 0xffff
.LEGSDisplayLOSSectorPolys_B3C:
	lw	$t8, 0($s1)
	lw	$t1, 4($s1)
	lw	$t2, 8($s1)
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
	lw	$t3, 0($t0)
	lw	$t4, 0($t1)
	lw	$t5, 0($t2)
	lw	$t6, 0($t9)
	and	$t7, $t8, $s0
	beq	$t7, $zero, .LEGSDisplayLOSSectorPolys_C34
	xor	$t7, $t3, $t4
	bltz	$t7, .LEGSDisplayLOSSectorPolys_BB4
	xor	$t7, $t3, $t5
	bltz	$t7, .LEGSDisplayLOSSectorPolys_BB4
	xor	$t7, $t3, $t6
	bgez	$t8, .LEGSDisplayLOSSectorPolys_C34
	nop
	bgez	$t7, .LEGSDisplayLOSSectorPolys_C34
	nop
.LEGSDisplayLOSSectorPolys_BB4:
	sll	$t3, $t3, 0x10
	sll	$t4, $t4, 0x10
	sll	$t5, $t5, 0x10
	sll	$t6, $t6, 0x10
	xor	$t7, $t3, $t4
	bltz	$t7, .LEGSDisplayLOSSectorPolys_BE8
	xor	$t7, $t3, $t5
	bltz	$t7, .LEGSDisplayLOSSectorPolys_BE8
	xor	$t7, $t3, $t6
	bgez	$t8, .LEGSDisplayLOSSectorPolys_C34
	nop
	bgez	$t7, .LEGSDisplayLOSSectorPolys_C34
	nop
.LEGSDisplayLOSSectorPolys_BE8:
	lui	$t8, 0x8012
	addiu	$t8, $t8, -1748
	lw	$t6, 0($t8)
	lui	$t7, 0x8013
	addiu	$t7, $t7, 24204
	slti	$at, $t6, 20
	beq	$at, $zero, .LEGSDisplayLOSSectorPolys_C34
	lw	$t4, 0($s1)
	sll	$t5, $t6, 0x4
	bne	$a2, $zero, .LEGSDisplayLOSSectorPolys_C20
	lui	$t3, 0x4000
	and	$t4, $t4, $t3
	bne	$t4, $zero, .LEGSDisplayLOSSectorPolys_C34
	nop
.LEGSDisplayLOSSectorPolys_C20:
	add	$t7, $t7, $t5
	sw	$s1, 0($t7)
	sw	$s2, 4($t7)
	addiu	$t6, $t6, 1
	sw	$t6, 0($t8)
.LEGSDisplayLOSSectorPolys_C34:
	addi	$s7, $s7, -1
	addiu	$s1, $s1, 16
	bgtz	$s7, .LEGSDisplayLOSSectorPolys_B3C
	nop
	j	.LEGSDisplayLOSSectorPolys_9A8
	nop
.LEGSDisplayLOSSectorPolys_C4C:
	addu	$v0, $zero, $zero
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s3, 32($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 108
	jr	$ra
	nop
	.end	EGSDisplayLOSSectorPolys
