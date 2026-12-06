# EGSDisplaySortSector - SF2 retail SCUS_944.51 0x8001DA48, 6172 bytes.
#
# SYPHON.MAP name by position (EGSDisplaySortSector, prototype 0x8001D4CC, after gCollidePolys), as SF3 names its copy.
# Same routine as SF3 src/asm/egs_display_sort_sector.s (SF3 0x8001E07C, 6308 bytes) and SF1 src/asm/iegs_display_800d40a4.s
# (5504 bytes), both hand-written assembly matches. As in SF3, the retail report splits the block at 0x8001EAFC, an internal entry
# (iegsSortSectorPart2, name as in SF3, a guess) that is reached by branches from the first part and called from 0x800EBD84, so the
# whole 0x8001DA48-0x8001F264 block is one source file. Internal code addresses (0x8001DA84, 0x8001E6AC) and the callee at
# 0x8001125C are loaded as absolute lui/addiu constants exactly as in retail.
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=146@0x8001DAE0,0x8001DB7C,0x8001DC90,0x8001DC98|at_arith=66@0x8001DB14,0x8001DB18,0x8001DBB4,0x8001DBB8|gte=115|addi_sp=0|frame=-108|first=addiu $29,$29,-108
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortSector
	.ent	EGSDisplaySortSector
EGSDisplaySortSector:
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
	lui	$t5, 0x8002
	addiu	$t5, $t5, -6484
	j	.LEGSDisplaySortSector_DA8C
	addiu	$t8, $zero, 1
	bgez	$t7, .LEGSDisplaySortSector_F150
	nop
.LEGSDisplaySortSector_DA8C:
	lui	$t1, 0x8001
	addiu	$t1, $t1, 4700
	lui	$t7, 0x8002
	addiu	$t7, $t7, -9596
	jalr	$t0, $t1
	addiu	$t6, $zero, 0
	lui	$v1, 0x1f80
	sw	$a3, 80($sp)
	lui	$t0, 0x8012
	lw	$t0, -4896($t0)
	lui	$t1, 0x8012
	lw	$t1, -4880($t1)
	sw	$t0, 920($v1)
	sb	$t1, 923($v1)
	sb	$zero, 1012($v1)
	lui	$t0, 0x8012
	lw	$t0, -4732($t0)
	lui	$t1, 0x8012
	lw	$t1, -4916($t1)
	lh	$t2, 2($a0)
	sh	$t0, 1018($v1)
	addi	$t1, $t1, -40
	lui	$at, 0x1f80
	sw	$t1, 1008($at)
	sb	$t2, 1015($v1)
	cfc2	$t4, $26
	andi	$t1, $a1, 0xffff
	mult	$t4, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t0
	lui	$at, 0x1
	slt	$at, $t0, $at
	bne	$at, $zero, .LEGSDisplaySortSector_DB24
	nop
	ori	$t0, $zero, 0xffff
.LEGSDisplaySortSector_DB24:
	lui	$t1, 0xffff
	and	$a1, $a1, $t1
	or	$a1, $a1, $t0
	addiu	$t1, $zero, 5
	mult	$t4, $t1
	lb	$t0, 11($a3)
	lw	$t2, 16($a3)
	lui	$t1, 0x8012
	lb	$t1, -2812($t1)
	nop
	sll	$t1, $t1, 0x7
	lw	$t2, 40($t2)
	andi	$t0, $t0, 0x40
	sw	$t0, 924($v1)
	addu	$t3, $t0, $zero
	srl	$t2, $t2, 0x14
	andi	$t2, $t2, 0x1
	or	$t1, $t1, $t2
	sb	$t1, 1014($v1)
	sw	$zero, 940($v1)
	mflo	$t0
	srl	$t1, $t0, 0x1
	add	$t0, $t0, $t1
	sh	$t0, 1016($v1)
	beq	$t3, $zero, .LEGSDisplaySortSector_DB90
	addiu	$t1, $zero, 192
	andi	$t1, $a1, 0xffff
.LEGSDisplaySortSector_DB90:
	cfc2	$t3, $26
	nop
	addu	$t0, $t3, $zero
	mult	$t0, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t2
	slti	$at, $t2, 1024
	bne	$at, $zero, .LEGSDisplaySortSector_DBC4
	nop
	addiu	$t2, $zero, 1023
.LEGSDisplaySortSector_DBC4:
	addiu	$t1, $zero, 120
	mult	$t3, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t1
	sll	$t1, $t1, 0x10
	or	$t2, $t2, $t1
	sw	$t2, 928($v1)
	lui	$t0, 0x8012
	lw	$t0, -5000($t0)
	lui	$s3, 0x8014
	lw	$s3, -6436($s3)
	sw	$t0, 936($v1)
	srl	$t0, $a1, 0x10
	sw	$t0, 100($sp)
	andi	$a1, $a1, 0xffff
	mult	$t3, $a1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$a1
	lui	$v0, 0x8012
	addiu	$v0, $v0, 1496
	sw	$v0, 92($sp)
	sw	$a0, 76($sp)
	sw	$a2, 96($sp)
	j	.LEGSDisplaySortSector_DC48
	addiu	$t1, $a0, -4
.LEGSDisplaySortSector_DC40:
	lw	$a0, 76($sp)
	lw	$t1, 104($sp)
.LEGSDisplaySortSector_DC48:
	lw	$fp, 100($sp)
	addiu	$t1, $t1, 4
	lw	$t4, 4($t1)
	addiu	$at, $zero, -1
	beq	$t4, $at, .LEGSDisplaySortSector_F1AC
	nop
	sw	$t1, 104($sp)
	addu	$a0, $t4, $zero
	lw	$v0, 92($sp)
	lui	$v1, 0x1f80
	lh	$t5, 16($v0)
	lh	$t6, 20($v0)
	lh	$t8, 22($v0)
	lui	$s1, 0x8012
	lh	$s1, -4888($s1)
	lh	$t9, 16($a0)
	lh	$t7, 18($a0)
	nop
	sub	$t9, $t7, $t9
	sra	$t9, $t9, 0x1
	sub	$t7, $t7, $t9
	sll	$t7, $t7, 0x10
	lui	$t9, 0x8012
	lw	$t9, -4996($t9)
	nop
	srl	$t0, $t9, 0x2
	add	$t9, $t9, $t0
	srl	$t0, $t0, 0x1
	add	$t9, $t9, $t0
	lh	$s4, 8($a0)
	lh	$s5, 10($a0)
	lh	$s6, 12($a0)
	lh	$s7, 14($a0)
	andi	$t0, $s4, 0xffff
	or	$t0, $t0, $t7
	andi	$t1, $s5, 0xffff
	mtc2	$t0, $0
	mtc2	$t1, $1
	andi	$t1, $s7, 0xffff
	mtc2	$t0, $2
	mtc2	$t1, $3
	andi	$t0, $s6, 0xffff
	or	$t0, $t0, $t7
	mtc2	$t0, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	lui	$t0, 0x1f80
	lw	$t0, 924($t0)
	addu	$s0, $zero, $zero
	beq	$t0, $zero, .LEGSDisplaySortSector_DD7C
	sub	$t0, $s4, $t5
	sub	$t0, $s4, $t5
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_DD7C
	sub	$t1, $s6, $t5
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_DD7C
	sub	$t0, $s5, $t6
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_DD7C
	sub	$t1, $s7, $t6
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_DD7C
	lui	$v1, 0x1f80
	lbu	$t1, 1015($v1)
	nop
	addiu	$at, $zero, 240
	beq	$t1, $at, .LEGSDisplaySortSector_DD7C
	lh	$t1, 18($v0)
	addiu	$s0, $zero, 1
	sw	$v0, 960($v1)
	sh	$t5, 964($v1)
	sh	$t1, 966($v1)
	sh	$t6, 968($v1)
	sh	$t8, 970($v1)
