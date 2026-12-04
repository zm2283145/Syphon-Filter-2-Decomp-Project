# SF2 retail 0x80020714, 264 bytes. Positional label from the January MAP lead;
# not a retail symbol-table, C ABI, or independent GTE-effects qualification.
# Hand-written GTE leaf: explicit RTPT pipeline scheduling and trapping ADDs.
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySectorOnScreen
	.ent	EGSDisplaySectorOnScreen
EGSDisplaySectorOnScreen:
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
	add	$t7, $t7, $t8
	add	$t7, $t7, $t9
	bne	$t7, $zero, .Lreturn
	addiu	$t9, $zero, 1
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
	add	$t7, $t7, $t8
	add	$t7, $t7, $t9
	bne	$t7, $zero, .Lreturn
	addiu	$t9, $zero, 1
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
	mfc2	$t9, $18
	mfc2	$t8, $19
	nop
	add	$t9, $t9, $t8
.Lreturn:
	jr	$ra
	addu	$v0, $t9, $zero
	.end	EGSDisplaySectorOnScreen
