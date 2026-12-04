# SF2 retail 0x8002081C, 340 bytes. Positional label from the January MAP lead;
# not a retail symbol-table, C ABI, or independent GTE-effects qualification.
# Hand-written GTE leaf: explicit RTPT pipeline scheduling and $at branches.
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySectorNearestZ
	.ent	EGSDisplaySectorNearestZ
EGSDisplaySectorNearestZ:
	lw	$t0, 0($a0)
	lw	$t1, 8($a0)
	lw	$t2, 16($a0)
	lw	$t3, 24($a0)
	lw	$t4, 4($a0)
	lw	$t5, 20($a0)
	andi	$t0, $t0, 0xffff
	andi	$t1, $t1, 0xffff
	andi	$t2, $t2, 0xffff
	andi	$t3, $t3, 0xffff
	sll	$t4, $t4, 16
	or	$t6, $t0, $t4
	mtc2	$t6, $0
	mtc2	$t1, $1
	mtc2	$t6, $2
	mtc2	$t3, $3
	or	$t6, $t2, $t4
	mtc2	$t6, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030
	nop
	mfc2	$t7, $17
	mfc2	$t8, $18
	mfc2	$t9, $19
	addu	$v0, $t7, $zero
	slt	$at, $t8, $v0
	beq	$at, $zero, .Lfirst_third
	nop
	addu	$v0, $t8, $zero
.Lfirst_third:
	slt	$at, $t9, $v0
	beq	$at, $zero, .Lsecond
	nop
	addu	$v0, $t9, $zero
.Lsecond:
	mtc2	$t6, $0
	mtc2	$t3, $1
	andi	$t6, $t6, 0xffff
	sll	$t5, $t5, 16
	or	$t6, $t6, $t5
	mtc2	$t6, $2
	mtc2	$t3, $3
	mtc2	$t6, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030
	nop
	mfc2	$t7, $17
	mfc2	$t8, $18
	mfc2	$t9, $19
	slt	$at, $t7, $v0
	beq	$at, $zero, .Lsecond_second
	nop
	addu	$v0, $t7, $zero
.Lsecond_second:
	slt	$at, $t8, $v0
	beq	$at, $zero, .Lsecond_third
	nop
	addu	$v0, $t8, $zero
.Lsecond_third:
	slt	$at, $t9, $v0
	beq	$at, $zero, .Lthird
	nop
	addu	$v0, $t9, $zero
.Lthird:
	sll	$t6, $t5, 16
	or	$t6, $t6, $t0
	mtc2	$t6, $0
	mtc2	$t3, $1
	mtc2	$t6, $2
	mtc2	$t1, $3
	nop
	nop
	.word	0x4a280030
	nop
	mfc2	$t7, $18
	mfc2	$t8, $19
	slt	$at, $t7, $v0
	beq	$at, $zero, .Lthird_second
	nop
	addu	$v0, $t7, $zero
.Lthird_second:
	slt	$at, $t8, $v0
	beq	$at, $zero, .Lreturn
	nop
	addu	$v0, $t8, $zero
.Lreturn:
	jr	$ra
	nop
	.end	EGSDisplaySectorNearestZ
