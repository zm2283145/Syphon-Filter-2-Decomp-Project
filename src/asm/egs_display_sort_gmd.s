# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x800188E0, 1456 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x80018D28) except: lw	$t0, 6560($t0) -> lw	$t0, -4916($t0); lw	$t1, 6456($t1) -> lw	$t1, -5020($t1); 11996($s3) -> -6436($s3); 11996($at) -> -6436($at); sw	$t0, 6556($at) -> sw	$t0, -4920($at).
# EGSDisplaySortGMD - SF3 retail SCUS_946.40 0x80018D28, 1456 bytes (NAME IS A GUESS by position from the SF2 SYPHON.MAP (SF2 EGSDisplaySortGMD is 1336 bytes))
#
# Judged hand-written assembly: hand-written sort loop: every s-register plus fp saved from 24($sp) in s1..s7,s0,ra,fp order, raw cop2 commands, trapping arithmetic; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (labels, ABI register names, GTE command
# names, named call targets); per-instruction commentary still to be added.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortGMD
	.ent	EGSDisplaySortGMD
EGSDisplaySortGMD:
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
	lui	$t0, 0x8012
	lw	$t0, -4916($t0)
	lui	$t1, 0x8012
	lw	$t1, -5020($t1)
	addi	$t0, $t0, -30
	lui	$at, 0x1f80
	sw	$t0, 16($at)
	lui	$at, 0x1f80
	sw	$t1, 20($at)
	bltz	$a3, .LEGSDisplaySortGMD_8D88
	addu	$t2, $zero, $zero
	srl	$t2, $a3, 0x10
	andi	$a3, $a3, 0xffff
.LEGSDisplaySortGMD_8D88:
	lui	$at, 0x1f80
	sw	$t2, 24($at)
	addu	$t8, $a1, $zero
	sw	$a2, 96($sp)
	lui	$s3, 0x8014
	lw	$s3, -6436($s3)
	lhu	$s7, 4($a0)
	lhu	$s2, 6($a0)
	lhu	$s4, 8($a0)
	add	$s2, $s2, $a0
	add	$s4, $s4, $a0
	addiu	$s1, $a0, 24
	addu	$t7, $a3, $zero
	addu	$t9, $t7, $zero
	lw	$t0, 8($s1)
	addiu	$s0, $zero, 9
	bgez	$t0, .LEGSDisplaySortGMD_8DD4
	addiu	$a3, $zero, 3
	addiu	$a3, $zero, 2
.LEGSDisplaySortGMD_8DD4:
	andi	$a0, $t0, 0xff
	srl	$a1, $t0, 0x8
	andi	$a1, $a1, 0xff
	srl	$a2, $t0, 0x10
	andi	$a2, $a2, 0xff
	sllv	$a0, $a0, $a3
	sllv	$a1, $a1, $a3
	sllv	$a2, $a2, $a3
	addu	$t4, $s2, $a0
	addu	$t5, $s2, $a1
	addu	$t6, $s2, $a2
	addiu	$at, $zero, 3
	beq	$a3, $at, .LEGSDisplaySortGMD_8E18
	nop
	lw	$t4, 0($t4)
	lw	$t5, 0($t5)
	lw	$t6, 0($t6)
.LEGSDisplaySortGMD_8E18:
	addiu	$at, $zero, 3
	beq	$a3, $at, .LEGSDisplaySortGMD_92A4
	lui	$a2, 0xffff
	sll	$a0, $t4, 0x16
	sra	$a0, $a0, 0x16
	andi	$a0, $a0, 0xffff
	sll	$a1, $t4, 0xc
	sra	$a1, $a1, 0x6
	and	$a1, $a1, $a2
	or	$a1, $a1, $a0
	mtc2	$a1, $0
	sra	$t4, $t4, 0x14
	mtc2	$t4, $1
	sll	$a0, $t5, 0x16
	sra	$a0, $a0, 0x16
	andi	$a0, $a0, 0xffff
	sll	$a1, $t5, 0xc
	sra	$a1, $a1, 0x6
	and	$a1, $a1, $a2
	or	$a1, $a1, $a0
	mtc2	$a1, $2
	sra	$t5, $t5, 0x14
	mtc2	$t5, $3
	sll	$a0, $t6, 0x16
	sra	$a0, $a0, 0x16
	andi	$a0, $a0, 0xffff
	sll	$a1, $t6, 0xc
	sra	$a1, $a1, 0x6
	and	$a1, $a1, $a2
	or	$a1, $a1, $a0
	mtc2	$a1, $4
	sra	$t6, $t6, 0x14
	mtc2	$t6, $5
