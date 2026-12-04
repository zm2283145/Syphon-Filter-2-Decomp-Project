# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x8001029C, 192 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/egs_display_run_animated_lights.s.
# EGSDisplayRunAnimatedLights - SF3 retail SCUS_946.40 0x8001029C, 192 bytes (SF2 SYPHON.MAP name; same address and
# identical bytes in SF2 retail).
#
# Judged hand-written assembly: saves every s-register plus fp in a 108-byte frame although it uses none of them,
# trapping addi/sub, li into $at for compares, and passes the slot pointer to iEGSDisplayAnimateLight in t0 (not an
# ABI argument register).
# void EGSDisplayRunAnimatedLights(SECTOR *sector /*a0*/): for each of the 16 light slots of sector->lightArray
# (+128): 0x0FFF = free slot, 0xFFFF = end; animated slots (bit 15) are stepped with mode 3 (bit 14, ping-pong) or 1.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

# SYMS: iEGSDisplayAnimateLight=0x80010010
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayRunAnimatedLights
	.ent	EGSDisplayRunAnimatedLights
EGSDisplayRunAnimatedLights:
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
	lw	$t0, 128($a0)
	nop
	beq	$t0, $zero, .Lreturn
	addiu	$t8, $zero, 16
.Lnext_slot:
	beq	$t8, $zero, .Lreturn
	lhu	$t2, 0($t0)
	addiu	$t0, $t0, 4
	addiu	$at, $zero, 4095
	beq	$t2, $at, .Lnext_slot
	addi	$t8, $t8, -1
	ori	$at, $zero, 0xffff
	sub	$t3, $t2, $at
	beq	$t3, $zero, .Lreturn
	andi	$t3, $t2, 0x8000
	beq	$t3, $zero, .Lnext_slot
	nop
	andi	$t3, $t2, 0x4000
	beq	$t3, $zero, .Lanimate
	addiu	$a2, $zero, 1
	addiu	$a2, $zero, 3
.Lanimate:
	jal	iEGSDisplayAnimateLight
	nop
	j	.Lnext_slot
	nop
.Lreturn:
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
	.end	EGSDisplayRunAnimatedLights
