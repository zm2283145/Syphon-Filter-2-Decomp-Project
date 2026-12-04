# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x800107B4, 92 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/egs_display_transform_world_to_screen.s.
# EGSDisplayTransformWorldToScreen - SF3 retail SCUS_946.40 0x800107B4, 92 bytes (SF2 SYPHON.MAP name, same address in SF2)
#
# Judged hand-written assembly: GTE RTPS issued as a raw cop2 word with hand-placed pipeline nops, VXY0 packed by
# hand (y negated), no frame; gcc 2.7.2 cannot emit cop2 code.
# void EGSDisplayTransformWorldToScreen(long v[3] /*a0*/, long out[3] /*a1*/): out = { sx, -sy, sz }.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with dis2s.py, then commented by hand (round 6). Evidence: EVIDENCE.md (trapping neg).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayTransformWorldToScreen
	.ent	EGSDisplayTransformWorldToScreen
EGSDisplayTransformWorldToScreen:
	# --- load the world point into GTE V0: VXY0 = (x & 0xffff) | (-y << 16), VZ0 = z (y axis is flipped)
	lw	$a2, 4($a0)			# y
	lw	$a3, 0($a0)			# x
	neg	$a2, $a2
	sll	$a2, $a2, 0x10
	andi	$a3, $a3, 0xffff
	or	$a3, $a3, $a2
	mtc2	$a3, $0			# VXY0
	lwc2	$1, 8($a0)			# VZ0 = z
	nop
	nop
	# --- perspective transform
	.word	0x4a180001		# RTPS
	nop
	mfc2	$a3, $14			# SXY2 (screen x | y << 16)
	mfc2	$a2, $19			# SZ3 (depth)
	nop
	# --- out = { (short)sx, -(sy), sz }
	sw	$a2, 8($a1)
	sra	$a2, $a3, 0x10
	neg	$a2, $a2
	sw	$a2, 4($a1)
	sll	$a3, $a3, 0x10
	sra	$a3, $a3, 0x10
	jr	$ra
	sw	$a3, 0($a1)
	.end	EGSDisplayTransformWorldToScreen