.LEGSDisplaySortSector_DD7C:
	lw	$t1, 1020($v1)
	nop
	sra	$t2, $t1, 0x10
	sll	$t3, $t1, 0x10
	sra	$t3, $t3, 0x10
	sub	$t0, $s4, $t3
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_DDC8
	sub	$t1, $s6, $t3
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_DDC8
	sub	$t0, $s5, $t2
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_DDC8
	sub	$t1, $s7, $t2
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_DDC8
	addi	$t0, $s0, 1
	j	.LEGSDisplaySortSector_DF44
.LEGSDisplaySortSector_DDC8:
	lw	$t1, 936($v1)
	slti	$at, $a1, 1024
	beq	$at, $zero, .LEGSDisplaySortSector_DF44
	addi	$t1, $t1, -16383
	beq	$t1, $zero, .LEGSDisplaySortSector_DF44
	nop
	bne	$s0, $zero, .LEGSDisplaySortSector_DF44
	nop
	mfc2	$t1, $17
	nop
	blez	$t1, .LEGSDisplaySortSector_DE2C
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_DE2C
	nop
	mfc2	$t2, $12
	nop
	sll	$t3, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_DE20
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_DE20:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_DF44
	nop
.LEGSDisplaySortSector_DE2C:
	mfc2	$t1, $18
	nop
	blez	$t1, .LEGSDisplaySortSector_DE7C
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_DE7C
	nop
	mfc2	$t2, $13
	nop
	sll	$t4, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_DE64
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_DE64:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_DF44
	nop
	xor	$t4, $t4, $t3
	bltz	$t4, .LEGSDisplaySortSector_DF44
	nop
.LEGSDisplaySortSector_DE7C:
	mfc2	$t1, $19
	nop
	blez	$t1, .LEGSDisplaySortSector_DECC
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_DECC
	nop
	mfc2	$t2, $14
	nop
	sll	$t4, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_DEB4
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_DEB4:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_DF44
	nop
	xor	$t4, $t4, $t3
	bltz	$t4, .LEGSDisplaySortSector_DF44
	nop
.LEGSDisplaySortSector_DECC:
	andi	$t0, $s6, 0xffff
	or	$t0, $t0, $t7
	andi	$t1, $s5, 0xffff
	mtc2	$t0, $0
	mtc2	$t1, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	mfc2	$t1, $19
	nop
	blez	$t1, .LEGSDisplaySortSector_DC40
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_DC40
	nop
	mfc2	$t2, $14
	nop
	sll	$t4, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_DF24
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_DF24:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_DF44
	nop
	xor	$t4, $t4, $t3
	bltz	$t4, .LEGSDisplaySortSector_DF44
	nop
	j	.LEGSDisplaySortSector_DC40
	nop
.LEGSDisplaySortSector_DF44:
	lw	$t0, 92($sp)
	lui	$t4, 0x8012
	lw	$t4, -4876($t4)
	lui	$v1, 0x1f80
.LEGSDisplaySortSector_DF54:
	addiu	$t0, $t0, 44
	addi	$t4, $t4, -1
	beq	$t4, $zero, .LEGSDisplaySortSector_DFE4
	lw	$t1, 4($t0)
	lh	$t5, 16($t0)
	beq	$t1, $zero, .LEGSDisplaySortSector_DF54
	lh	$t6, 20($t0)
	sub	$t2, $s4, $t5
	addi	$t2, $t2, -304
	bgtz	$t2, .LEGSDisplaySortSector_DF54
	sub	$t3, $s6, $t5
	addi	$t3, $t3, 304
	bltz	$t3, .LEGSDisplaySortSector_DF54
	sub	$t2, $s5, $t6
	addi	$t2, $t2, -304
	bgtz	$t2, .LEGSDisplaySortSector_DF54
	sub	$t3, $s7, $t6
	addi	$t3, $t3, 304
	bltz	$t3, .LEGSDisplaySortSector_DF54
	lh	$t7, 18($t0)
	lbu	$t1, 1015($v1)
	nop
	addiu	$at, $zero, 240
	beq	$t1, $at, .LEGSDisplaySortSector_DF54
	sll	$t2, $s0, 0x4
	add	$t2, $t2, $v1
	lh	$t1, 22($t0)
	sw	$t0, 960($t2)
	sh	$t5, 964($t2)
	sh	$t7, 966($t2)
	sh	$t6, 968($t2)
	sh	$t1, 970($t2)
	addi	$s0, $s0, 1
	addiu	$at, $zero, 3
	bne	$s0, $at, .LEGSDisplaySortSector_DF54
	nop
.LEGSDisplaySortSector_DFE4:
	lh	$t1, 6($a0)
	nop
	addiu	$t1, $t1, 2
	addiu	$t2, $zero, 3
	div	$zero, $t1, $t2
	lw	$s2, 36($a0)
	lui	$v1, 0x1f80
	add	$s2, $s2, $a0
	addu	$t0, $s2, $zero
	lh	$t1, 6($a0)
	addu	$t2, $v1, $zero
	addu	$t8, $zero, $zero
.LEGSDisplaySortSector_E014:
	lhu	$t7, 6($t0)
	addi	$t1, $t1, -1
	srl	$t3, $t7, 0x7
	andi	$t3, $t3, 0xf8
	srl	$t4, $t7, 0x2
	andi	$t4, $t4, 0xf8
	sll	$t5, $t7, 0x3
	andi	$t5, $t5, 0xf8
	or	$t3, $t3, $t8
	sll	$t6, $t3, 0x10
	sll	$t4, $t4, 0x8
	or	$t6, $t6, $t4
	or	$t6, $t6, $t5
	bgez	$t7, .LEGSDisplaySortSector_E054
	lui	$t4, 0x8000
	or	$t6, $t6, $t4
.LEGSDisplaySortSector_E054:
	sw	$zero, 4($t2)
	sw	$t6, 8($t2)
	addiu	$t0, $t0, 8
	addiu	$t8, $t8, 256
	bne	$t1, $zero, .LEGSDisplaySortSector_E014
	addiu	$t2, $t2, 12
	andi	$t0, $fp, 0x8000
	beq	$t0, $zero, .LEGSDisplaySortSector_E220
	nop
	lui	$t3, 0xfe
	ori	$t3, $t3, 0xfefe
	mthi	$t3
	lui	$t6, 0x8012
	lw	$t6, -4976($t6)
	nop
	beq	$t6, $zero, .LEGSDisplaySortSector_E220
	nop
	sw	$t6, 88($sp)
