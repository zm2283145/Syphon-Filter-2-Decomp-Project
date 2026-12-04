# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x8001BBA4, 612 bytes. The SF3 source below assembles
# byte-exact at the SF2 address unchanged (SF3 address 0x8001C1EC; only absolute jump targets move with the routine).
# EGSDisplayPointColor - SF3 retail SCUS_946.40 0x8001C1EC, 612 bytes (SF2 SYPHON.MAP name; 152/153 words identical to SF2 retail 0x8001B520).
#
# Judged hand-written assembly: trapping add/sub/neg, div without the divide-by-zero / overflow break checks gcc 2.7.2 always
# emits, li into $at for the -1 end-marker compare, all s-registers plus fp saved in an 80-byte frame.
# Walks the model list at a0 (terminated by -1) and, for each model's vertex block (model + model->+36), compares the
# vertices against the point at a1 (+16/+18/+20) to pick the colour for that point.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayPointColor
	.ent	EGSDisplayPointColor
EGSDisplayPointColor:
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
	addiu	$a2, $zero, -4
	addu	$s5, $a0, $zero
	addu	$t9, $zero, $zero
	addu	$s6, $zero, $zero
	addu	$s7, $zero, $zero
	addu	$fp, $zero, $zero
	lh	$t5, 16($a1)
	lh	$t6, 20($a1)
	lh	$t7, 18($a1)
.L_C23C:
	addiu	$a2, $a2, 4
	addu	$t3, $a2, $s5
	lw	$t2, 4($t3)
	addiu	$at, $zero, -1
	beq	$t2, $at, .L_C3CC
	nop
	addu	$a0, $t2, $zero
	lh	$t1, 6($a0)
	nop
	addiu	$t1, $t1, 2
	addiu	$t2, $zero, 3
	div	$zero, $t1, $t2
	lw	$s2, 36($a0)
	nop
	add	$s2, $s2, $a0
	addu	$t0, $s2, $zero
	mflo	$t1
.L_C280:
	lh	$t3, 0($t0)
	lh	$t4, 4($t0)
	sub	$t3, $t3, $t5
	bgez	$t3, .L_C298
	sub	$t4, $t4, $t6
	neg	$t3, $t3
.L_C298:
	addi	$a3, $t3, -350
	bgtz	$a3, .L_C2E8
	nop
	bgez	$t4, .L_C2B0
	nop
	neg	$t4, $t4
.L_C2B0:
	addi	$a3, $t4, -350
	bgtz	$a3, .L_C2E8
	nop
	lhu	$t3, 6($t0)
	addiu	$t9, $t9, 1
	sll	$t2, $t3, 0x3
	andi	$t2, $t2, 0xf8
	addu	$s6, $s6, $t2
	srl	$t2, $t3, 0x2
	andi	$t2, $t2, 0xf8
	addu	$s7, $s7, $t2
	srl	$t2, $t3, 0x7
	andi	$t2, $t2, 0xf8
	addu	$fp, $fp, $t2
.L_C2E8:
	lh	$t3, 8($t0)
	lh	$t4, 12($t0)
	sub	$t3, $t3, $t5
	bgez	$t3, .L_C300
	sub	$t4, $t4, $t6
	neg	$t3, $t3
.L_C300:
	addi	$a3, $t3, -350
	bgtz	$a3, .L_C350
	nop
	bgez	$t4, .L_C318
	nop
	neg	$t4, $t4
.L_C318:
	addi	$a3, $t4, -350
	bgtz	$a3, .L_C350
	nop
	lhu	$t3, 14($t0)
	addiu	$t9, $t9, 1
	sll	$t2, $t3, 0x3
	andi	$t2, $t2, 0xf8
	addu	$s6, $s6, $t2
	srl	$t2, $t3, 0x2
	andi	$t2, $t2, 0xf8
	addu	$s7, $s7, $t2
	srl	$t2, $t3, 0x7
	andi	$t2, $t2, 0xf8
	addu	$fp, $fp, $t2
.L_C350:
	lh	$t3, 16($t0)
	lh	$t4, 20($t0)
	sub	$t3, $t3, $t5
	bgez	$t3, .L_C368
	sub	$t4, $t4, $t6
	neg	$t3, $t3
.L_C368:
	addi	$a3, $t3, -350
	bgtz	$a3, .L_C3B8
	nop
	bgez	$t4, .L_C380
	nop
	neg	$t4, $t4
.L_C380:
	addi	$a3, $t4, -350
	bgtz	$a3, .L_C3B8
	nop
	lhu	$t3, 22($t0)
	addiu	$t9, $t9, 1
	sll	$t2, $t3, 0x3
	andi	$t2, $t2, 0xf8
	addu	$s6, $s6, $t2
	srl	$t2, $t3, 0x2
	andi	$t2, $t2, 0xf8
	addu	$s7, $s7, $t2
	srl	$t2, $t3, 0x7
	andi	$t2, $t2, 0xf8
	addu	$fp, $fp, $t2
.L_C3B8:
	addi	$t1, $t1, -1
	bne	$t1, $zero, .L_C280
	addiu	$t0, $t0, 24
	j	.L_C23C
	nop
.L_C3CC:
	lw	$t0, 24($a1)
	lw	$t1, 28($a1)
	lw	$t2, 32($a1)
	lw	$t3, 36($a1)
	addu	$t0, $t0, $t9
	addu	$t1, $t1, $s6
	addu	$t2, $t2, $s7
	addu	$t3, $t3, $fp
	sw	$t0, 24($a1)
	sw	$t1, 28($a1)
	sw	$t2, 32($a1)
	sw	$t3, 36($a1)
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
	addiu	$sp, $sp, 80
	jr	$ra
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	.end	EGSDisplayPointColor
