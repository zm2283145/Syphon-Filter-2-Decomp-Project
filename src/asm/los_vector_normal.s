# LOSVectorNormal - SF2 retail SCUS_944.51 0x80099D84, 304 bytes. Name from the SF2 prototype SYPHON.MAP.
#
# Judged hand-written assembly: trapping add/addi/neg/sub (10 instructions: neg@0x80099D98, neg@0x80099DA4, neg@0x80099DB0, sub@0x80099DD0, add@0x80099E0C, add@0x80099E10, sub@0x80099E30, addi@0x80099E38 ...); no stack frame; t-registers / s-registers used without saves; raw cop2 instructions. SF3 main-b matched the same routine as assembly
# (SF3 src/asm/los_vector_normal.s); the SF1/SF2/SF3 C-matched functions never show trapping add/addi/sub (calibration in
# SF3 agents/_wip/main-a/asm/EVIDENCE.md).
# Normalises the vector at a0 into a1 (Sony VectorNormal algorithm: LZCS/LZCR scaling, SQR, inverse square root from the
# halfword table _nrm_dat at 0x800BE254, GPF).
# Draft by SF2 main-b (round 6) from the retail disassembly (dis2s.py), verified byte-exact with GNU as
# -march=r3000 -mabi=32 -EL -no-pad-sections.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSVectorNormal
	.ent	LOSVectorNormal
LOSVectorNormal:
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	bgez	$t0, .LLOSVectorNormal_9D9C
	addu	$t3, $t0, $zero
	neg	$t3, $t0
.LLOSVectorNormal_9D9C:
	bgez	$t1, .LLOSVectorNormal_9DA8
	addu	$t4, $t1, $zero
	neg	$t4, $t1
.LLOSVectorNormal_9DA8:
	bgez	$t2, .LLOSVectorNormal_9DB4
	addu	$t5, $t2, $zero
	neg	$t5, $t2
.LLOSVectorNormal_9DB4:
	or	$t3, $t3, $t4
	or	$t3, $t3, $t5
	mtc2	$t3, $30
	nop
	nop
	mfc2	$t3, $31
	addiu	$t4, $zero, 18
	sub	$t4, $t4, $t3
	blez	$t4, .LLOSVectorNormal_9DE8
	nop
	srav	$t0, $t0, $t4
	srav	$t1, $t1, $t4
	srav	$t2, $t2, $t4
.LLOSVectorNormal_9DE8:
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4aa00428		# SQR
	mfc2	$t3, $25
	mfc2	$t4, $26
	mfc2	$t5, $27
	add	$t3, $t3, $t4
	add	$v0, $t3, $t5
	mtc2	$v0, $30
	nop
	nop
	mfc2	$v1, $31
	addiu	$at, $zero, -2
	and	$v1, $v1, $at
	addiu	$t6, $zero, 31
	sub	$t6, $t6, $v1
	sra	$t6, $t6, 0x1
	addi	$t3, $v1, -24
	bltz	$t3, .LLOSVectorNormal_9E4C
	nop
	j	.LLOSVectorNormal_9E58
	sllv	$t4, $v0, $t3
.LLOSVectorNormal_9E4C:
	addiu	$t3, $zero, 24
	sub	$t3, $t3, $v1
	srav	$t4, $v0, $t3
.LLOSVectorNormal_9E58:
	addi	$t4, $t4, -64
	sll	$t4, $t4, 0x1
	lui	$at, 0x800c
	addu	$at, $at, $t4
	lh	$t5, -7596($at)
	nop
	mtc2	$t5, $8
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4b90003d		# GPF
	mfc2	$t0, $25
	mfc2	$t1, $26
	mfc2	$t2, $27
	srav	$t0, $t0, $t6
	srav	$t1, $t1, $t6
	srav	$t2, $t2, $t6
	sw	$t0, 0($a1)
	sw	$t1, 4($a1)
	jr	$ra
	sw	$t2, 8($a1)
	.end	LOSVectorNormal