.LEGSDisplaySortSector_E09C:
	lw	$t6, 0($t6)
	nop
	lw	$t0, 4($t6)
	addiu	$t5, $t6, 32
	lb	$t2, 1014($v1)
	andi	$t3, $t0, 0x4
	bne	$t3, $zero, .LEGSDisplaySortSector_E1D4
	andi	$t0, $t0, 0x1
	bne	$t0, $zero, .LEGSDisplaySortSector_E0D4
	andi	$t3, $t2, 0x1
	bne	$t3, $zero, .LEGSDisplaySortSector_E1D4
	nop
	j	.LEGSDisplaySortSector_E0DC
	nop
.LEGSDisplaySortSector_E0D4:
	ori	$t2, $t2, 0x2
	sb	$t2, 1014($v1)
.LEGSDisplaySortSector_E0DC:
	lb	$t0, 1015($v1)
	nop
	bgez	$t0, .LEGSDisplaySortSector_E104
	nop
	lw	$t4, 80($sp)
	nop
	jal	0x8001D17C
	lw	$t4, 12($t4)
	j	.LEGSDisplaySortSector_E10C
	nop
.LEGSDisplaySortSector_E104:
	jal	0x8001D5EC
	nop
.LEGSDisplaySortSector_E10C:
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
	lw	$t3, 12($t6)
	lw	$v0, 16($t6)
	lw	$t4, 20($t6)
	lw	$t8, 24($t6)
	sll	$t4, $t4, 0x10
	or	$v0, $v0, $t4
	lw	$t6, 28($t6)
.LEGSDisplaySortSector_E134:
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
	mfc2	$t9, $17
	mfc2	$t4, $12
	nop
	blez	$t9, .LEGSDisplaySortSector_E184
	nop
	lw	$t5, 8($t2)
	jal	0x8001D50C
	nop
	sw	$t5, 8($t2)
.LEGSDisplaySortSector_E184:
	mfc2	$t9, $18
	mfc2	$t4, $13
	nop
	blez	$t9, .LEGSDisplaySortSector_E1A8
	nop
	lw	$t5, 20($t2)
	jal	0x8001D50C
	nop
	sw	$t5, 20($t2)
.LEGSDisplaySortSector_E1A8:
	mfc2	$t9, $19
	mfc2	$t4, $14
	nop
	blez	$t9, .LEGSDisplaySortSector_E1CC
	nop
	lw	$t5, 32($t2)
	jal	0x8001D50C
	nop
	sw	$t5, 32($t2)
.LEGSDisplaySortSector_E1CC:
	bne	$t1, $zero, .LEGSDisplaySortSector_E134
	addiu	$t2, $t2, 36
.LEGSDisplaySortSector_E1D4:
	lw	$t6, 88($sp)
	nop
	lw	$t6, 8($t6)
	nop
	bne	$t6, $zero, .LEGSDisplaySortSector_E09C
	sw	$t6, 88($sp)
	lb	$t0, 1015($v1)
	lui	$t5, 0x8012
	addiu	$t5, $t5, 2240
	bgez	$t0, .LEGSDisplaySortSector_E218
	nop
	lw	$t4, 80($sp)
	nop
	jal	0x8001D17C
	lw	$t4, 12($t4)
	j	.LEGSDisplaySortSector_E220
	nop
.LEGSDisplaySortSector_E218:
	jal	0x8001D5EC
	nop
.LEGSDisplaySortSector_E220:
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
	lui	$t8, 0x8012
	lw	$t8, -4892($t8)
	lui	$t3, 0xfe
	ori	$t3, $t3, 0xfefe
	mthi	$t3
.LEGSDisplaySortSector_E240:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	mfc2	$s5, $0
	mfc2	$s6, $2
	mfc2	$s7, $4
	.word	0x4a280030		# RTPT
	beq	$s0, $zero, .LEGSDisplaySortSector_E278
	nop
	jal	0x8001D898
	nop
.LEGSDisplaySortSector_E278:
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	swc2	$12, 0($t2)
	swc2	$13, 12($t2)
	swc2	$14, 24($t2)
	bne	$s0, $zero, .LEGSDisplaySortSector_E320
	nop
	lh	$a3, 928($v1)
	lh	$t3, 0($t2)
	mfc2	$t4, $17
	bgez	$t3, .LEGSDisplaySortSector_E2AC
	addu	$t3, $t3, $zero
	neg	$t3, $t3
.LEGSDisplaySortSector_E2AC:
	slt	$at, $a3, $t3
	beq	$at, $zero, .LEGSDisplaySortSector_E2BC
	lui	$t9, 0x1
	or	$t4, $t4, $t9
.LEGSDisplaySortSector_E2BC:
	sw	$t4, 4($t2)
	lh	$t3, 12($t2)
	mfc2	$t4, $18
	bgez	$t3, .LEGSDisplaySortSector_E2D4
	addu	$t3, $t3, $zero
	neg	$t3, $t3
.LEGSDisplaySortSector_E2D4:
	slt	$at, $a3, $t3
	beq	$at, $zero, .LEGSDisplaySortSector_E2E4
	nop
	or	$t4, $t4, $t9
.LEGSDisplaySortSector_E2E4:
	sw	$t4, 16($t2)
	lh	$t3, 24($t2)
	mfc2	$t4, $19
	bgez	$t3, .LEGSDisplaySortSector_E2FC
	addu	$t3, $t3, $zero
	neg	$t3, $t3
.LEGSDisplaySortSector_E2FC:
	slt	$at, $a3, $t3
	beq	$at, $zero, .LEGSDisplaySortSector_E30C
	nop
	or	$t4, $t4, $t9
.LEGSDisplaySortSector_E30C:
	sw	$t4, 28($t2)
	bne	$t1, $zero, .LEGSDisplaySortSector_E240
	addiu	$t2, $t2, 36
	j	.LEGSDisplaySortSector_E364
	nop
.LEGSDisplaySortSector_E320:
	lw	$t4, 4($t2)
	mfc2	$t3, $17
	nop
	or	$t3, $t3, $t4
	sw	$t3, 4($t2)
	lw	$t4, 16($t2)
	mfc2	$t3, $18
	nop
	or	$t3, $t3, $t4
	sw	$t3, 16($t2)
	lw	$t4, 28($t2)
	mfc2	$t3, $19
	nop
	or	$t3, $t3, $t4
	sw	$t3, 28($t2)
	bne	$t1, $zero, .LEGSDisplaySortSector_E240
	addiu	$t2, $t2, 36
.LEGSDisplaySortSector_E364:
	lui	$t0, 0xfe
	ori	$t0, $t0, 0xfefe
	mthi	$t0
	beq	$fp, $zero, .LEGSDisplaySortSector_E4F0
	andi	$t2, $fp, 0x2000
	bne	$t2, $zero, .LEGSDisplaySortSector_E3E4
.LEGSDisplaySortSector_E37C:
	andi	$t2, $fp, 0x1000
	bne	$t2, $zero, .LEGSDisplaySortSector_E48C
