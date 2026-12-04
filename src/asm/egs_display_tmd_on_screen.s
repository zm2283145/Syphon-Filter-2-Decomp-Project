# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x80018868, 120 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x80018CB0) except: none (absolute jump targets move with the routine).
# EGSDisplayTMDOnScreen - SF3 retail SCUS_946.40 0x80018CB0, 120 bytes (SF2 SYPHON.MAP name by position: EGSDisplayTMDOnScreen, same 120-byte size)
#
# Judged hand-written assembly: GTE code with explicit pipeline nops, RTPS as a raw cop2 word, only t-registers, no
# stack frame and the trapping add/sub forms (add/sub instead of addu/subu) that gcc 2.7.2 never emits for int code.
# NOTE: EGSDisplayTMDOnScreen (0x80018CB0) and EGSDisplayOnScreen (0x8001ADC4) are byte-identical copies.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayTMDOnScreen
	.ent	EGSDisplayTMDOnScreen
EGSDisplayTMDOnScreen:
	# int EGSDisplayTMDOnScreen(int maxDepth /*a0*/, int maxScreenX /*a1*/)
	# Transforms the origin of the current GTE frame (rotation/translation already loaded) and tests whether it is
	# on screen: returns 0 when the depth is <= 0 or beyond maxDepth, or when |screen x| >= maxScreenX; otherwise
	# returns 3/4 of the depth (used as the sort depth).
	mtc2	$zero, $0		# VXY0 = 0
	mtc2	$zero, $1		# VZ0 = 0
	nop
	nop
	.word	0x4a180001		# RTPS (perspective-transform vector 0)
	nop
	mfc2	$t1, $19		# t1 = SZ3 (depth)
	nop
	addu	$t3, $t1, $zero		# keep the depth in t3
	blez	$t1, .Loff
	addu	$v0, $zero, $zero
	sub	$t1, $t1, $a0
	bgtz	$t1, .Loff		# deeper than maxDepth
	addu	$v0, $zero, $zero
	mfc2	$t1, $14		# SXY2
	nop
	andi	$t2, $t1, 0xffff
	sll	$t2, $t2, 16
	sra	$t2, $t2, 16		# t2 = screen x (sign-extended low half)
	bgez	$t2, .Lpositive
	nop
	neg	$t2, $t2		# |x|
.Lpositive:
	sub	$t2, $t2, $a1
	bgez	$t2, .Loff		# outside the horizontal limit
	addu	$v0, $zero, $zero
	add	$v0, $t3, $t3
	add	$v0, $v0, $t3
	srl	$v0, $v0, 2		# (3 * depth) >> 2
.Loff:
	jr	$ra
	nop
	.end	EGSDisplayTMDOnScreen
