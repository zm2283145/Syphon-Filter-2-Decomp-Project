# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x8001BE08, 484 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x8001C450) except: GsSetFlatLight 0x800F2A50 -> 0x800EFD3C; addiu	$a1, $a1, -15308 -> addiu	$a1, $a1, -16916.
# EGSDisplayFindHMDBoneNormalFacing - SF3 retail SCUS_946.40 0x8001C450, 484 bytes (SF2 SYPHON.MAP name)
#
# Judged hand-written assembly: s-registers saved in s1..s7,s0,ra,fp order, raw cop2 commands with pipeline nops; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (labels, ABI register names, GTE command
# names, named call targets); per-instruction commentary still to be added.

# SYMS: EGSDisplaySetupGTE=0x8001084C GsSetFlatLight=0x800EFD3C
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayFindHMDBoneNormalFacing
	.ent	EGSDisplayFindHMDBoneNormalFacing
EGSDisplayFindHMDBoneNormalFacing:
	addiu	$sp, $sp, -80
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
	slti	$at, $a1, 15
	beq	$at, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C5E8
	addu	$v0, $zero, $zero
	bltz	$a1, .LEGSDisplayFindHMDBoneNormalFacing_C5E8
	addiu	$t1, $zero, 255
	sw	$t1, 12($a2)
	addu	$s0, $a0, $zero
	addu	$s1, $a1, $zero
	addu	$s2, $a2, $zero
	addu	$s3, $a3, $zero
	addu	$a1, $a2, $zero
	jal	GsSetFlatLight
	addiu	$a0, $zero, 2
	addu	$a0, $s0, $zero
	addu	$a1, $s1, $zero
	addu	$a2, $s2, $zero
	addu	$a3, $s3, $zero
	cfc2	$t0, $17
	nop
	andi	$t0, $t0, 0xffff
	ctc2	$zero, $13
	ctc2	$zero, $14
	ctc2	$zero, $15
	ctc2	$zero, $16
	ctc2	$t0, $17
	ctc2	$zero, $18
	ctc2	$zero, $19
	ctc2	$zero, $20
	addiu	$s1, $a0, 36
	lw	$t1, 8($a0)
	addiu	$s2, $a0, 36
	sll	$t2, $t1, 0x2
	add	$s2, $s2, $t2
	lw	$t1, 24($a3)
	lw	$s3, 4($a0)
.LEGSDisplayFindHMDBoneNormalFacing_C508:
	beq	$a1, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C524
	addiu	$s3, $s3, -1
	lw	$t0, 0($s2)
	addiu	$t1, $t1, 4
	addi	$a1, $a1, -1
	j	.LEGSDisplayFindHMDBoneNormalFacing_C508
	addu	$s2, $s2, $t0
.LEGSDisplayFindHMDBoneNormalFacing_C524:
	lw	$a0, 0($t1)
	jal	EGSDisplaySetupGTE
	nop
	lw	$s7, 52($s2)
	addiu	$fp, $s2, 68
	beq	$s7, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C5BC
	addu	$v0, $zero, $zero
	lw	$s7, 8($s2)
	addu	$t7, $fp, $zero
.LEGSDisplayFindHMDBoneNormalFacing_C548:
	addiu	$s7, $s7, -1
	bne	$s7, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C548
	addiu	$fp, $fp, 24
	addu	$t8, $fp, $zero
	lh	$s7, 52($s2)
	lui	$t0, 0x34ff
	ori	$t0, $t0, 0xffff
	mtc2	$t0, $6
	mtc2	$zero, $8
	addu	$t3, $zero, $zero
	addu	$t4, $zero, $zero
.LEGSDisplayFindHMDBoneNormalFacing_C574:
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	nop
	nop
	.word	0x4ae80413		# NCDS
	mfc2	$t0, $22
	mfc2	$t1, $21
	mfc2	$t2, $20
	andi	$t0, $t0, 0xff
	slt	$at, $t3, $t0
	beq	$at, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C5AC
	addi	$s7, $s7, -1
	addu	$t4, $fp, $zero
	addu	$t3, $t0, $zero
.LEGSDisplayFindHMDBoneNormalFacing_C5AC:
	addiu	$fp, $fp, 8
	bne	$s7, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C574
	nop
	addu	$v0, $t4, $zero
.LEGSDisplayFindHMDBoneNormalFacing_C5BC:
	beq	$v0, $zero, .LEGSDisplayFindHMDBoneNormalFacing_C5E8
	nop
	sub	$t0, $v0, $t8
	add	$t0, $t0, $t7
	lh	$t1, 0($t0)
	lh	$t2, 2($t0)
	lh	$t3, 4($t0)
	sw	$t1, 0($a2)
	sw	$t2, 4($a2)
	sw	$t3, 8($a2)
	sw	$v0, 12($a2)
.LEGSDisplayFindHMDBoneNormalFacing_C5E8:
	addu	$s0, $v0, $zero
	lui	$a1, 0x8002
	addiu	$a1, $a1, -16916
	jal	GsSetFlatLight
	addiu	$a0, $zero, 2
	addu	$v0, $s0, $zero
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
	addiu	$sp, $sp, 80
	jr	$ra
	nop
	.end	EGSDisplayFindHMDBoneNormalFacing
