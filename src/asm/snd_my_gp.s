# 989snd global-pointer switch routines - SF2 retail SCUS_944.51 StoreMyGP 0x801052F0 (16 B), MyGP 0x80105300 (24 B),
# TheirGP 0x80105318 (16 B). Names, order and sizes from the SF2 prototype SYPHON.MAP (StoreMyGP 0x800FE88C,
# MyGP 0x800FE89C, TheirGP 0x800FE8B4; globals gMyGP 0x8011734C / gTheirGP 0x80117350 there, 0x8011E03C / 0x8011E040
# in retail). SF2 keeps one routine per file so each row links on its own.
#
# Judged hand-written assembly: the routines read and write the $gp register itself as data (sw $gp to a global, and
# lw into $gp), which C cannot express; no frame, $at used as the address temporary. They let the sound driver run
# its callbacks with its own small-data base (MyGP) and switch back to the caller's (TheirGP); StoreMyGP records the
# driver's $gp at init. Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	MyGP
	.ent	MyGP
MyGP:
	lui	$at, %hi(gTheirGP)
	sw	$gp, %lo(gTheirGP)($at)
	lui	$gp, %hi(gMyGP)
	lw	$gp, %lo(gMyGP)($gp)
	jr	$ra
	nop
	.end	MyGP