.LEGSDisplaySortGMD_8E9C:
	nop
	nop
	.word	0x4a280030		# RTPT
	addu	$t9, $t7, $zero
	addiu	$t1, $s1, 16
	lw	$t0, 8($t1)
	cfc2	$a0, $13
	lui	$fp, 0x34ff
	ori	$fp, $fp, 0xffff
	bne	$a0, $zero, .LEGSDisplaySortGMD_8ED0
	nop
	lui	$fp, 0x3400
	ori	$fp, $fp, 0xff00
.LEGSDisplaySortGMD_8ED0:
	andi	$a0, $t0, 0xff
	srl	$a1, $t0, 0x8
	andi	$a1, $a1, 0xff
	srl	$a2, $t0, 0x10
	andi	$a2, $a2, 0xff
	sllv	$a0, $a0, $a3
	sllv	$a1, $a1, $a3
	sllv	$a2, $a2, $a3
	addu	$t4, $s2, $a0
	addu	$t5, $s2, $a1
	addu	$t6, $s2, $a2
	addiu	$at, $zero, 3
	beq	$a3, $at, .LEGSDisplaySortGMD_8F14
	nop
	lw	$t4, 0($t4)
	lw	$t5, 0($t5)
	lw	$t6, 0($t6)
.LEGSDisplaySortGMD_8F14:
	lw	$t0, 8($s1)
	lui	$t1, 0x1f80
	lw	$t1, 24($t1)
	nop
	beq	$t1, $zero, .LEGSDisplaySortGMD_8F4C
	nop
	mfc2	$s6, $16
	mfc2	$t1, $17
	mfc2	$t2, $18
	add	$s6, $s6, $t1
	add	$s6, $s6, $t2
	srl	$s6, $s6, 0x2
	j	.LEGSDisplaySortGMD_8F8C
	addi	$s6, $s6, 4
.LEGSDisplaySortGMD_8F4C:
	mfc2	$s6, $16
	mfc2	$t1, $17
	nop
	slt	$at, $s6, $t1
	bne	$at, $zero, .LEGSDisplaySortGMD_8F68
	nop
	addu	$s6, $t1, $zero
.LEGSDisplaySortGMD_8F68:
	mfc2	$t1, $18
	nop
	slt	$at, $s6, $t1
	bne	$at, $zero, .LEGSDisplaySortGMD_8F80
	nop
	addu	$s6, $t1, $zero
.LEGSDisplaySortGMD_8F80:
	add	$t1, $s6, $s6
	add	$s6, $s6, $t1
	srl	$s6, $s6, 0x2
.LEGSDisplaySortGMD_8F8C:
	.word	0x4b400006		# NCLIP
	srl	$t2, $t0, 0x18
	andi	$t2, $t2, 0x7f
	addiu	$at, $zero, 1
	bne	$t2, $at, .LEGSDisplaySortGMD_8FB0
	nop
	andi	$t2, $t8, 0x80
	bne	$t2, $zero, .LEGSDisplaySortGMD_925C
	srl	$t2, $t0, 0x18
.LEGSDisplaySortGMD_8FB0:
	andi	$t2, $t2, 0x7f
	bne	$t2, $zero, .LEGSDisplaySortGMD_8FCC
	andi	$t2, $t8, 0x10
	beq	$t2, $zero, .LEGSDisplaySortGMD_925C
	nop
	lui	$at, 0x8000
	or	$t9, $t9, $at
