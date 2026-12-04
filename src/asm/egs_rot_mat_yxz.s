# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x8001C264, 656 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x8001C8AC) except: rcossin_tbl 0x8011AA6C -> 0x80117D98.
# EGSRotMatYXZ - SF3 retail SCUS_946.40 0x8001C8AC, 656 bytes (SF2 SYPHON.MAP name).
#
# Judged hand-written assembly: t7 is the first temporary (lh t7,0(a0)), t0-t9 throughout and v1 never written (1 of 1151
# gcc leaf functions), the return value is set by addu v0,a1,zero at entry, sine/cosine pairs are fetched through $at
# from the packed rcossin_tbl (0x80117D98, sin in the low and cos in the high halfword); its only caller is the
# hand-written iEGSDisplayAnimateFromStream. Same shape as the PsyQ libgte RotMatrixYXZ routine.
# MATRIX *EGSRotMatYXZ(SVECTOR *angles /*a0*/, MATRIX *m /*a1*/): builds the Y*X*Z rotation matrix for the three
# 12-bit angles (negative angles use -sin) and returns m.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: rcossin_tbl=0x80117D98

	.set	noreorder
	.set	noat
	.text
	.globl	EGSRotMatYXZ
	.ent	EGSRotMatYXZ
EGSRotMatYXZ:
	lh	$t7, 0($a0)
	addu	$v0, $a1, $zero
	bgez	$t7, .L_C8F0
	andi	$t9, $t7, 0xfff
	negu	$t7, $t7
	bgez	$t7, .L_C8C8
	andi	$t7, $t7, 0xfff
.L_C8C8:
	sll	$t8, $t7, 0x2
	lui	$at, %hi(rcossin_tbl)
	addu	$at, $at, $t8
	lw	$t9, %lo(rcossin_tbl)($at)
	nop
	sll	$t6, $t9, 0x10
	sra	$t6, $t6, 0x10
	negu	$t3, $t6
	j	.L_C914
	sra	$t0, $t9, 0x10
.L_C8F0:
	sll	$t8, $t9, 0x2
	lui	$at, %hi(rcossin_tbl)
	addu	$at, $at, $t8
	lw	$t9, %lo(rcossin_tbl)($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t3, $t8, 0x10
	negu	$t6, $t3
	sra	$t0, $t9, 0x10
.L_C914:
	lh	$t7, 2($a0)
	nop
	bgez	$t7, .L_C958
	andi	$t9, $t7, 0xfff
	negu	$t7, $t7
	bgez	$t7, .L_C930
	andi	$t7, $t7, 0xfff
.L_C930:
	sll	$t8, $t7, 0x2
	lui	$at, %hi(rcossin_tbl)
	addu	$at, $at, $t8
	lw	$t9, %lo(rcossin_tbl)($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t8, $t8, 0x10
	negu	$t4, $t8
	j	.L_C978
	sra	$t1, $t9, 0x10
.L_C958:
	sll	$t8, $t9, 0x2
	lui	$at, %hi(rcossin_tbl)
	addu	$at, $at, $t8
	lw	$t9, %lo(rcossin_tbl)($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t4, $t8, 0x10
	sra	$t1, $t9, 0x10
.L_C978:
	multu	$t4, $t0
	lh	$t7, 4($a0)
	sh	$t6, 10($a1)
	mflo	$t8
	sra	$t6, $t8, 0xc
	nop
	multu	$t1, $t0
	sh	$t6, 4($a1)
	bgez	$t7, .L_C9E0
	andi	$t9, $t7, 0xfff
	mflo	$t8
	sra	$t6, $t8, 0xc
	sh	$t6, 16($a1)
	negu	$t7, $t7
	bgez	$t7, .L_C9B8
	andi	$t7, $t7, 0xfff
.L_C9B8:
	sll	$t8, $t7, 0x2
	lui	$at, %hi(rcossin_tbl)
	addu	$at, $at, $t8
	lw	$t9, %lo(rcossin_tbl)($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t8, $t8, 0x10
	negu	$t5, $t8
	j	.L_CA0C
	sra	$t2, $t9, 0x10
.L_C9E0:
	mflo	$t7
	sra	$t6, $t7, 0xc
	sh	$t6, 16($a1)
	sll	$t8, $t9, 0x2
	lui	$at, %hi(rcossin_tbl)
	addu	$at, $at, $t8
	lw	$t9, %lo(rcossin_tbl)($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t5, $t8, 0x10
	sra	$t2, $t9, 0x10
.L_CA0C:
	multu	$t5, $t0
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	sh	$t6, 6($a1)
	multu	$t2, $t0
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	nop
	multu	$t4, $t3
	sh	$t6, 8($a1)
	nop
	mflo	$t7
	sra	$t8, $t7, 0xc
	nop
	multu	$t8, $t5
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	nop
	multu	$t1, $t2
	nop
	nop
	mflo	$t7
	sra	$t9, $t7, 0xc
	addu	$t7, $t9, $t6
	multu	$t1, $t5
	sh	$t7, 0($a1)
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	negu	$t7, $t9
	multu	$t8, $t2
	nop
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	addu	$t6, $t7, $t9
	multu	$t1, $t3
	sh	$t6, 2($a1)
	nop
	mflo	$t7
	sra	$t8, $t7, 0xc
	nop
	multu	$t8, $t2
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	nop
	multu	$t4, $t5
	nop
	nop
	mflo	$t7
	sra	$t9, $t7, 0xc
	addu	$t7, $t9, $t6
	multu	$t4, $t2
	sh	$t7, 14($a1)
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	negu	$t7, $t9
	multu	$t8, $t5
	nop
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	addu	$t6, $t7, $t9
	sh	$t6, 12($a1)
	jr	$ra
	nop
	nop
	.end	EGSRotMatYXZ
