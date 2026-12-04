# SF2 MAIN SCUS_944.51 0x8001F404, 148 bytes: assembled and linked byte-exact from the SF3 source.
# Provenance: SF3 src/asm/iegs_check_screen_split.s (SF3 retail SCUS_946.40 0x8001FAFC), a labeled hand-written-assembly
# reconstruction; the SF2 retail bytes equal it except relocated call/address fields.
# Credit as main_asm, not C; the symbol and local labels retain their SF3 address suffixes for source continuity.
# iegsCheckScreenSplit (NAME IS A GUESS) - SF3 retail SCUS_946.40 0x8001FAFC, 148 bytes
# No SF1/SF2 counterpart found by bytes; local helper of the hand-written display code (see iegs_get_face_uvs.s).
#
# Judged hand-written assembly: reads the GTE screen-coordinate FIFO directly with mfc2, takes inputs in t3/t7/s6
# and returns its result in t6 (not the C ABI), no prologue, branch-delay tricks and a j back into its own body.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	iegsCheckScreenSplit
	.ent	iegsCheckScreenSplit
iegsCheckScreenSplit:
	# In:  GTE SXY0-SXY2, t3 = fourth corner's packed xy (used when t7 != 0), s6 = a depth/size value.
	# Out: t6 bit 0 = corners differ in the sign of x (bit 15), bit 1 = they differ in the sign of y (bit 31);
	#      t6 = 0 when s6 >= 43. Clobbers t0-t2, t4, t5, at.
	addu	$t6, $zero, $zero
	mfc2	$t0, $12		# SXY0
	mfc2	$t1, $13		# SXY1
	mfc2	$t2, $14		# SXY2
	xor	$t4, $t0, $t1
	andi	$t4, $t4, 0x8000
	bne	$t4, $zero, .Lx_split
	xor	$t4, $t0, $t2
	andi	$t4, $t4, 0x8000
	bne	$t4, $zero, .Lx_split
	xor	$t4, $t0, $t3
	bne	$t7, $zero, .Lcheck_y	# t7 != 0: the fourth corner is not compared
	andi	$t4, $t4, 0x8000
	beq	$t4, $zero, .Lcheck_y
	nop
.Lx_split:
	ori	$t6, $t6, 1
.Lcheck_y:
	lui	$t5, 0x8000
	xor	$t4, $t0, $t1
	and	$t4, $t4, $t5
	bne	$t4, $zero, .Ly_split
	xor	$t4, $t0, $t2
	and	$t4, $t4, $t5
	bne	$t4, $zero, .Ly_split
	xor	$t4, $t0, $t3
	bne	$t7, $zero, .Ldepth
	and	$t4, $t4, $t5
	bne	$t4, $zero, .Ly_split
	nop
.Ldepth:
	slti	$at, $s6, 43
	beq	$at, $zero, .Lnone
	nop
	jr	$ra
	nop
.Lnone:
	jr	$ra
	addu	$t6, $zero, $zero
.Ly_split:
	j	.Ldepth
	ori	$t6, $t6, 2
	.end	iegsCheckScreenSplit