.LEGSDisplaySortGMD_8FCC:
	mfc2	$t0, $24
	nop
	bltz	$t0, .LEGSDisplaySortGMD_925C
	nop
	swc2	$13, 20($s3)
	swc2	$14, 32($s3)
	swc2	$12, 8($s3)
	andi	$at, $t7, 0x20
	bne	$at, $zero, .LEGSDisplaySortGMD_8FFC
	lw	$v1, 0($s1)
	nop
	bgez	$v1, .LEGSDisplaySortGMD_9004
.LEGSDisplaySortGMD_8FFC:
	lui	$t1, 0x200
	or	$fp, $fp, $t1
.LEGSDisplaySortGMD_9004:
	bgez	$t9, .LEGSDisplaySortGMD_907C
	nop
	mtc2	$fp, $20
	mtc2	$fp, $21
	mtc2	$fp, $22
	andi	$a2, $t9, 0xff
	addiu	$at, $zero, 66
	beq	$a2, $at, .LEGSDisplaySortGMD_904C
	nop
	addiu	$at, $zero, 129
	bne	$a2, $at, .LEGSDisplaySortGMD_9060
	nop
	addu	$t0, $v1, $zero
	lui	$a2, 0x7f
	and	$a2, $a2, $t0
	lui	$t1, 0x100
	j	.LEGSDisplaySortGMD_9178
	or	$a2, $a2, $t1
.LEGSDisplaySortGMD_904C:
	lui	$a2, 0xff9f
	ori	$a2, $a2, 0xffff
	and	$v1, $v1, $a2
	j	.LEGSDisplaySortGMD_9070
	addiu	$a2, $zero, 3
.LEGSDisplaySortGMD_9060:
	lui	$a2, 0xff9f
	ori	$a2, $a2, 0xffff
	and	$v1, $v1, $a2
	addiu	$a2, $zero, 1
.LEGSDisplaySortGMD_9070:
	sll	$a2, $a2, 0x15
	j	.LEGSDisplaySortGMD_916C
	or	$v1, $v1, $a2
.LEGSDisplaySortGMD_907C:
	lw	$t3, 12($s1)
	nop
	andi	$a0, $t3, 0xff
	srl	$a1, $t3, 0x8
	andi	$a1, $a1, 0xff
	srl	$a2, $t3, 0x10
	andi	$a2, $a2, 0xff
	sllv	$a0, $a0, $a3
	sllv	$a1, $a1, $a3
	sllv	$a2, $a2, $a3
	addu	$t0, $s4, $a0
	lw	$t0, 0($t0)
	nop
	andi	$t1, $t0, 0xff
	sll	$t1, $t1, 0x18
	sra	$t1, $t1, 0x12
	andi	$t1, $t1, 0xffff
	andi	$t2, $t0, 0xff00
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x2
	or	$t2, $t2, $t1
	mtc2	$t2, $0
	sll	$t0, $t0, 0x8
	sra	$t0, $t0, 0x12
	mtc2	$t0, $1
	addu	$t0, $s4, $a1
	lw	$t0, 0($t0)
	nop
	andi	$t1, $t0, 0xff
	sll	$t1, $t1, 0x18
	sra	$t1, $t1, 0x12
	andi	$t1, $t1, 0xffff
	andi	$t2, $t0, 0xff00
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x2
	or	$t2, $t2, $t1
	mtc2	$t2, $2
	sll	$t0, $t0, 0x8
	sra	$t0, $t0, 0x12
	mtc2	$t0, $3
	addu	$t0, $s4, $a2
	lw	$t0, 0($t0)
	nop
	andi	$t1, $t0, 0xff
	sll	$t1, $t1, 0x18
	sra	$t1, $t1, 0x12
	andi	$t1, $t1, 0xffff
	andi	$t2, $t0, 0xff00
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x2
	or	$t2, $t2, $t1
	mtc2	$t2, $4
	sll	$t0, $t0, 0x8
	sra	$t0, $t0, 0x12
	mtc2	$t0, $5
	mtc2	$fp, $6
	mtc2	$zero, $8
	nop
	nop
	.word	0x4af80416		# NCDT
