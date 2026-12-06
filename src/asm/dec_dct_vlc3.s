# DecDCTvlc3 - SF2 retail SCUS_944.51 0x800C1BF0, 1288 bytes.
#
# SYPHON.MAP name DecDCTvlc3 (PSRM0135.10 prototype 0x800BFBC4, exact masked-body match; PROTONAMES.md). The movie
# frame VLC decoder that uses the scratchpad table built by DecDCTvlcBuild3; resumable (state saved at 0x80117040/0x80117044
# when called with a null frame). SF3 calls its copy DecDCTvlc3 (movie overlay). Not PsyQ 4.4 library code (sdk_check 0/322).
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=62@0x800C1BF0,0x800C1C4C,0x800C1C60,0x800C1CA4|at_arith=88@0x800C1C88,0x800C1C94,0x800C1CB8,0x800C1CBC|gte=8|addi_sp=3|frame=None|first=addi $29,$29,-4
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	DecDCTvlc3
	.ent	DecDCTvlc3
DecDCTvlc3:
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	lui	$t6, 0x8011
	addiu	$t6, $t6, 28736
	lw	$t4, 0($t6)
	lui	$a3, 0x1f80
	bne	$a0, $zero, .LDecDCTvlc3_1C60
	sll	$t4, $t4, 0x1
	lui	$t6, 0x8011
	addiu	$t6, $t6, 28740
	lw	$v0, 0($t6)
	lw	$v1, 4($t6)
	lw	$t0, 8($t6)
	lw	$a0, 12($t6)
	lw	$a1, 16($t6)
	lw	$a2, 20($t6)
	lw	$t2, 24($t6)
	lw	$t3, 28($t6)
	lw	$t5, 32($t6)
	lw	$t7, 36($t6)
	lw	$t8, 40($t6)
	lw	$t9, 44($t6)
	lw	$ra, 48($t6)
	add	$t4, $t4, $a1
	bne	$ra, $zero, .LDecDCTvlc3_1CF4
	nop
	bgez	$zero, .LDecDCTvlc3_2058
	nop
.LDecDCTvlc3_1C60:
	add	$t4, $t4, $a1
	lw	$t0, 0($a0)
	lw	$t3, 4($a0)
	lw	$v0, 8($a0)
	lw	$v1, 12($a0)
	lw	$a2, 16($a0)
	or	$t2, $zero, $zero
	or	$t7, $zero, $zero
	or	$t8, $zero, $zero
	or	$t9, $zero, $zero
	sll	$at, $v0, 0x10
	srl	$v0, $v0, 0x10
	or	$v0, $v0, $at
	sll	$at, $v1, 0x10
	srl	$v1, $v1, 0x10
	or	$v1, $v1, $at
	sw	$t0, 0($a1)
	addi	$a1, $a1, 4
	addi	$a0, $a0, 20
	andi	$t0, $t0, 0xffff
	sll	$t0, $t0, 0x2
	add	$t5, $a1, $t0
	srl	$at, $t3, 0x10
	xori	$at, $at, 0x3
	andi	$t3, $t3, 0x3f
	beq	$at, $zero, .LDecDCTvlc3_1F58
	sll	$t3, $t3, 0xa
	srl	$t0, $v0, 0x16
	or	$t0, $t0, $t3
	jal	.LDecDCTvlc3_1D30
	ori	$t1, $zero, 0xa
	srl	$t0, $t0, 0x16
	xori	$at, $t0, 0x1ff
	beq	$at, $zero, .LDecDCTvlc3_2074
	subu	$at, $a1, $t4
	bgez	$at, .LDecDCTvlc3_20A0
	or	$t0, $t0, $t3
.LDecDCTvlc3_1CF4:
	bgez	$zero, .LDecDCTvlc3_1D30
	ori	$t1, $zero, 0xc
