# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x80010010, 652 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/i_egs_display_animate_light.s.
# iEGSDisplayAnimateLight (name is a guess: no map symbol - it is a local label of the hand-written light module in
# both SF2 and SF3) - SF3 retail SCUS_946.40 0x80010010, 652 bytes. Called only from EGSDisplayRunAnimatedLights and
# EGSDisplayKillAnimatedLight (same module, 0x80010010..0x80010418, byte-identical in SF2 retail).
#
# Judged hand-written assembly: non-ABI inputs (t0 = sector light slot + 4, s2 = current vertex base, a2 = mode
# 1 run / 2 reset / 3 ping-pong), saves only t0/t8 in an 8-byte frame, trapping add/addi/sub/neg, li into $at and
# addi into $at, a break 0x80 trap for an impossible entry, and no ra save although it is a leaf called by jal.
# What it does: steps the light's keyframe cursor (+8, relative to the light block at lightArray + slot offset),
# applies the signed per-channel RGB deltas of each vertex entry to the 5:5:5 vertex colours (direction +12),
# switching models on control entries, and wraps / reverses / resets the cursor at the end markers (0xFF00C001).
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	iEGSDisplayAnimateLight
	.ent	iEGSDisplayAnimateLight
iEGSDisplayAnimateLight:
	addiu	$sp, $sp, -8
	sw	$t0, 0($sp)
	sw	$t8, 4($sp)
.Lrestart:
	lw	$t1, 128($a0)
	lhu	$s1, -2($t0)
	nop
	addu	$s1, $s1, $t1
	lw	$t1, 8($s1)
	nop
	bne	$t1, $zero, .Lhave_cursor
	nop
	addiu	$t1, $s1, 16
	lui	$t3, 0xff00
	ori	$t3, $t3, 0xc001
.Lfind_end:
	lw	$t2, 0($t1)
	nop
	bne	$t2, $t3, .Lfind_end
	addiu	$t1, $t1, 4
	addi	$t1, $t1, -4
	sw	$t1, 8($s1)
.Lhave_cursor:
	lw	$t7, 12($s1)
	lw	$t2, 0($t1)
	nop
	andi	$t2, $t2, 0xff
	sw	$t2, 4($s1)
	addiu	$t1, $t1, 4
.Lnext_entry:
	lw	$t2, 0($t1)
	nop
	bltz	$t2, .Lcontrol_entry
	srl	$t5, $t2, 0x18
	sll	$t5, $t5, 0x3
	add	$t5, $t5, $s2
	lhu	$t6, 6($t5)
	sll	$t3, $t2, 0x8
	sra	$t3, $t3, 0x18
	srl	$t4, $t6, 0x7
	andi	$t4, $t4, 0xf8
	bltz	$t7, .L_B4
	nop
	j	.L_B8
	add	$t3, $t3, $t4
.L_B4:
	sub	$t3, $t4, $t3
.L_B8:
	andi	$t9, $t3, 0x100
	bne	$t9, $zero, .Lskip_entry
	addi	$at, $t3, 4
	srl	$s4, $at, 0x3
	sll	$s4, $s4, 0xa
	sll	$t3, $t2, 0x10
	sra	$t3, $t3, 0x18
	srl	$t4, $t6, 0x2
	andi	$t4, $t4, 0xf8
	bltz	$t7, .L_EC
	nop
	j	.L_F0
	add	$t3, $t3, $t4
.L_EC:
	sub	$t3, $t4, $t3
.L_F0:
	andi	$t9, $t3, 0x100
	add	$s5, $s5, $t3
	bne	$t9, $zero, .Lskip_entry
	nop
	addi	$at, $t3, 4
	srl	$at, $at, 0x3
	sll	$at, $at, 0x5
	or	$s4, $s4, $at
	sll	$t3, $t2, 0x18
	sra	$t3, $t3, 0x18
	sll	$t4, $t6, 0x3
	andi	$t4, $t4, 0xf8
	bltz	$t7, .L_130
	nop
	j	.L_134
	add	$t3, $t3, $t4
.L_130:
	sub	$t3, $t4, $t3
.L_134:
	andi	$t9, $t3, 0x100
	bne	$t9, $zero, .Lskip_entry
	nop
	addi	$at, $t3, 4
	srl	$at, $at, 0x3
	or	$s4, $s4, $at
	sh	$s4, 6($t5)
	j	.Lnext_entry
	addiu	$t1, $t1, 4
.Lcontrol_entry:
	andi	$t3, $t2, 0xff00
	beq	$t3, $zero, .Lmodel_entry
	andi	$t3, $t2, 0xa800
	beq	$t3, $zero, .Lbad_entry
	andi	$t3, $t2, 0x800
	lw	$t4, 4($s1)
	beq	$t3, $zero, .L_1A4
	addi	$t4, $t4, -1
	lw	$t7, 12($s1)
	nop
	bltz	$t7, .L_1A4
	nop
	addiu	$at, $zero, 3
	bne	$a2, $at, .L_198
	nop
	addiu	$a2, $zero, 2
.L_198:
	neg	$t7, $t7
	sw	$t7, 12($s1)
	addiu	$t4, $t4, 1
.L_1A4:
	lw	$t7, 12($s1)
	nop
	bgtz	$t7, .L_20C
	nop
	addiu	$at, $zero, 3
	bne	$a2, $at, .L_1D0
	nop
	bltz	$t4, .L_220
	nop
	j	.L_1DC
	addi	$t1, $t1, -4
.L_1D0:
	beq	$t4, $zero, .L_220
	nop
	addi	$t1, $t1, -4
.L_1DC:
	ori	$t4, $t4, 0xc000
.L_1E0:
	lui	$t2, 0xff00
	or	$t4, $t4, $t2
	addiu	$t3, $zero, 8192
	nor	$t3, $t3, $zero
.L_1F0:
	lw	$t2, 0($t1)
	nop
	and	$t2, $t2, $t3
	sub	$t2, $t2, $t4
	bne	$t2, $zero, .L_1F0
	addi	$t1, $t1, -4
	addi	$t1, $t1, 4
.L_20C:
	addiu	$at, $zero, 2
	beq	$a2, $at, .Lrestart
	sw	$t1, 8($s1)
	j	.Lreturn
	nop
.L_220:
	addiu	$at, $zero, 2
	beq	$a2, $at, .Lreset
	ori	$t4, $zero, 0xc001
	sw	$t4, 12($s1)
	j	.L_1E0
	addi	$t1, $t1, -4
.Lskip_entry:
	j	.Lnext_entry
	addiu	$t1, $t1, 4
.Lbad_entry:
	break	0x0, 0x00000080
.Lmodel_entry:
	andi	$t3, $t2, 0xff
	addi	$t4, $t3, -255
	beq	$t4, $zero, .Lreturn
	sll	$t3, $t3, 0x2
	addiu	$t4, $a0, 4
	add	$t4, $t4, $t3
	lw	$t4, 0($t4)
	nop
	lw	$s2, 36($t4)
	nop
	add	$s2, $s2, $t4
	j	.Lnext_entry
	addiu	$t1, $t1, 4
.Lreset:
	sw	$zero, 4($s1)
	sw	$zero, 8($s1)
	addiu	$t0, $zero, 1
	sw	$t0, 12($s1)
.Lreturn:
	lw	$t8, 4($sp)
	lw	$t0, 0($sp)
	addiu	$sp, $sp, 8
	jr	$ra
	nop
	.end	iEGSDisplayAnimateLight
