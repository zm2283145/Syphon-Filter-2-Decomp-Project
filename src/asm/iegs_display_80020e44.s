# iegsDisplay_80020E44 (authored name, SF2 address) - SF2 retail SCUS_944.51 0x80020E44, 1336 bytes.
#
# AUTHORED name (prototype static, no SYPHON.MAP entry); the SF1 address suffix is retained, as for the other SF1-ported
# iegsDisplay_* routines. Same routine as SF1 src/asm/iegs_display_800d7110.s (SF1 0x800D7110, 1284 bytes) and SF3
# src/asm/iegs_display_80021588.s (1432 bytes), both hand-written assembly matches. Recursive (calls itself); called by
# iegsSubdivideH4. Lies between iegsDisplay_800213C8 (0x80020C84, 448) and FindFreeCallback (0x8002137C).
#
# Judged hand-written assembly. SF2 evidence (retail bytes): trap=39@0x80020E90,0x80020EA4,0x80020EE4,0x80020EEC|at_arith=12@0x80020EA8,0x80020EAC,0x80021004,0x80021030|gte=0|addi_sp=0|frame=-84|first=addiu $29,$29,-84
# Calibration (SF1/SF3 integrator): trapping add/addi/sub/neg occur in 0 of the C-matched SF1/SF3 functions.
# Converted from the SF2 retail disassembly with dis2s.py (branch labels, ABI register names, GTE command names,
# named call targets); verified byte-exact with GNU as -march=r3000 -mabi=32 -EL -no-pad-sections.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: iegsDisplay_80020E44=0x80020E44
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_80020E44
	.ent	iegsDisplay_80020E44
iegsDisplay_80020E44:
	addiu	$sp, $sp, -84
	sw	$zero, 0($sp)
	sw	$zero, 4($sp)
	sw	$zero, 8($sp)
	sw	$zero, 12($sp)
	sw	$zero, 16($sp)
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	sw	$a0, 64($sp)
	sw	$a1, 68($sp)
	sw	$a2, 72($sp)
	sw	$v1, 76($sp)
	addi	$a3, $a3, -1
	sw	$a3, 80($sp)
	lui	$t0, 0x8012
	lw	$t0, -4916($t0)
	addu	$t1, $s3, $zero
	addi	$t1, $t1, 156
	slt	$at, $t0, $t1
	bne	$at, $zero, .LiegsDisplay_80020E44_136C
	nop
	lbu	$a1, 7($a0)
	nop
	andi	$a1, $a1, 0x8
	beq	$a1, $zero, .LiegsDisplay_80020E44_1328
	nop
	sb	$zero, 3($a0)
	lhu	$t0, 12($a0)
	lhu	$t1, 24($a0)
	lhu	$t2, 36($a0)
	lhu	$t3, 48($a0)
	andi	$a1, $t2, 0xff
	andi	$v0, $t0, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t5, $a1, $a3
	srl	$a1, $t2, 0x8
	srl	$v0, $t0, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t5, $t5, $a1
	andi	$a1, $t1, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t6, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t6, $t6, $a1
	addu	$a2, $s3, $zero
	lw	$v0, 12($a0)
	lw	$a3, 24($a0)
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t0
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t1
	sw	$a1, 24($a2)
	sw	$t5, 36($a2)
	sw	$t6, 48($a2)
	addiu	$a2, $a2, 52
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t5
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t6
	sw	$a1, 24($a2)
	sw	$t2, 36($a2)
	sw	$t3, 48($a2)
	addiu	$a2, $a2, 52
	lw	$t0, 8($a0)
	lw	$t1, 20($a0)
	lw	$t2, 32($a0)
	lw	$t3, 44($a0)
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t5, $a1, $a3
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_80020E44_FF0
	nop
	bgtz	$v0, .LiegsDisplay_80020E44_FE8
	nop
	j	.LiegsDisplay_80020E44_FF0
	addi	$t5, $t5, -1
.LiegsDisplay_80020E44_FE8:
	j	.LiegsDisplay_80020E44_FF0
	addi	$t5, $t5, 1
.LiegsDisplay_80020E44_FF0:
	andi	$t5, $t5, 0xffff
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_80020E44_103C
	nop
	bgtz	$v0, .LiegsDisplay_80020E44_1034
	nop
	j	.LiegsDisplay_80020E44_103C
	addi	$at, $at, 1