.LEGSDisplaySortGMD_916C:
	addu	$t0, $v1, $zero
	lui	$a2, 0xff
	and	$a2, $a2, $t0
.LEGSDisplaySortGMD_9178:
	srl	$t1, $t0, 0x18
	andi	$t1, $t1, 0x7f
	addi	$t1, $t1, 480
	andi	$t0, $t0, 0xffff
	lui	$a1, 0x30
	sll	$t1, $t1, 0x16
	or	$t1, $t1, $a1
	or	$t0, $t0, $t1
	lw	$t1, 4($s1)
	sw	$t0, 12($s3)
	andi	$t0, $t1, 0xffff
	or	$t0, $t0, $a2
	srl	$at, $t0, 0x10
	andi	$at, $at, 0xf
	addi	$at, $at, -6
	bgez	$at, .LEGSDisplaySortGMD_91C0
	lui	$at, 0x6
	add	$t0, $t0, $at
.LEGSDisplaySortGMD_91C0:
	sw	$t0, 24($s3)
	srl	$t0, $t1, 0x10
	sw	$t0, 36($s3)
	lui	$t0, 0x1f80
	lw	$t0, 24($t0)
	addi	$s6, $s6, 2
	beq	$t0, $zero, .LEGSDisplaySortGMD_91FC
	nop
	sub	$s6, $s6, $t0
	addiu	$t2, $zero, -4
	and	$t0, $s6, $t2
	lw	$t1, 96($sp)
	nop
	j	.LEGSDisplaySortGMD_9220
	addu	$t0, $t0, $t1
.LEGSDisplaySortGMD_91FC:
	andi	$t0, $s6, 0xfffc
	lw	$t1, 96($sp)
	lui	$t2, 0x1f80
	lw	$t2, 20($t2)
	addu	$t0, $t0, $t1
	slt	$at, $t0, $t2
	beq	$at, $zero, .LEGSDisplaySortGMD_9220
	nop
	addu	$t0, $t2, $zero
.LEGSDisplaySortGMD_9220:
	lw	$t1, 0($t0)
	nop
	sw	$t1, 0($s3)
	sb	$s0, 3($s3)
	sw	$s3, 0($t0)
	sb	$zero, 3($t0)
	swc2	$20, 4($s3)
	swc2	$21, 16($s3)
	swc2	$22, 28($s3)
	addiu	$s3, $s3, 40
	lui	$t1, 0x1f80
	lw	$t1, 16($t1)
	nop
	slt	$at, $t1, $s3
	bne	$at, $zero, .LEGSDisplaySortGMD_92C4
.LEGSDisplaySortGMD_925C:
	addiu	$s7, $s7, -1
	bgtz	$s7, .LEGSDisplaySortGMD_8E18
	addiu	$s1, $s1, 16
.LEGSDisplaySortGMD_9268:
	lui	$at, 0x8014
	sw	$s3, -6436($at)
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
	addu	$v0, $zero, $zero
.LEGSDisplaySortGMD_92A4:
	lwc2	$0, 0($t4)
	lwc2	$1, 4($t4)
	lwc2	$2, 0($t5)
	lwc2	$3, 4($t5)
	lwc2	$4, 0($t6)
	lwc2	$5, 4($t6)
	j	.LEGSDisplaySortGMD_8E9C
	nop
.LEGSDisplaySortGMD_92C4:
	addiu	$t0, $zero, 1
	lui	$at, 0x8012
	sw	$t0, -4920($at)
	j	.LEGSDisplaySortGMD_9268
	nop
	.end	EGSDisplaySortGMD
