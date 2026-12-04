# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x80018E90, 464 bytes. The SF3 source below assembles
# byte-exact at the SF2 address unchanged (SF3 address 0x800192D8; only absolute jump targets move with the routine).
# EGSDisplayGetGMDTextureInfo - SF3 retail SCUS_946.40 0x800192D8, 464 bytes (SF2 SYPHON.MAP name; 114/116 words identical to SF2 retail 0x800188D8).
#
# Judged hand-written assembly: trapping addi/sub throughout, all s-registers plus fp saved in a 108-byte frame, fp used as a
# scratch register, copies encoded as addu rd, rs, zero and every branch delay slot left as nop.
# Walks the GMD model's polygon words (count at +4, packets from +24) and checks that they all share one texture page and
# one CLUT row; fills the texture info record at a1 (page, UV origin and half-width/height, 768, CLUT) and returns 0, or
# returns 1 / 2 when the texture page / CLUT differs between polygons.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayGetGMDTextureInfo
	.ent	EGSDisplayGetGMDTextureInfo
EGSDisplayGetGMDTextureInfo:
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
	lhu	$s7, 4($a0)
	addiu	$s1, $a0, 24
	addu	$s0, $zero, $zero
	addu	$s2, $zero, $zero
	ori	$s3, $zero, 0xffff
	addu	$s4, $zero, $zero
.L_931C:
	lw	$v1, 0($s1)
	nop
	addu	$t0, $v1, $zero
	srl	$fp, $t0, 0x10
	andi	$fp, $fp, 0x1f
	andi	$t1, $fp, 0xf
	addi	$t1, $t1, -6
	bgez	$t1, .L_9344
	nop
	addi	$fp, $fp, 6
.L_9344:
	beq	$s2, $zero, .L_9354
	nop
	bne	$s2, $fp, .L_9498
	nop
.L_9354:
	addu	$s2, $fp, $zero
	srl	$fp, $t0, 0x18
	andi	$fp, $fp, 0x7f
	addi	$fp, $fp, 480
	beq	$s0, $zero, .L_9374
	nop
	bne	$s0, $fp, .L_94A0
	nop
.L_9374:
	addu	$s0, $fp, $zero
	andi	$t0, $t0, 0xffff
	slt	$at, $s4, $t0
	beq	$at, $zero, .L_938C
	nop
	addu	$s4, $t0, $zero
.L_938C:
	slt	$at, $s3, $t0
	bne	$at, $zero, .L_939C
	nop
	addu	$s3, $t0, $zero
.L_939C:
	lw	$t1, 4($s1)
	nop
	andi	$t0, $t1, 0xffff
	slt	$at, $s4, $t0
	beq	$at, $zero, .L_93B8
	nop
	addu	$s4, $t0, $zero
.L_93B8:
	slt	$at, $s3, $t0
	bne	$at, $zero, .L_93C8
	nop
	addu	$s3, $t0, $zero
.L_93C8:
	srl	$t1, $t1, 0x10
	andi	$t0, $t1, 0xffff
	slt	$at, $s4, $t0
	beq	$at, $zero, .L_93E0
	nop
	addu	$s4, $t0, $zero
.L_93E0:
	slt	$at, $s3, $t0
	bne	$at, $zero, .L_93F0
	nop
	addu	$s3, $t0, $zero
.L_93F0:
	addiu	$s7, $s7, -1
	bgtz	$s7, .L_931C
	addiu	$s1, $s1, 16
	addu	$v0, $zero, $zero
	sll	$t2, $s2, 0x6
	andi	$t0, $s3, 0xff
	srl	$t0, $t0, 0x1
	add	$t1, $t2, $t0
	sh	$t1, 0($a1)
	srl	$t0, $s3, 0x8
	slti	$at, $s2, 16
	bne	$at, $zero, .L_9428
	nop
	addi	$t0, $t0, 256
.L_9428:
	sh	$t0, 2($a1)
	andi	$t1, $s3, 0xff
	andi	$t2, $s4, 0xff
	sub	$t2, $t2, $t1
	addi	$t2, $t2, 1
	srl	$t2, $t2, 0x1
	sh	$t2, 4($a1)
	srl	$t0, $s3, 0x8
	srl	$t1, $s4, 0x8
	sub	$t1, $t1, $t0
	addi	$t1, $t1, 1
	sh	$t1, 6($a1)
	addiu	$t0, $zero, 768
	sh	$t0, 8($a1)
	sh	$s0, 10($a1)
.L_9464:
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
.L_9498:
	j	.L_9464
	addiu	$v0, $zero, 1
.L_94A0:
	j	.L_9464
	addiu	$v0, $zero, 2
	.end	EGSDisplayGetGMDTextureInfo