.LDecDCTvlc3_1CFC:
	bgez	$v0, .LDecDCTvlc3_1D8C
	sll	$at, $v0, 0x1
	bltz	$at, .LDecDCTvlc3_1D20
	sll	$at, $v0, 0x2
	ori	$t0, $zero, 0xfe00
	sh	$t0, 0($a1)
	addi	$a1, $a1, 2
	jr	$ra
	sll	$t0, $v0, 0x2
.LDecDCTvlc3_1D20:
	ori	$t1, $zero, 0x3
	bgez	$at, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0x1
	ori	$t0, $zero, 0x3ff
.LDecDCTvlc3_1D30:
	sh	$t0, 0($a1)
	addi	$a1, $a1, 2
	sllv	$v0, $v0, $t1
	neg	$at, $t1
	srlv	$at, $v1, $at
	or	$v0, $v0, $at
	add	$t2, $t2, $t1
	addi	$at, $t2, -32
	bltz	$at, .LDecDCTvlc3_1CFC
	sllv	$v1, $v1, $t1
	addi	$t2, $t2, -32
	neg	$at, $t2
	sll	$t0, $a2, 0x10
	srl	$a2, $a2, 0x10
	or	$a2, $a2, $t0
	bne	$at, $zero, .LDecDCTvlc3_1D78
	srlv	$at, $a2, $at
	or	$at, $zero, $zero
.LDecDCTvlc3_1D78:
	sllv	$v1, $a2, $t2
	lw	$a2, 0($a0)
	or	$v0, $v0, $at
	bgez	$zero, .LDecDCTvlc3_1CFC
	addi	$a0, $a0, 4
.LDecDCTvlc3_1D8C:
	bgez	$at, .LDecDCTvlc3_1DDC
	sll	$at, $v0, 0x2
	bgez	$at, .LDecDCTvlc3_1DB0
	sll	$at, $v0, 0x3
	ori	$t1, $zero, 0x4
	bgez	$at, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0x401
	bgez	$zero, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0x7ff
.LDecDCTvlc3_1DB0:
	ori	$t1, $zero, 0x5
	bltz	$at, .LDecDCTvlc3_1DCC
	sll	$at, $v0, 0x4
	bgez	$at, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0x2
	bgez	$zero, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0x3fe
.LDecDCTvlc3_1DCC:
	bgez	$at, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0x801
	bgez	$zero, .LDecDCTvlc3_1D30
	ori	$t0, $zero, 0xbff
.LDecDCTvlc3_1DDC:
	bgez	$at, .LDecDCTvlc3_1E1C
	sll	$at, $v0, 0x3
	srl	$at, $at, 0x1e
	beq	$at, $zero, .LDecDCTvlc3_1E04
	srl	$at, $v0, 0x19
	andi	$at, $at, 0xe
	add	$at, $at, $a3
	lh	$t0, 412($at)
	bgez	$zero, .LDecDCTvlc3_1D30
	ori	$t1, $zero, 0x6
.LDecDCTvlc3_1E04:
	srl	$at, $v0, 0x16
	andi	$at, $at, 0x1e
	add	$at, $at, $a3
	lh	$t0, 384($at)
	bgez	$zero, .LDecDCTvlc3_1D30
	ori	$t1, $zero, 0x9
.LDecDCTvlc3_1E1C:
	mtc2	$v0, $30
	srl	$at, $v0, 0x1a
	addi	$at, $at, -1
	beq	$at, $zero, .LDecDCTvlc3_1E9C
	mfc2	$t1, $31
	bltz	$at, .LDecDCTvlc3_1E5C
	sllv	$at, $v0, $t1
	srl	$at, $at, 0x1b
	andi	$at, $at, 0xe
	addi	$t0, $t1, -3
	sll	$t0, $t0, 0x4
	add	$at, $at, $t0
	add	$at, $at, $a3
	lh	$t0, 0($at)
	bgez	$zero, .LDecDCTvlc3_1D30
	addi	$t1, $t1, 4
