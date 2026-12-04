# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x8001035C, 188 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/egs_display_kill_animated_light.s.
# EGSDisplayKillAnimatedLight - SF3 retail SCUS_946.40 0x8001035C, 188 bytes (SF2 SYPHON.MAP name; same address and
# identical bytes in SF2 retail).
#
# Judged hand-written assembly: same frame/register conventions as EGSDisplayRunAnimatedLights (all s-registers and
# fp saved, none used), trapping addi/sub, li into $at, slot pointer passed in t0 to iEGSDisplayAnimateLight.
# void EGSDisplayKillAnimatedLight(SECTOR *sector /*a0*/, int light /*a1*/): finds the animated slot whose id
# (low 12 bits) is 'light', marks it free (0x0FFF) and resets the light's colours (iEGSDisplayAnimateLight mode 2).
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

# SYMS: iEGSDisplayAnimateLight=0x80010010
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayKillAnimatedLight
	.ent	EGSDisplayKillAnimatedLight
EGSDisplayKillAnimatedLight:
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
	nop
	ori	$at, $zero, 0xffff
	sub	$t3, $t2, $at
	beq	$t3, $zero, .Lreturn
	addiu	$t0, $t0, 4
	andi	$t3, $t2, 0xfff
	beq	$t3, $a1, .Lfound
	nop
	j	.Lnext_slot
	addi	$t8, $t8, -1
.Lfound:
	andi	$t3, $t2, 0x8000
	beq	$t3, $zero, .Lnext_slot
	addi	$t8, $t8, -1
	addiu	$t1, $zero, 4095
	sh	$t1, -4($t0)
	jal	iEGSDisplayAnimateLight
	addiu	$a2, $zero, 2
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
	.end	EGSDisplayKillAnimatedLight
