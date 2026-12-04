# GetSp - SF2 retail SCUS_944.51 0x800F9264, 16 bytes (SYPHON.MAP GetSp, prototype 0x800F2E10, size 16 by the map
# order). Returns the current stack pointer: 'jr ra' with 'addu v0,sp,zero' (move) in the delay slot, then two nop words of
# padding inside the routine's map extent.
#
# Judged hand-written assembly: it returns the $sp register itself, which C cannot express (a compiled function would
# return its own adjusted frame or need an asm statement), and it has no prologue. Matched as an assembly source file
# (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	GetSp
	.ent	GetSp
GetSp:
	jr	$ra
	addu	$v0, $sp, $zero
	nop
	nop
	.end	GetSp