.LDecDCTvlc3_1E5C:
	addi	$t0, $t1, -6
	blez	$t0, .LDecDCTvlc3_1E84
	sll	$t0, $t0, 0x6
	srl	$at, $at, 0x19
	andi	$at, $at, 0x3e
	add	$at, $at, $t0
	add	$at, $at, $a3
	lh	$t0, 0($at)
	bgez	$zero, .LDecDCTvlc3_1D30
	addi	$t1, $t1, 6
.LDecDCTvlc3_1E84:
	srl	$at, $at, 0x1a
	andi	$at, $at, 0x1e
	add	$at, $at, $a3
	lh	$t0, 32($at)
	bgez	$zero, .LDecDCTvlc3_1D30
	addi	$t1, $zero, 11
.LDecDCTvlc3_1E9C:
	srl	$t0, $v0, 0xa
	andi	$t0, $t0, 0xffff
	bgez	$zero, .LDecDCTvlc3_1D30
	addi	$t1, $zero, 22
	bltz	$t0, .LDecDCTvlc3_1EE8
	sll	$at, $t0, 0x1
	bgez	$at, .LDecDCTvlc3_1ED4
	sll	$at, $at, 0x1
	ori	$t1, $zero, 0x6
	srl	$t0, $at, 0x1e
	bltz	$at, .LDecDCTvlc3_1F48
	add	$t9, $t9, $t0
	bgez	$zero, .LDecDCTvlc3_1F48
	addi	$t9, $t9, -3
.LDecDCTvlc3_1ED4:
	ori	$t1, $zero, 0x5
	bltz	$at, .LDecDCTvlc3_1F48
	addi	$t9, $t9, 1
	bgez	$zero, .LDecDCTvlc3_1F48
	addi	$t9, $t9, -2
.LDecDCTvlc3_1EE8:
	mtc2	$t0, $30
	bltz	$at, .LDecDCTvlc3_1F18
	sll	$t6, $at, 0x1
	bgez	$t6, .LDecDCTvlc3_1F48
	ori	$t1, $zero, 0x5
	ori	$t1, $zero, 0x8
	sll	$at, $t0, 0x3
	srl	$t0, $at, 0x1d
	bltz	$at, .LDecDCTvlc3_1F48
	add	$t9, $t9, $t0
	bgez	$zero, .LDecDCTvlc3_1F48
	addi	$t9, $t9, -7
.LDecDCTvlc3_1F18:
	mfc2	$t1, $31
	addi	$t6, $zero, -2
	sllv	$at, $at, $t1
	sub	$t1, $t6, $t1
	bltz	$at, .LDecDCTvlc3_1F38
	srlv	$t0, $at, $t1
	srlv	$at, $t6, $t1
	sub	$t0, $t0, $at
.LDecDCTvlc3_1F38:
	neg	$t1, $t1
	add	$t1, $t1, $t1
	addi	$t1, $t1, 1
	add	$t9, $t9, $t0
.LDecDCTvlc3_1F48:
	sll	$t0, $t9, 0x2
	andi	$t0, $t0, 0x3ff
	j	.LDecDCTvlc3_1D30
	or	$t0, $t0, $t3
.LDecDCTvlc3_1F58:
	mtc2	$v0, $30
	bltz	$v0, .LDecDCTvlc3_1F84
	sll	$at, $v0, 0x1
	bgez	$at, .LDecDCTvlc3_1FB0
	ori	$t1, $zero, 0x2
	sll	$at, $at, 0x1
	ori	$t1, $zero, 0x3
	bltz	$at, .LDecDCTvlc3_1FB0
	addi	$t7, $t7, 1
	bgez	$zero, .LDecDCTvlc3_1FB0
	addi	$t7, $t7, -2
.LDecDCTvlc3_1F84:
	mfc2	$t1, $31
	addi	$t6, $zero, -1
	sllv	$at, $at, $t1
	sub	$t1, $t6, $t1
	bltz	$at, .LDecDCTvlc3_1FA4
	srlv	$t0, $at, $t1
	srlv	$at, $t6, $t1
	sub	$t0, $t0, $at
