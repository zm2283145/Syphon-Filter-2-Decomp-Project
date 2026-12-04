# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x800205E4, 304 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x80020E6C) except: GsOUT_PACKET_P 0x80142EDC -> 0x8013E6DC.
# EGSDisplaySortDamage - SF3 retail SCUS_946.40 0x80020E6C, 304 bytes (SF2 SYPHON.MAP name: EGSDisplaySortDamage)
# SYMS: GsOUT_PACKET_P=0x8013E6DC
#
# Judged hand-written assembly: a leaf GTE routine (lwc2/swc2, raw RTPT/NCLIP/RTPS cop2 words with explicit pipeline
# nops), trapping add/addi, $at compares and an open-coded OT insertion; gcc 2.7.2 cannot emit cop2 code.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
#
# void EGSDisplaySortDamage(SVECTOR v[4] /*a0*/, int dark /*a1*/, u_long *ot /*a2*/, u_long uv[4] /*a3*/)
#   Builds a POLY_FT4 (semi-transparent, colour 0x28 grey, or 0x00 red/green when a1 != 0) for a damage decal
#   quad at GsOUT_PACKET_P: perspective-transforms the four corners, rejects it when too near/far (average depth
#   / 4 - 50 outside 50..4096) or back-facing (NCLIP < 0), copies the four uv/clut/tpage words from a3, links it
#   into the ordering table at depth slot (z + 2) & ~3 and advances the packet pointer by 40 bytes.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortDamage
	.ent	EGSDisplaySortDamage
EGSDisplaySortDamage:
	lui	$t8, 0x2e28
	ori	$t8, $t8, 0x2828	# code 0x2E (semi-transparent POLY_FT4), colour 0x282828
	beq	$a1, $zero, 1f
	nop
	lui	$t8, 0x2e00
	ori	$t8, $t8, 0x2800	# a1 != 0: colour 0x002800
1:	lui	$a1, %hi(GsOUT_PACKET_P)
	lw	$a1, %lo(GsOUT_PACKET_P)($a1)	# a1 = packet
	addiu	$t5, $zero, 9		# packet length in words
	lwc2	$0, 0($a0)		# VXY0
	lwc2	$1, 4($a0)		# VZ0
	lwc2	$2, 8($a0)		# VXY1
	lwc2	$3, 12($a0)		# VZ1
	lwc2	$4, 24($a0)		# VXY2 = corner 3
	lwc2	$5, 28($a0)		# VZ2
	nop
	nop
	.word	0x4a280030		# RTPT
	mfc2	$t6, $16		# SZ1
	mfc2	$t1, $17		# SZ2
	nop
	add	$t6, $t6, $t1
	mfc2	$t1, $18		# SZ3
	nop
	add	$t6, $t6, $t1
	srl	$t6, $t6, 2
	addi	$t6, $t6, -50		# depth slot
	slti	$at, $t6, 50
	bne	$at, $zero, .Lreturn	# too near
	nop
	slti	$at, $t6, 4097
	beq	$at, $zero, .Lreturn	# too far
	nop
	.word	0x4b400006		# NCLIP
	mfc2	$t0, $24		# MAC0
	nop
	bltz	$t0, .Lreturn		# back-facing
	nop
	sw	$t8, 4($a1)		# code + colour
	swc2	$12, 8($a1)		# xy0 = SXY0
	lw	$t0, 0($a3)
	nop
	sw	$t0, 12($a1)		# uv0 + clut
	swc2	$13, 16($a1)		# xy1 = SXY1
	lw	$t0, 4($a3)
	nop
	sw	$t0, 20($a1)		# uv1 + tpage
	swc2	$14, 24($a1)		# xy2 = SXY2 (corner 3)
	lw	$t0, 8($a3)
	nop
	sw	$t0, 28($a1)		# uv2
	lwc2	$0, 16($a0)		# corner 2
	lwc2	$1, 20($a0)
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	swc2	$14, 32($a1)		# xy3 = SXY2
	lw	$t0, 12($a3)
	nop
	sw	$t0, 36($a1)		# uv3
	addi	$t6, $t6, 2
	andi	$t0, $t6, 0xfffc	# byte offset of the OT entry
	addu	$t1, $a2, $zero
	addu	$t0, $t0, $t1
	lw	$t1, 0($t0)
	nop
	sw	$t1, 0($a1)		# packet->tag = *ot
	sb	$t5, 3($a1)		# length
	sw	$a1, 0($t0)		# *ot = packet
	sb	$zero, 3($t0)
	addiu	$a1, $a1, 40
	lui	$at, %hi(GsOUT_PACKET_P)
	sw	$a1, %lo(GsOUT_PACKET_P)($at)
.Lreturn:
	jr	$ra
	nop
	.end	EGSDisplaySortDamage
