# gLOSFace - SF2 retail SCUS_944.51 0x80099604, 380 bytes. Name from the SF2 prototype SYPHON.MAP.
#
# Judged hand-written assembly: trapping add (3 instructions: add@0x8009969C, add@0x800996B4, add@0x800996CC); 28-byte stack frame (not 8-byte aligned; gcc always rounds to 8); raw cop2 instructions. SF3 main-b matched the same routine as assembly
# (SF3 src/asm/los_face.s); the SF1/SF2/SF3 C-matched functions never show trapping add/addi/sub (calibration in
# SF3 agents/_wip/main-a/asm/EVIDENCE.md).
# Despite the g prefix (SYPHON.MAP symbol gLOSFace) this is a routine: one leading nop, then the body that LOSRotBoxV calls
# at gLOSFace+4 (12 calls). Tests one transformed box-face triangle (NCLIP, screen-sign tests) and, when it may be hit,
# transforms it to world space (LosTransformFaceToWorld) and intersects the ray with its plane
# (LOSGeometry_GetIntersectLine2AnimFacePlane). Caller state comes in s0-s4 and the scratchpad (0x1F80000C).
# Draft by SF2 main-b (round 6) from the retail disassembly (dis2s.py), verified byte-exact with GNU as
# -march=r3000 -mabi=32 -EL -no-pad-sections.
# SYMS: LosTransformFaceToWorld=0x8009A11C LOSGeometry_GetIntersectLine2AnimFacePlane=0x8009A7E0
	.set	noreorder
	.set	noat
	.text
	.globl	gLOSFace
	.ent	gLOSFace
gLOSFace:
	nop
	addiu	$sp, $sp, -28
	sw	$ra, 24($sp)
	lui	$t0, 0x1f80
	lw	$t0, 12($t0)
	nop
	bgtz	$t0, .LgLOSFace_9640
	nop
	mfc2	$v0, $12
	mfc2	$t0, $14
	mtc2	$v0, $14
	mtc2	$t0, $12
	addu	$t0, $s1, $zero
	addu	$s1, $s3, $zero
	addu	$s3, $t0, $zero
.LgLOSFace_9640:
	.word	0x4b400006		# NCLIP
	addu	$v0, $zero, $zero
	mfc2	$t0, $24
	nop
	blez	$t0, .LgLOSFace_9774
	nop
	mfc2	$t0, $12
	mfc2	$t1, $13
	mfc2	$t2, $14
	xor	$t3, $t0, $t1
	bltz	$t3, .LgLOSFace_9678
	xor	$t3, $t0, $t2
	bgez	$t3, .LgLOSFace_9774
	nop
.LgLOSFace_9678:
	sll	$t0, $t0, 0x10
	sll	$t1, $t1, 0x10
	sll	$t2, $t2, 0x10
	xor	$t3, $t0, $t1
	bltz	$t3, .LgLOSFace_9698
	xor	$t3, $t0, $t2
	bgez	$t3, .LgLOSFace_9774
	nop
.LgLOSFace_9698:
	sll	$s1, $s1, 0x3
	add	$s1, $s1, $s4
	lw	$t7, 4($s1)
	lw	$t8, 8($s1)
	sw	$t7, 48($s0)
	sw	$t8, 52($s0)
	sll	$s2, $s2, 0x3
	add	$s2, $s2, $s4
	lw	$t7, 4($s2)
	lw	$t8, 8($s2)
	sw	$t7, 56($s0)
	sw	$t8, 60($s0)
	sll	$s3, $s3, 0x3
	add	$s3, $s3, $s4
	lw	$t7, 4($s3)
	lw	$t8, 8($s3)
	sw	$t7, 64($s0)
	sw	$t8, 68($s0)
	lui	$t7, 0x8013
	addiu	$t7, $t7, 24812
	addiu	$t8, $s0, 48
	sw	$t8, 24($t7)
	addiu	$t8, $t8, 8
	sw	$t8, 28($t7)
	addiu	$t8, $t8, 8
	sw	$t8, 32($t7)
	lui	$t7, 0x800a
	lw	$t7, -26752($t7)
	nop
	lw	$t8, 72($t7)
	lui	$t7, 0x8011
	addiu	$t7, $t7, -15436
	beq	$t8, $zero, .LgLOSFace_9740
	nop
	lw	$t8, 12($t8)
	nop
	beq	$t7, $t8, .LgLOSFace_9740
	nop
	lui	$a0, 0x8013
	addiu	$a0, $a0, 24812
	jal	LosTransformFaceToWorld
	addu	$a1, $t8, $zero
.LgLOSFace_9740:
	lui	$a0, 0x800a
	lw	$a0, -26748($a0)
	lui	$t7, 0x800a
	lw	$t7, -26752($t7)
	lui	$a1, 0x8013
	addiu	$a1, $a1, 24812
	addiu	$a2, $t7, 32
	jal	LOSGeometry_GetIntersectLine2AnimFacePlane
	addiu	$a3, $t7, 16
	beq	$v0, $zero, .LgLOSFace_9770
	addiu	$v0, $zero, 1
	addu	$v0, $zero, $zero
.LgLOSFace_9770:
	lw	$ra, 24($sp)
.LgLOSFace_9774:
	addiu	$sp, $sp, 28
	jr	$ra
	nop
	.end	gLOSFace
