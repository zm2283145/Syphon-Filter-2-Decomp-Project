# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x80010444, 528 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x80010444) except: bltz	$a1, .Lnot_found		# light < 0: nothing to do -> blez	$a1, .Lnot_found		# light <= 0: nothing to do.
# EGSDisplaySectorLight - SF3 retail SCUS_946.40 0x80010444, 528 bytes (SF2 SYPHON.MAP name: EGSDisplaySectorLight, which
# sits at the same address 0x80010444 in SF2 retail with 131 of 132 words identical).
#
# Judged hand-written assembly: trapping add/addi/sub throughout (gcc 2.7.2 emits addu/addiu/subu for C int code; 0 of
# 1151 C-matched SF3 functions show them), slti into $at and sll into $at used as data registers, s2 used as a running
# base pointer that is only set inside the loop (inherited from the caller on entry), fp/s7 as scratch, unfilled
# branch delay slots and register copies encoded as addu rd, rs, $zero. It directly follows the hand-written
# EGSDisplayGetSectorLightArray (src/asm/egs_display_get_sector_light_array.s) and reads the same sector->lightArray.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
#
# int EGSDisplaySectorLight(SECTOR *sector /*a0*/, int light /*a1*/, int on /*a2*/)
# Finds light id 'light' in the sector's 16-slot light table, then walks that light's entry list: each positive entry
# names a vertex colour (entry >> 24) and an RGB 5:5:5 delta (bits 19..23, 11..15, 3..7) that is added (on != 0,
# saturating at 31) or subtracted (clamping at 0); a negative entry with low byte 0xFF ends the list (returns 0),
# any other low byte selects model n of the sector (sector + 4 + n*4) as the new vertex base. Returns 1 when the
# sector or light is not found.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySectorLight
	.ent	EGSDisplaySectorLight
EGSDisplaySectorLight:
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
	blez	$a1, .Lnot_found		# light <= 0: nothing to do
	addiu	$t0, $zero, -1
	beq	$t0, $a0, .Lnot_found		# sector == -1 (no sector)
	nop
	lui	$t7, 0xff
	ori	$t7, $t7, 0xffff
	lw	$t0, 128($a0)		# sector->lightArray (see EGSDisplayGetSectorLightArray)
	nop
	addu	$t1, $t0, $zero
	addu	$a3, $t1, $zero
	addiu	$t2, $zero, 16		# at most 16 light slots: { int16 id; uint16 offset }
.Lfind_light:
	beq	$t2, $zero, .Lnot_found
	nop
	lh	$t3, 0($t1)
	nop
	sub	$t3, $t3, $a1		# slot id == light ?
	beq	$t3, $zero, .Lfound_light
	addiu	$t1, $t1, 4
	j	.Lfind_light
	addi	$t2, $t2, -1
.Lfound_light:
	lhu	$t1, -2($t1)		# slot offset -> entry list at lightArray + offset
	nop
	add	$t1, $a3, $t1
.Lnext_entry:
	lw	$t2, 0($t1)
	nop
	bltz	$t2, .Lcontrol_entry		# negative entries switch the vertex base / end the list
	nop
	srl	$t5, $t2, 0x18
	sll	$t5, $t5, 0x3
	add	$t5, $t5, $s2		# vertex colour word = base + (entry >> 24) * 8 (+6)
	lhu	$t6, 6($t5)
	and	$t2, $t2, $t7
	srl	$fp, $t6, 0xa
	andi	$fp, $fp, 0x1f
	srl	$s7, $t2, 0x13
	andi	$s7, $s7, 0x1f
	beq	$a2, $zero, .Lsubtract		# a2 != 0: add the light, else remove it
	nop
	add	$fp, $fp, $s7
	slti	$at, $fp, 32
	bne	$at, $zero, .Ladd_r_ok
	nop
	addiu	$fp, $zero, 31
.Ladd_r_ok:
	sll	$t9, $fp, 0xa
	srl	$fp, $t6, 0x5
	andi	$fp, $fp, 0x1f
	srl	$s7, $t2, 0xb
	andi	$s7, $s7, 0x1f
	add	$fp, $fp, $s7
	slti	$at, $fp, 32
	bne	$at, $zero, .Ladd_g_ok
	nop
	addiu	$fp, $zero, 31
.Ladd_g_ok:
	sll	$at, $fp, 0x5
	or	$t9, $t9, $at
	andi	$fp, $t6, 0x1f
	srl	$s7, $t2, 0x3
	andi	$s7, $s7, 0x1f
	add	$fp, $fp, $s7
	slti	$at, $fp, 32
	bne	$at, $zero, .Lstore_color
	nop
	addiu	$fp, $zero, 31
.Lstore_color:
	or	$t9, $t9, $fp
	sh	$t9, 6($t5)		# store the saturated 5:5:5 colour
	j	.Lnext_entry
	addiu	$t1, $t1, 4
.Lsubtract:
	sub	$fp, $fp, $s7
	bgez	$fp, .Lsub_r_ok
	nop
	addu	$fp, $zero, $zero
.Lsub_r_ok:
	sll	$t9, $fp, 0xa
	srl	$fp, $t6, 0x5
	andi	$fp, $fp, 0x1f
	srl	$s7, $t2, 0xb
	andi	$s7, $s7, 0x1f
	sub	$fp, $fp, $s7
	bgez	$fp, .Lsub_g_ok
	nop
	addu	$fp, $zero, $zero
.Lsub_g_ok:
	sll	$at, $fp, 0x5
	or	$t9, $t9, $at
	andi	$fp, $t6, 0x1f
	srl	$s7, $t2, 0x3
	andi	$s7, $s7, 0x1f
	sub	$fp, $fp, $s7
	bgez	$fp, .Lsub_b_ok
	nop
	addu	$fp, $zero, $zero
.Lsub_b_ok:
	j	.Lstore_color
	nop
.Lcontrol_entry:
	andi	$t3, $t2, 0xff
	addi	$t8, $t3, -255		# 0xFF terminates the list
	beq	$t8, $zero, .Ldone
	sll	$t3, $t3, 0x2
	addiu	$t4, $a0, 4
	add	$t4, $t4, $t3
	lw	$t4, 0($t4)
	nop
	lw	$s2, 36($t4)		# new base = model + model->vertexOffset (+36)
	nop
	add	$s2, $s2, $t4
	j	.Lnext_entry
	addiu	$t1, $t1, 4
.Lnot_found:
	addiu	$v0, $zero, 1
	j	.Lreturn
	nop
.Ldone:
	addu	$v0, $zero, $zero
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
	.end	EGSDisplaySectorLight