.LEGSDisplaySortSector_E384:
	andi	$t2, $fp, 0x4000
	bne	$t2, $zero, .LEGSDisplaySortSector_E398
	nop
.LEGSDisplaySortSector_E390:
	j	.LEGSDisplaySortSector_E4F0
	nop
.LEGSDisplaySortSector_E398:
	lh	$t0, 6($a0)
	addu	$t2, $v1, $zero
	lui	$t3, 0x8002
	lw	$t3, -11920($t3)
	addiu	$t6, $zero, 255
	addiu	$t9, $zero, 1
	lui	$v0, 0x10
	ori	$v0, $v0, 0x10
.LEGSDisplaySortSector_E3B8:
	addu	$t4, $zero, $zero
	addu	$t8, $zero, $zero
	jal	0x8001D50C
	lw	$t5, 20($t2)
	nop
	sw	$t5, 20($t2)
	addi	$t0, $t0, -1
	bne	$t0, $zero, .LEGSDisplaySortSector_E3B8
	addiu	$t2, $t2, 12
	j	.LEGSDisplaySortSector_E390
	nop
.LEGSDisplaySortSector_E3E4:
	addu	$t2, $v1, $zero
	lui	$t8, 0x8012
	lw	$t8, -2828($t8)
	mflo	$t1
	blez	$t8, .LEGSDisplaySortSector_E400
	addiu	$t4, $zero, 2
	sb	$t4, 1012($v1)
.LEGSDisplaySortSector_E400:
	lw	$t4, 8($t2)
	lw	$t5, 20($t2)
	lw	$t6, 32($t2)
	bgtz	$t8, .LEGSDisplaySortSector_E448
	nop
	and	$t4, $t4, $t8
	and	$t5, $t5, $t8
	and	$t6, $t6, $t8
	beq	$t4, $zero, .LEGSDisplaySortSector_E42C
	nop
	addi	$t4, $t4, 4096
.LEGSDisplaySortSector_E42C:
	beq	$t5, $zero, .LEGSDisplaySortSector_E438
	nop
	addi	$t5, $t5, 4096
.LEGSDisplaySortSector_E438:
	beq	$t6, $zero, .LEGSDisplaySortSector_E46C
	nop
	j	.LEGSDisplaySortSector_E46C
	addi	$t6, $t6, 4096
.LEGSDisplaySortSector_E448:
	lui	$t3, 0xff00
	nor	$t9, $t3, $zero
	and	$t9, $t9, $t8
	and	$t4, $t4, $t3
	or	$t4, $t4, $t9
	and	$t5, $t5, $t3
	or	$t5, $t5, $t9
	and	$t6, $t6, $t3
	or	$t6, $t6, $t9
.LEGSDisplaySortSector_E46C:
	sw	$t4, 8($t2)
	sw	$t5, 20($t2)
	sw	$t6, 32($t2)
	addiu	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplaySortSector_E400
	addiu	$t2, $t2, 36
	j	.LEGSDisplaySortSector_E37C
	nop
.LEGSDisplaySortSector_E48C:
	addu	$t2, $v1, $zero
	mflo	$t1
	lui	$t8, 0xff00
	lui	$t7, 0x18
	ori	$t7, $t7, 0x1818
.LEGSDisplaySortSector_E4A0:
	lw	$t4, 8($t2)
	lw	$t5, 20($t2)
	lw	$t6, 32($t2)
	andi	$t3, $t4, 0xff
	addi	$t3, $t3, -24
	bltz	$t3, .LEGSDisplaySortSector_E4DC
	and	$t4, $t4, $t8
	and	$t5, $t5, $t8
	and	$t6, $t6, $t8
	add	$t4, $t4, $t7
	add	$t5, $t5, $t7
	add	$t6, $t6, $t7
	sw	$t4, 8($t2)
	sw	$t5, 20($t2)
	sw	$t6, 32($t2)
.LEGSDisplaySortSector_E4DC:
	addiu	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplaySortSector_E4A0
	addiu	$t2, $t2, 36
	j	.LEGSDisplaySortSector_E384
	nop
.LEGSDisplaySortSector_E4F0:
	lw	$s4, 96($sp)
	lui	$fp, 0x1f80
	lw	$fp, 936($fp)
	lh	$s7, 4($a0)
	addiu	$s1, $a0, 44
	beq	$fp, $zero, .LEGSDisplaySortSector_E520
	addiu	$s5, $zero, 2047
	andi	$s5, $fp, 0xffff
	srl	$fp, $fp, 0x10
	slti	$at, $s5, 4096
	beq	$at, $zero, .LEGSDisplaySortSector_E59C
	nop
.LEGSDisplaySortSector_E520:
	lh	$t1, 6($a0)
	addu	$t2, $v1, $zero
	addu	$t0, $zero, $zero
.LEGSDisplaySortSector_E52C:
	lw	$t3, 4($t2)
	nop
	andi	$t3, $t3, 0xffff
	add	$t4, $t3, $t3
	add	$t3, $t3, $t4
	srl	$t3, $t3, 0x2
	sub	$t3, $t3, $s5
	beq	$t0, $zero, .LEGSDisplaySortSector_E554
	addi	$t0, $t2, -12
	swc2	$22, 8($t0)
.LEGSDisplaySortSector_E554:
	addu	$t0, $zero, $zero
	blez	$t3, .LEGSDisplaySortSector_E580
	sllv	$t3, $t3, $fp
	slti	$at, $t3, 5377
	beq	$at, $zero, .LEGSDisplaySortSector_E580
	nop
	lwc2	$6, 8($t2)
	mtc2	$t3, $8
	addiu	$t0, $zero, 1
	nop
	.word	0x4a780010		# DPCS
.LEGSDisplaySortSector_E580:
	addiu	$t2, $t2, 12
	addi	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplaySortSector_E52C
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_E59C
	addi	$t0, $t2, -12
	swc2	$22, 8($t0)
.LEGSDisplaySortSector_E59C:
	lw	$t8, 0($s1)
	lw	$t1, 4($s1)
	lw	$t2, 8($s1)
	sw	$t8, 944($v1)
	sw	$t1, 948($v1)
	sw	$t2, 952($v1)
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
	lw	$t4, 4($t0)
	lw	$t5, 4($t1)
	lw	$t6, 4($t2)
	bgez	$t8, .LEGSDisplaySortSector_E5FC
	lui	$t7, 0x1
	lw	$t7, 4($t9)
.LEGSDisplaySortSector_E5FC:
	addu	$t4, $t4, $t5
	addu	$t4, $t4, $t6
	addu	$t3, $t4, $t7
	sll	$t3, $t3, 0xd
	bltz	$t3, .LEGSDisplaySortSector_E7EC
	lw	$t3, 4($t0)
	lwc2	$12, 0($t0)
	lwc2	$13, 0($t1)
	lwc2	$14, 0($t2)
	and	$t3, $t3, $t5
	and	$t3, $t3, $t6
	.word	0x4b400006		# NCLIP
	sb	$zero, 1013($v1)
	andi	$t4, $t4, 0xffff
	lui	$t5, 0xfff0
	and	$t3, $t3, $t5
	lb	$t7, 1012($v1)
	mtc2	$zero, $26
	lw	$t5, 8($t0)
	lwc2	$21, 8($t1)
	lwc2	$22, 8($t2)
	sll	$t5, $t5, 0x8
	srl	$t5, $t5, 0x8
	lui	$at, 0x3400
	or	$t5, $t5, $at
	sll	$t7, $t7, 0x18
	or	$t5, $t5, $t7
	mtc2	$t5, $20
	beq	$t3, $zero, .LEGSDisplaySortSector_E67C
	addiu	$t5, $zero, 1
	j	.LEGSDisplaySortSector_EC84
	addu	$t5, $zero, $zero
