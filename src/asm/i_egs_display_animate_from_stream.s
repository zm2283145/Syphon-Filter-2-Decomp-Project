# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x8001C4F4, 612 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x8001CB3C) except: EGSRotMatYXZ 0x8001C8AC -> 0x8001C264.
# iEGSDisplayAnimateFromStream - SF3 retail SCUS_946.40 0x8001CB3C, 612 bytes (SF2 SYPHON.MAP name)
#
# Judged hand-written assembly: trapping addi stack adjust, hand-ordered saves, non-gcc register discipline; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (labels, ABI register names, GTE command
# names, named call targets); per-instruction commentary still to be added.

# SYMS: EGSRotMatYXZ=0x8001C264
	.set	noreorder
	.set	noat
	.text
	.globl	iEGSDisplayAnimateFromStream
	.ent	iEGSDisplayAnimateFromStream
iEGSDisplayAnimateFromStream:
	addi	$sp, $sp, -44
	sw	$s0, 24($sp)
	sw	$s1, 28($sp)
	sw	$s2, 32($sp)
	sw	$s3, 36($sp)
	sw	$ra, 40($sp)
	addu	$v1, $a0, $zero
	andi	$s3, $a1, 0xff
	lw	$s0, 24($a2)
	lw	$s1, 36($a2)
	addu	$s2, $zero, $zero
	srl	$a2, $a1, 0x10
	addi	$a2, $a2, -1
.LiEGSDisplayAnimateFromStream_CB70:
	beq	$s3, $zero, .LiEGSDisplayAnimateFromStream_CD7C
	andi	$t0, $a3, 0x1
	beq	$t0, $zero, .LiEGSDisplayAnimateFromStream_CD64
	nop
	lh	$t4, 0($s1)
	lh	$t5, 2($s1)
	lh	$t6, 4($s1)
	lbu	$t8, 0($v1)
	lbu	$t1, 1($v1)
	andi	$t0, $t8, 0x80
	bne	$t0, $zero, .LiEGSDisplayAnimateFromStream_CBD8
	sll	$t9, $t8, 0x19
	sra	$t9, $t9, 0x1b
	add	$t4, $t4, $t9
	andi	$t9, $t8, 0x3
	sll	$t9, $t9, 0x1e
	andi	$t1, $t1, 0xe0
	sll	$t1, $t1, 0x16
	or	$t9, $t9, $t1
	sra	$t9, $t9, 0x1b
	add	$t5, $t5, $t9
	sll	$t1, $t1, 0x1b
	sra	$t1, $t1, 0x1b
	add	$t6, $t6, $t1
	j	.LiEGSDisplayAnimateFromStream_CCDC
	addiu	$v1, $v1, 2
.LiEGSDisplayAnimateFromStream_CBD8:
	lbu	$t2, 2($v1)
	andi	$t0, $t8, 0x40
	beq	$t0, $zero, .LiEGSDisplayAnimateFromStream_CC38
	nop
	sll	$t8, $t8, 0x1a
	lbu	$t3, 3($v1)
	andi	$t0, $t1, 0xf0
	sll	$t0, $t0, 0x12
	or	$t8, $t8, $t0
	sra	$t8, $t8, 0x16
	add	$t4, $t4, $t8
	sll	$t1, $t1, 0x1c
	andi	$t0, $t2, 0xfc
	sll	$t0, $t0, 0x14
	or	$t1, $t1, $t0
	sra	$t1, $t1, 0x16
	add	$t5, $t5, $t1
	sll	$t2, $t2, 0x1e
	sll	$t3, $t3, 0x16
	or	$t2, $t2, $t3
	sra	$t2, $t2, 0x16
	add	$t6, $t6, $t2
	j	.LiEGSDisplayAnimateFromStream_CCDC
	addiu	$v1, $v1, 4