.LiegsDisplay_80020E44_1034:
	j	.LiegsDisplay_80020E44_103C
	addi	$at, $at, -1
.LiegsDisplay_80020E44_103C:
	sll	$a1, $at, 0x10
	or	$t5, $t5, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t6, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_80020E44_108C
	nop
	bgtz	$v0, .LiegsDisplay_80020E44_1084
	nop
	j	.LiegsDisplay_80020E44_108C
	addi	$t6, $t6, -1
.LiegsDisplay_80020E44_1084:
	j	.LiegsDisplay_80020E44_108C
	addi	$t6, $t6, 1
.LiegsDisplay_80020E44_108C:
	andi	$t6, $t6, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_80020E44_10D8
	nop
	bgtz	$v0, .LiegsDisplay_80020E44_10D0
	nop
	j	.LiegsDisplay_80020E44_10D8
	addi	$at, $at, 1
.LiegsDisplay_80020E44_10D0:
	j	.LiegsDisplay_80020E44_10D8
	addi	$at, $at, -1
.LiegsDisplay_80020E44_10D8:
	sll	$a1, $at, 0x10
	or	$t6, $t6, $a1
	lw	$s0, 4($a0)
	lw	$s1, 16($a0)
	lw	$s2, 28($a0)
	lw	$a3, 40($a0)
	lui	$v1, 0xff
	and	$a1, $s0, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$v1, $v1, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$s7, 0xff
	and	$a1, $s1, $s7
	and	$v0, $a3, $s7
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s7, $a1, $s7
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$s7, $s7, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s7, $s7, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s7, $s7, $a1
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_80020E44_11B0
	and	$s0, $s0, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_80020E44_11B0:
	or	$s0, $s0, $v0
	sw	$s0, 4($s3)
	sw	$t0, 8($s3)
	sw	$s1, 16($s3)
	sw	$t1, 20($s3)
	sw	$v1, 28($s3)
	sw	$t5, 32($s3)
	sw	$s7, 40($s3)
	sw	$t6, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 16($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s0
	bne	$a1, $zero, .LiegsDisplay_80020E44_1240
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_80020E44_1244
	addiu	$s3, $s3, 40
.LiegsDisplay_80020E44_1240:
	addiu	$s3, $s3, 52
.LiegsDisplay_80020E44_1244:
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_80020E44_125C
	and	$v1, $v1, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_80020E44_125C:
	or	$v1, $v1, $v0
	sw	$v1, 4($s3)
	sw	$t5, 8($s3)
	sw	$s7, 16($s3)
	sw	$t6, 20($s3)
	sw	$s2, 28($s3)
	sw	$t2, 32($s3)
	sw	$a3, 40($s3)
	sw	$t3, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 20($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $v1
	bne	$a1, $zero, .LiegsDisplay_80020E44_12EC
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_80020E44_12F0
	addiu	$s3, $s3, 40
.LiegsDisplay_80020E44_12EC:
	addiu	$s3, $s3, 52
.LiegsDisplay_80020E44_12F0:
	lw	$a3, 80($sp)
	lw	$a2, 16($sp)
	andi	$at, $a3, 0xff
	beq	$at, $zero, .LiegsDisplay_80020E44_1328
	srl	$a2, $a2, 0x2
	addu	$v1, $sp, $zero
.LiegsDisplay_80020E44_1308:
	beq	$a2, $zero, .LiegsDisplay_80020E44_1328
	lw	$a0, 0($v1)
	jal	iegsDisplay_80020E44
	nop
	lw	$a3, 80($sp)
	addi	$a2, $a2, -1
	j	.LiegsDisplay_80020E44_1308
	addiu	$v1, $v1, 4
.LiegsDisplay_80020E44_1328:
	lw	$a3, 80($sp)
	lw	$v1, 76($sp)
	lw	$a2, 72($sp)
	lw	$a1, 68($sp)
	lw	$a0, 64($sp)
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 84
	jr	$ra
	nop
.LiegsDisplay_80020E44_136C:
	lui	$at, 0x8012
	sw	$s3, -4920($at)
	j	.LiegsDisplay_80020E44_1328
	nop
	.end	iegsDisplay_80020E44