.LEGSDisplaySortSector_E67C:
	mthi	$t5
	beq	$t8, $zero, .LEGSDisplaySortSector_E7F0
	addi	$s7, $s7, -1
	srl	$s6, $t4, 0x2
	sub	$t4, $s6, $s5
	beq	$fp, $zero, .LEGSDisplaySortSector_E6A4
	sllv	$t4, $t4, $fp
	slti	$at, $t4, 4097
	beq	$at, $zero, .LEGSDisplaySortSector_E7F0
	nop
.LEGSDisplaySortSector_E6A4:
	mfc2	$t7, $24
	lui	$t6, 0xfeff
	bltz	$t7, .LEGSDisplaySortSector_F150
	ori	$t6, $t6, 0xffff
.LEGSDisplaySortSector_E6B4:
	addu	$t4, $t8, $zero
	beq	$s4, $zero, .LEGSDisplaySortSector_E7F0
	nop
	beq	$s6, $zero, .LEGSDisplaySortSector_E7F0
	nop
	sll	$t7, $t8, 0x2
	bgez	$t7, .LEGSDisplaySortSector_E6F0
	nop
	lb	$t1, 922($v1)
	nop
	beq	$t1, $zero, .LEGSDisplaySortSector_E6F0
	lui	$t1, 0x3480
	mtc2	$t1, $20
	mtc2	$t1, $21
	mtc2	$t1, $22
.LEGSDisplaySortSector_E6F0:
	bltz	$t4, .LEGSDisplaySortSector_E80C
	lui	$t4, 0xc00
	lbu	$t7, 1015($v1)
	sll	$t5, $t8, 0x3
	bgez	$t5, .LEGSDisplaySortSector_E728
	lb	$t5, 921($v1)
	nop
	beq	$t5, $zero, .LEGSDisplaySortSector_E724
	lui	$t5, 0x34a0
	ori	$t5, $t5, 0x30f0
	mtc2	$t5, $20
	mtc2	$t5, $21
	mtc2	$t5, $22
.LEGSDisplaySortSector_E724:
	addi	$s6, $s6, 120
.LEGSDisplaySortSector_E728:
	addiu	$at, $zero, 240
	bne	$t7, $at, .LEGSDisplaySortSector_E73C
	nop
	j	.LEGSDisplaySortSector_E748
	addiu	$s6, $zero, 8184
.LEGSDisplaySortSector_E73C:
	slti	$at, $s6, 8185
	bne	$at, $zero, .LEGSDisplaySortSector_E748
	nop
.LEGSDisplaySortSector_E748:
	beq	$s6, $zero, .LEGSDisplaySortSector_E7F0
	srl	$t5, $t8, 0x10
	andi	$t5, $t5, 0x7c0
	ori	$t5, $t5, 0x7830
	sll	$t5, $t5, 0x10
	andi	$t8, $t8, 0xffff
	or	$t8, $t8, $t5
	lui	$t9, 0x900
	addi	$s6, $s6, 2
	andi	$t7, $s6, 0xfffc
	addu	$t0, $t7, $s4
	lw	$t7, 0($t0)
	nop
	or	$t7, $t7, $t9
	sw	$t7, 0($s3)
	lw	$t5, 948($v1)
	nop
	and	$t5, $t5, $t6
	lw	$t6, 952($v1)
	mfc2	$t7, $20
	lui	$at, 0x80
	and	$at, $at, $t5
	bne	$at, $zero, .LEGSDisplaySortSector_E7B4
	lui	$t1, 0x200
	or	$t7, $t7, $t1
	lui	$at, 0x80
	or	$t5, $t5, $at