.LDecDCTvlc3_1FA4:
	neg	$t1, $t1
	add	$t1, $t1, $t1
	add	$t7, $t7, $t0
.LDecDCTvlc3_1FB0:
	sll	$t0, $t7, 0x2
	andi	$t0, $t0, 0x3ff
	jal	.LDecDCTvlc3_1D30
	or	$t0, $t0, $t3
	mtc2	$t0, $30
	bltz	$t0, .LDecDCTvlc3_1FEC
	sll	$at, $t0, 0x1
	bgez	$at, .LDecDCTvlc3_201C
	ori	$t1, $zero, 0x4
	sll	$at, $at, 0x1
	ori	$t1, $zero, 0x5
	bltz	$at, .LDecDCTvlc3_201C
	addi	$t8, $t8, 1
	bgez	$zero, .LDecDCTvlc3_201C
	addi	$t8, $t8, -2
.LDecDCTvlc3_1FEC:
	mfc2	$t1, $31
	addi	$t6, $zero, -1
	sllv	$at, $at, $t1
	sub	$t1, $t6, $t1
	bltz	$at, .LDecDCTvlc3_200C
	srlv	$t0, $at, $t1
	srlv	$at, $t6, $t1
	sub	$t0, $t0, $at
.LDecDCTvlc3_200C:
	neg	$t1, $t1
	add	$t1, $t1, $t1
	addi	$t1, $t1, 2
	add	$t8, $t8, $t0
.LDecDCTvlc3_201C:
	sll	$t0, $t8, 0x2
	andi	$t0, $t0, 0x3ff
	jal	.LDecDCTvlc3_1D30
	or	$t0, $t0, $t3
	jal	0x800C1EAC
	nop
	jal	0x800C1EAC
	nop
	jal	0x800C1EAC
	nop
	jal	0x800C1EAC
	nop
	subu	$at, $a1, $t4
	bgez	$at, .LDecDCTvlc3_20A8
	srl	$t0, $t0, 0x16
.LDecDCTvlc3_2058:
	xori	$t0, $t0, 0x3ff
	sll	$v0, $v0, 0x2
	srl	$at, $v1, 0x1e
	or	$v0, $v0, $at
	sll	$v1, $v1, 0x2
	bne	$t0, $zero, .LDecDCTvlc3_1F58
	addi	$t2, $t2, 2
.LDecDCTvlc3_2074:
	ori	$t0, $zero, 0xfe00
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LDecDCTvlc3_2080:
	subu	$at, $a1, $t5
	bgez	$at, .LDecDCTvlc3_2098
	nop
	sh	$t0, 0($a1)
	bgez	$zero, .LDecDCTvlc3_2080
	addi	$a1, $a1, 2
.LDecDCTvlc3_2098:
	jr	$ra
	or	$v0, $zero, $zero
.LDecDCTvlc3_20A0:
	bgez	$zero, .LDecDCTvlc3_20AC
	or	$at, $zero, $ra
.LDecDCTvlc3_20A8:
	or	$at, $zero, $zero
.LDecDCTvlc3_20AC:
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
	lui	$t6, 0x8011
	addiu	$t6, $t6, 28740
	sw	$v0, 0($t6)
	sw	$v1, 4($t6)
	sw	$t0, 8($t6)
	sw	$a0, 12($t6)
	sw	$a1, 16($t6)
	sw	$a2, 20($t6)
	sw	$t2, 24($t6)
	sw	$t3, 28($t6)
	sw	$t5, 32($t6)
	sw	$t7, 36($t6)
	sw	$t8, 40($t6)
	sw	$t9, 44($t6)
	sw	$at, 48($t6)
	jr	$ra
	ori	$v0, $zero, 0x1
	.end	DecDCTvlc3