.LiEGSDisplayAnimateFromStream_CC38:
	andi	$t0, $t8, 0x20
	bne	$t0, $zero, .LiEGSDisplayAnimateFromStream_CC88
	nop
	sll	$t8, $t8, 0x1b
	andi	$t0, $t1, 0xc0
	sll	$t0, $t0, 0x13
	or	$t8, $t8, $t0
	sra	$t8, $t8, 0x19
	add	$t4, $t4, $t8
	sll	$t1, $t1, 0x1a
	andi	$t0, $t2, 0x80
	sll	$t0, $t0, 0x12
	or	$t1, $t1, $t0
	sra	$t1, $t1, 0x19
	add	$t5, $t5, $t1
	sll	$t2, $t2, 0x19
	sra	$t2, $t2, 0x19
	add	$t6, $t6, $t2
	j	.LiEGSDisplayAnimateFromStream_CCDC
	addiu	$v1, $v1, 3
.LiEGSDisplayAnimateFromStream_CC88:
	andi	$t0, $t8, 0x10
	beq	$t0, $zero, .LiEGSDisplayAnimateFromStream_CC98
	andi	$t0, $t8, 0x1f
	ori	$t0, $t8, 0xe0
.LiEGSDisplayAnimateFromStream_CC98:
	addu	$t8, $t0, $zero
	lbu	$t3, 3($v1)
	sll	$t8, $t8, 0x8
	add	$t8, $t8, $t1
	sll	$t4, $t8, 0x10
	sra	$t4, $t4, 0x10
	sll	$t2, $t2, 0x8
	add	$t2, $t2, $t3
	sll	$t2, $t2, 0x10
	sra	$t5, $t2, 0x10
	lbu	$t1, 4($v1)
	lbu	$t2, 5($v1)
	sll	$t1, $t1, 0x8
	add	$t1, $t1, $t2
	sll	$t1, $t1, 0x10
	sra	$t6, $t1, 0x10
	addiu	$v1, $v1, 6
.LiEGSDisplayAnimateFromStream_CCDC:
	sh	$t4, 0($s1)
	sh	$t5, 2($s1)
	sh	$t6, 4($s1)
	bne	$a2, $zero, .LiEGSDisplayAnimateFromStream_CD3C
	nop
	lb	$t1, 0($v1)
	lb	$t2, 1($v1)
	lb	$t3, 2($v1)
	sll	$t1, $t1, 0x18
	sra	$t1, $t1, 0x18
	sll	$t2, $t2, 0x18
	neg	$t2, $t2
	sra	$t2, $t2, 0x18
	sll	$t3, $t3, 0x18
	sra	$t3, $t3, 0x18
	lw	$a1, 0($s0)
	nop
	lw	$a1, 32($a1)
	nop
	sw	$t1, 20($a1)
	sw	$t2, 24($a1)
	sw	$t3, 28($a1)
	j	.LiEGSDisplayAnimateFromStream_CD54
	addiu	$v1, $v1, 3
.LiEGSDisplayAnimateFromStream_CD3C:
	bne	$s2, $zero, .LiEGSDisplayAnimateFromStream_CD48
	nop
	addiu	$v1, $v1, 3
.LiEGSDisplayAnimateFromStream_CD48:
	lw	$a1, 0($s0)
	nop
	lw	$a1, 32($a1)
.LiEGSDisplayAnimateFromStream_CD54:
	addiu	$t1, $zero, 1
	sw	$t1, 44($a1)
	jal	EGSRotMatYXZ
	addu	$a0, $s1, $zero
.LiEGSDisplayAnimateFromStream_CD64:
	addi	$s1, $s1, 8
	addi	$s0, $s0, 4
	addi	$s2, $s2, 1
	srl	$a3, $a3, 0x1
	j	.LiEGSDisplayAnimateFromStream_CB70
	addi	$s3, $s3, -1
.LiEGSDisplayAnimateFromStream_CD7C:
	addu	$v0, $v1, $zero
	lw	$ra, 40($sp)
	lw	$s3, 36($sp)
	lw	$s2, 32($sp)
	lw	$s1, 28($sp)
	lw	$s0, 24($sp)
	jr	$ra
	addi	$sp, $sp, 44
	.globl	gSortInfo
	.type	gSortInfo, @object
gSortInfo:
	.word	0
	.size	gSortInfo, 4
	.end	iEGSDisplayAnimateFromStream