.LEGSDisplaySortSector_E7B4:
	sw	$t7, 4($s3)
	swc2	$12, 8($s3)
	sw	$t8, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	sw	$t6, 36($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 40
	mthi	$s3
	j	.LEGSDisplaySortSector_EA14
	sb	$zero, 3($t0)
.LEGSDisplaySortSector_E7EC:
	addi	$s7, $s7, -1
.LEGSDisplaySortSector_E7F0:
	addiu	$s1, $s1, 16
	bgtz	$s7, .LEGSDisplaySortSector_E59C
	nop
	j	.LEGSDisplaySortSector_DC40
	nop
.LEGSDisplaySortSector_E804:
	j	.LEGSDisplaySortSector_E7F0
	sb	$zero, -49($s3)
.LEGSDisplaySortSector_E80C:
	lw	$t7, 4($t9)
	sll	$t0, $t8, 0x3
	srl	$t5, $t8, 0x10
	andi	$t5, $t5, 0x7fff
	beq	$t5, $zero, .LEGSDisplaySortSector_E7F0
	andi	$t5, $t5, 0x7c0
	ori	$t5, $t5, 0x7830
	sll	$t5, $t5, 0x10
	andi	$t8, $t8, 0xffff
	or	$t8, $t8, $t5
	andi	$t7, $t7, 0xffff
	srl	$t7, $t7, 0x2
	add	$s6, $s6, $t7
	add	$t7, $s6, $s6
	add	$s6, $s6, $t7
	srl	$s6, $s6, 0x2
	bgez	$t0, .LEGSDisplaySortSector_E878
	lbu	$t7, 1015($v1)
	lb	$t0, 921($v1)
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_E874
	lui	$t0, 0x34a0
	ori	$t0, $t0, 0x30f0
	mtc2	$t0, $20
	mtc2	$t0, $21
	mtc2	$t0, $22
.LEGSDisplaySortSector_E874:
	addi	$s6, $s6, 120
.LEGSDisplaySortSector_E878:
	addiu	$at, $zero, 240
	bne	$t7, $at, .LEGSDisplaySortSector_E888
	nop
	addiu	$s6, $zero, 8188
.LEGSDisplaySortSector_E888:
	slti	$at, $s6, 8185
	bne	$at, $zero, .LEGSDisplaySortSector_E898
	nop
	addiu	$s6, $zero, 8184
.LEGSDisplaySortSector_E898:
	beq	$s6, $zero, .LEGSDisplaySortSector_E7F0
	addi	$s6, $s6, 2
	andi	$t7, $s6, 0xfffc
	addu	$t0, $t7, $s4
	lw	$t7, 0($t0)
	lw	$t5, 948($v1)
	or	$t7, $t7, $t4
	sw	$t7, 0($s3)
	and	$t5, $t5, $t6
	lw	$t6, 952($v1)
	mfc2	$t3, $20
	lui	$at, 0x80
	and	$at, $at, $t5
	bne	$at, $zero, .LEGSDisplaySortSector_E8E0
	lui	$t7, 0x800
	lui	$t7, 0xa00
	lui	$at, 0x80
	or	$t5, $t5, $at
.LEGSDisplaySortSector_E8E0:
	or	$t3, $t3, $t7
	sw	$t3, 4($s3)
	swc2	$12, 8($s3)
	andi	$t7, $t6, 0x800
	beq	$t7, $zero, .LEGSDisplaySortSector_E8FC
	addiu	$t7, $zero, 31
	addiu	$t7, $zero, 15
.LEGSDisplaySortSector_E8FC:
	andi	$t3, $t6, 0x200
	bne	$t3, $zero, .LEGSDisplaySortSector_E998
	sw	$t8, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	andi	$t8, $t8, 0xffff
	add	$t3, $t8, $t7
	srl	$t5, $t5, 0x10
	sll	$t5, $t5, 0x10
	or	$t5, $t5, $t3
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	andi	$t3, $t6, 0x100
	bne	$t3, $zero, .LEGSDisplaySortSector_E968
	addi	$t3, $t8, 16128
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$at, 0($t9)
	sw	$t6, 40($s3)
	sw	$at, 44($s3)
	add	$t3, $t3, $t7
	sw	$t3, 48($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 52
	j	.LEGSDisplaySortSector_EA1C
	sb	$zero, 3($t0)
.LEGSDisplaySortSector_E968:
	addi	$t3, $t8, 7936
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$at, 0($t9)
	sw	$t6, 40($s3)
	sw	$at, 44($s3)
	add	$t3, $t3, $t7
.LEGSDisplaySortSector_E984:
	sw	$t3, 48($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 52
	j	.LEGSDisplaySortSector_EA1C
	sb	$zero, 3($t0)
.LEGSDisplaySortSector_E998:
	add	$t3, $t8, $t7
	sw	$t3, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	andi	$t8, $t8, 0xffff
	srl	$t5, $t5, 0x10
	sll	$t5, $t5, 0x10
	or	$t5, $t5, $t8
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	andi	$t3, $t6, 0x100
	bne	$t3, $zero, .LEGSDisplaySortSector_E9F0
	addi	$t3, $t8, 16128
	add	$t3, $t3, $t7
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$t3, 0($t9)
	sw	$t6, 40($s3)
	sw	$t3, 44($s3)
	j	.LEGSDisplaySortSector_E984
	addi	$t3, $t8, 16128
.LEGSDisplaySortSector_E9F0:
	addi	$t3, $t8, 7936
	add	$t3, $t3, $t7
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$t3, 0($t9)
	sw	$t6, 40($s3)
	sw	$t3, 44($s3)
	j	.LEGSDisplaySortSector_E984
	addi	$t3, $t8, 7936
.LEGSDisplaySortSector_EA14:
	j	.LEGSDisplaySortSector_EA20
	addu	$t9, $zero, $zero
.LEGSDisplaySortSector_EA1C:
	mthi	$zero
.LEGSDisplaySortSector_EA20:
	lh	$t6, 946($v1)
	lh	$t8, 1016($v1)
	lb	$t0, 1013($v1)
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_EA48
	sll	$t0, $t0, 0x8
	andi	$t7, $t6, 0x2000
	or	$t0, $t0, $t7
	j	.LEGSDisplaySortSector_EA4C
	sll	$t8, $t8, 0x1
.LEGSDisplaySortSector_EA48:
	andi	$t0, $t6, 0x2000
.LEGSDisplaySortSector_EA4C:
	mtc2	$t0, $6
	beq	$t0, $zero, .LEGSDisplaySortSector_EA5C
	sll	$t8, $t8, 0x1
	sll	$t8, $t8, 0x1
.LEGSDisplaySortSector_EA5C:
	beq	$t9, $zero, .LEGSDisplaySortSector_EB24
	lw	$t7, 1008($v1)
	lw	$t3, 0($t9)
	andi	$t0, $t6, 0x20
	bne	$t0, $zero, .LEGSDisplaySortSector_EB24
	nop
	mfc2	$t2, $12
	mfc2	$t4, $14
	nop
	mtc2	$t4, $12
	mtc2	$t3, $14
	mfc2	$a3, $24
	nop
	.word	0x4b400006		# NCLIP
	mfc2	$t0, $24
	nop
	bgez	$t0, .LEGSDisplaySortSector_EADC
	nop
	bltz	$a3, .LEGSDisplaySortSector_E804
	nop
.LEGSDisplaySortSector_EAAC:
	lw	$t0, -52($s3)
	lui	$at, 0x300
	sub	$t0, $t0, $at
	sw	$t0, -52($s3)
	lw	$t0, -48($s3)
	lui	$at, 0xff
	ori	$at, $at, 0xffff
	and	$t0, $t0, $at
	lui	$at, 0x3400
	or	$t0, $t0, $at
	j	.LEGSDisplaySortSector_EB1C
	sw	$t0, -48($s3)
.LEGSDisplaySortSector_EADC:
	bgez	$a3, .LEGSDisplaySortSector_EB1C
	nop
	lw	$a3, -24($s3)
	lw	$t0, -20($s3)
	sw	$a3, -48($s3)
	sw	$t0, -44($s3)
	lhu	$a3, -16($s3)
	lw	$t0, -12($s3)
	.globl	iegsSortSectorPart2
iegsSortSectorPart2:
	sh	$a3, -40($s3)
	sw	$t0, -24($s3)
	lw	$a3, -8($s3)
	lw	$t0, -4($s3)
	sw	$a3, -20($s3)
	sw	$t0, -16($s3)
	j	.LEGSDisplaySortSector_EAAC
	nop
.LEGSDisplaySortSector_EB1C:
	mtc2	$t4, $14
	mtc2	$t2, $12
.LEGSDisplaySortSector_EB24:
	beq	$s6, $zero, .LEGSDisplaySortSector_E7F0
	nop
	slt	$at, $t7, $s3
	bne	$at, $zero, .LEGSDisplaySortSector_F250
	nop
	slt	$at, $t8, $s6
	bne	$at, $zero, .LEGSDisplaySortSector_E7F0
	nop
	mfhi	$t7
	jal	0x8001F498
	nop
	beq	$v0, $zero, .LEGSDisplaySortSector_EB60
	nop
	j	.LEGSDisplaySortSector_EB84
	addiu	$a3, $zero, 3
.LEGSDisplaySortSector_EB60:
	mfc2	$t6, $6
	nop
	beq	$t6, $zero, .LEGSDisplaySortSector_E7F0
	nop
	jal	0x8001F2E0
	nop
	beq	$v0, $zero, .LEGSDisplaySortSector_E7F0
	addiu	$a3, $zero, 2
	mfhi	$t7
.LEGSDisplaySortSector_EB84:
	addu	$a0, $s3, $zero
	beq	$t7, $zero, .LEGSDisplaySortSector_EB94
	addi	$a0, $a0, -52
	addi	$a0, $a0, 12
.LEGSDisplaySortSector_EB94:
	addi	$t0, $s6, -80
	bgtz	$t0, .LEGSDisplaySortSector_EBD4
	lb	$t0, 1014($v1)
	bne	$t7, $zero, .LEGSDisplaySortSector_EBAC
	addu	$t3, $zero, $zero
	lw	$t3, 0($t9)
.LEGSDisplaySortSector_EBAC:
	bgez	$t0, .LEGSDisplaySortSector_EBD4
	lh	$t6, 1018($v1)
	nop
	beq	$t6, $zero, .LEGSDisplaySortSector_EBD4
	nop
	jal	0x8001F404
	nop
	addiu	$at, $zero, 3
	beq	$t6, $at, .LEGSDisplaySortSector_E7F0
	nop
.LEGSDisplaySortSector_EBD4:
	lui	$t0, 0x8012
	lw	$t0, -2856($t0)
	lui	$t3, 0x8012
	addiu	$t3, $t3, 4928
	lui	$t5, 0x8012
	lb	$t5, -4687($t5)
	slti	$at, $t0, 95
	beq	$at, $zero, .LEGSDisplaySortSector_E7F0
	sll	$t2, $t0, 0x5
	beq	$t5, $zero, .LEGSDisplaySortSector_EC08
	add	$t3, $t3, $t2
	slti	$at, $s6, 31
	bne	$at, $zero, .LEGSDisplaySortSector_E7F0
.LEGSDisplaySortSector_EC08:
	add	$t4, $t5, $s6
	addu	$s6, $t5, $zero
	sll	$t2, $t4, 0x10
	mfc2	$t6, $6
	or	$a3, $a3, $t2
	or	$a3, $a3, $t6
	addiu	$t0, $t0, 1
	lui	$at, 0x8012
	sw	$t0, -2856($at)
	sw	$a0, 0($t3)
	sw	$a3, 4($t3)
	lb	$t0, 1013($v1)
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_EC6C
	sw	$zero, 8($t3)
	jal	0x8001F264
	nop
	add	$t4, $t4, $s6
	sh	$t4, 8($t3)
	add	$t5, $t5, $s6
	sh	$t5, 10($t3)
	add	$t6, $t6, $s6
	sh	$t6, 12($t3)
	add	$t7, $t7, $s6
	sh	$t7, 14($t3)
.LEGSDisplaySortSector_EC6C:
	sw	$s4, 16($t3)
	sw	$s1, 20($t3)
	sw	$s2, 24($t3)
	lbu	$t0, 1015($v1)
	j	.LEGSDisplaySortSector_E7F0
	sw	$t0, 28($t3)
.LEGSDisplaySortSector_EC84:
	lui	$at, 0x1f80
	sw	$t9, 932($at)
	mtc2	$t4, $25
	lui	$t4, 0x8012
	lw	$t4, -4884($t4)
.LEGSDisplaySortSector_EC98:
	mtc2	$t3, $30
	nop
	nop
	mfc2	$v0, $31
	lui	$t6, 0x8000
	srlv	$t6, $t6, $v0
	nor	$t6, $t6, $zero
	and	$t3, $t3, $t6
	mtc2	$t3, $27
	addi	$v0, $v0, -1
	sll	$v0, $v0, 0x4
	add	$v0, $v0, $v1
	bgezal	$zero, .LEGSDisplaySortSector_ECF4
	lw	$v0, 960($v0)
	mfc2	$t3, $27
	nop
	beq	$t3, $zero, .LEGSDisplaySortSector_ECE8
	nop
	j	.LEGSDisplaySortSector_EC98
	nop
.LEGSDisplaySortSector_ECE8:
	mfc2	$t4, $25
	j	.LEGSDisplaySortSector_E67C
	nop
.LEGSDisplaySortSector_ECF4:
	lw	$t6, 12($s1)
	lw	$t5, 8($v0)
	beq	$t6, $zero, .LEGSDisplaySortSector_F19C
	lui	$t3, 0xffff
	beq	$t5, $zero, .LEGSDisplaySortSector_F19C
	lh	$t5, 16($v0)
	lh	$t6, 20($v0)
	lh	$t7, 18($v0)
	mtlo	$zero
	lb	$t3, 11($t0)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_ED40
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_ED40:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_ED80
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_ED58
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_ED58:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_ED80
	nop
	bgez	$t8, .LEGSDisplaySortSector_ED70
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_ED70:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_EEFC
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_ED80:
	nop
	lb	$t3, 11($t1)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_EDAC
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_EDAC:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_EDEC
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_EDC4
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_EDC4:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_EDEC
	nop
	bgez	$t8, .LEGSDisplaySortSector_EDDC
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_EDDC:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_EEFC
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_EDEC:
	nop
	lb	$t3, 11($t2)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_EE18
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_EE18:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_EE58
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_EE30
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_EE30:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_EE58
	nop
	bgez	$t8, .LEGSDisplaySortSector_EE48
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_EE48:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_EEFC
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_EE58:
	nop
	lw	$t3, 944($v1)
	nop
	bgtz	$t3, .LEGSDisplaySortSector_EEE8
	lw	$t3, 952($v1)
	nop
	andi	$t3, $t3, 0xff
	sll	$t3, $t3, 0x2
	addu	$t3, $t3, $v1
	lb	$t3, 11($t3)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_EEA4
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_EEA4:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_EEE4
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_EEBC
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_EEBC:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_EEE4
	nop
	bgez	$t8, .LEGSDisplaySortSector_EED4
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_EED4:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_EEFC
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_EEE4:
	nop
.LEGSDisplaySortSector_EEE8:
	mflo	$t3
	beq	$t3, $zero, .LEGSDisplaySortSector_F19C
	lui	$t3, 0xffff
	j	.LEGSDisplaySortSector_EF00
	nop
.LEGSDisplaySortSector_EEFC:
	mtlo	$zero
.LEGSDisplaySortSector_EF00:
	lh	$t3, 4($t0)
	lh	$t6, 4($t1)
	lh	$t7, 4($t2)
	addu	$t5, $t3, $zero
	slt	$at, $t6, $t3
	bne	$at, $zero, .LEGSDisplaySortSector_EF20
	nop
	addu	$t3, $t6, $zero
.LEGSDisplaySortSector_EF20:
	slt	$at, $t5, $t6
	bne	$at, $zero, .LEGSDisplaySortSector_EF30
	nop
	addu	$t5, $t6, $zero
.LEGSDisplaySortSector_EF30:
	slt	$at, $t7, $t3
	bne	$at, $zero, .LEGSDisplaySortSector_EF40
	nop
	addu	$t3, $t7, $zero
.LEGSDisplaySortSector_EF40:
	slt	$at, $t5, $t7
	bne	$at, $zero, .LEGSDisplaySortSector_EF50
	nop
	addu	$t5, $t7, $zero
.LEGSDisplaySortSector_EF50:
	lh	$t6, 1018($v1)
	addi	$t3, $t3, 12
	slt	$at, $t3, $t6
	bne	$at, $zero, .LEGSDisplaySortSector_EF74
	addi	$t5, $t5, -12
	slt	$at, $t6, $t5
	bne	$at, $zero, .LEGSDisplaySortSector_EF74
	addiu	$t6, $zero, 1
	sb	$t6, 1013($v1)
.LEGSDisplaySortSector_EF74:
	lb	$t3, 1014($v1)
	nop
	andi	$t3, $t3, 0x2
	beq	$t3, $zero, .LEGSDisplaySortSector_EF98
	nop
	slt	$at, $t6, $t5
	beq	$at, $zero, .LEGSDisplaySortSector_EF98
	addiu	$t6, $zero, 3
	sb	$t6, 1013($v1)
.LEGSDisplaySortSector_EF98:
	lb	$t6, 920($v1)
	lui	$t3, 0x3400
	beq	$t6, $zero, .LEGSDisplaySortSector_EFBC
	sll	$t6, $s1, 0xa
	srl	$t6, $t6, 0x8
	or	$t3, $t3, $t6
	mtc2	$t3, $20
	mtc2	$t3, $21
	mtc2	$t3, $22
.LEGSDisplaySortSector_EFBC:
	lw	$t5, 8($v0)
	lui	$t7, 0x8012
	lw	$t7, -4864($t7)
	addiu	$t6, $t5, 40
	beq	$t7, $zero, .LEGSDisplaySortSector_F19C
	lw	$t3, 0($t6)
	mtc2	$zero, $27
	lw	$t5, 4($t7)
	sw	$t7, 0($t6)
	lui	$at, 0x8012
	sw	$t5, -4864($at)
	sw	$t3, 4($t7)
	lw	$t6, 80($sp)
	nop
	lh	$t3, 20($t6)
	nop
	bne	$t3, $zero, .LEGSDisplaySortSector_F008
	nop
	addu	$t6, $zero, $zero
.LEGSDisplaySortSector_F008:
	sw	$t6, 8($t7)
	lw	$t6, 944($v1)
	nop
	bltz	$t6, .LEGSDisplaySortSector_F0D8
	addiu	$t6, $zero, 4
	addiu	$t6, $zero, 3
	sw	$t6, 28($t7)
	lb	$t3, 11($t0)
	nop
	sll	$t3, $t3, 0x3
	lb	$t5, 11($t1)
	nop
	sll	$t5, $t5, 0x3
	addu	$t6, $s2, $t3
	sw	$t6, 32($t7)
	lb	$t3, 11($t2)
	nop
	sll	$t3, $t3, 0x3
	addu	$t6, $s2, $t5
	sw	$t6, 36($t7)
	addu	$t6, $s2, $t3
	sw	$t6, 40($t7)
	addi	$t6, $s1, 15
	sw	$t6, 12($t7)
	addiu	$t5, $zero, 1
.LEGSDisplaySortSector_F06C:
	addiu	$t6, $t7, 20
	sw	$t6, 16($t7)
	lw	$t6, 12($s1)
	nop
	sll	$t3, $t6, 0x18
	sra	$t3, $t3, 0x12
	sh	$t3, 20($t7)
	andi	$t3, $t6, 0xff00
	sll	$t3, $t3, 0x10
	sra	$t3, $t3, 0x12
	sh	$t3, 22($t7)
	sll	$t6, $t6, 0x8
	sra	$t6, $t6, 0x12
	andi	$t6, $t6, 0xffc0
	sh	$t6, 24($t7)
	mflo	$t6
	sh	$t6, 26($t7)
	lw	$t6, 8($v0)
	lw	$t3, 940($v1)
	lh	$t6, 20($t6)
	addu	$t3, $t3, $t5
	beq	$t6, $zero, .LEGSDisplaySortSector_F0D0
	nop
	sw	$t3, 940($v1)
	mtc2	$t5, $26
.LEGSDisplaySortSector_F0D0:
	j	.LEGSDisplaySortSector_F19C
	addu	$t3, $zero, $zero
.LEGSDisplaySortSector_F0D8:
	sw	$t6, 28($t7)
	lb	$t3, 11($t0)
	nop
	sll	$t3, $t3, 0x3
	lb	$t5, 11($t1)
	nop
	sll	$t5, $t5, 0x3
	addu	$t6, $s2, $t3
	sw	$t6, 32($t7)
	lb	$t3, 11($t2)
	nop
	sll	$t3, $t3, 0x3
	addu	$t6, $s2, $t5
	sw	$t6, 36($t7)
	addu	$t6, $s2, $t3
	sw	$t6, 44($t7)
	lw	$t5, 952($v1)
	addu	$t6, $s2, $t3
	andi	$t5, $t5, 0xff
	sll	$t5, $t5, 0x2
	addu	$t5, $t5, $v1
	lb	$t5, 11($t5)
	nop
	sll	$t5, $t5, 0x3
	addu	$t6, $s2, $t5
	sw	$t6, 40($t7)
	addi	$t6, $s1, 4
	addiu	$t5, $zero, 2
	j	.LEGSDisplaySortSector_F06C
	sw	$t6, 12($t7)
.LEGSDisplaySortSector_F150:
	sll	$at, $t8, 0xa
	bltz	$at, .LEGSDisplaySortSector_E6B4
	nop
	bgez	$t8, .LEGSDisplaySortSector_F17C
	lb	$at, 923($v1)
	nop
	beq	$at, $zero, .LEGSDisplaySortSector_F17C
	nop
	slti	$at, $s6, 150
	bne	$at, $zero, .LEGSDisplaySortSector_E6B4
	nop
.LEGSDisplaySortSector_F17C:
	mfc2	$t6, $26
	lw	$t3, 940($v1)
	beq	$t6, $zero, .LEGSDisplaySortSector_E7F0
	nop
	beq	$t3, $zero, .LEGSDisplaySortSector_E7F0
	addiu	$t3, $t3, -1
	j	.LEGSDisplaySortSector_E7F0
	sw	$t3, 940($v1)
.LEGSDisplaySortSector_F19C:
	lui	$t9, 0x1f80
	lw	$t9, 932($t9)
	jr	$ra
	lw	$t8, 0($s1)
.LEGSDisplaySortSector_F1AC:
	addu	$v0, $zero, $zero
	lw	$t0, 76($sp)
	lui	$t1, 0x8012
	lw	$t1, -4932($t1)
	lh	$t2, 2($t0)
	beq	$t1, $zero, .LEGSDisplaySortSector_F1EC
	add	$t1, $t1, $t2
	sll	$t2, $t2, 0x18
	bltz	$t2, .LEGSDisplaySortSector_F1EC
	nop
	lui	$t0, 0x1f80
	lw	$t0, 940($t0)
	nop
	bltz	$t0, .LEGSDisplaySortSector_F1EC
	nop
	sb	$t0, 0($t1)
.LEGSDisplaySortSector_F1EC:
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
	nop
	lw	$t4, 1008($v1)
	addiu	$t0, $zero, 4
	sllv	$t0, $t0, $a3
	sll	$at, $t0, 0x3
	sll	$t0, $t0, 0x5
	add	$t0, $t0, $at
	add	$t0, $t0, $s3
	slt	$at, $t4, $t0
	bne	$at, $zero, .LEGSDisplaySortSector_F250
	nop
.LEGSDisplaySortSector_F250:
	addiu	$t0, $zero, 1
	lui	$at, 0x8012
	sw	$t0, -4920($at)
	j	.LEGSDisplaySortSector_F1AC
	nop
	.end	EGSDisplaySortSector
