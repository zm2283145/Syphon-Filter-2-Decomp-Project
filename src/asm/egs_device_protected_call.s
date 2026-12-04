# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x800110E0, 212 bytes. Same instructions as the SF3 routine (SF3
# 0x800111B0) except the SF2 global offsets (lui 0x8012 with -4620/-4604/-4600/-4596/-4592/-4586/-4585/-4584 for SF3
# 6880/6896/6900/6904/6908/6914/6915/6916). The SF3 file holds both routines; SF2 splits them so each row links
# on its own (the partner is EGSDeviceProtectReturn (src/asm/egs_device_protect_return.s)).
# EGSDeviceProtectedCall / EGSDeviceProtectReturn - SF3 retail SCUS_946.40 0x800111B0..0x800112FB (212 + 120 bytes).
# The module continues with _patch1Array (0x800112FC, 48 zero bytes, a data buffer inside .text; SF2 credits it as
# neither C nor assembly and excludes its SF2 interval from the code denominator) and _Patch1 (src/asm/patch1.s). All four names and sizes are from the
# SF2 prototype SYPHON.MAP, same order and sizes in SF2.
#
# Judged hand-written assembly: EGSDeviceProtectedCall saves every s-register plus fp AND its argument registers a0-a3,
# stores sp/ra into globals through $at so EGSDeviceProtectReturn can unwind from anywhere (it reloads sp from a global
# and restores the saved registers - a setjmp/longjmp pair), calls through jalr t0; _Patch1 takes its inputs in
# t0/t5-t8 (non-ABI), uses the trapping add and li into $at, and writes into the 48-byte _patch1Array buffer that lives
# in .text (12 zero words; see patch1.s).
# Globals are left as numeric addresses (no confirmed names): 0x8011EDF4 (read), 0x8011EDFC/EE04/EE08/EE0C/EE10 (saved
# state, sp, ra, a2), bytes 0x8011EE16/EE17/EE18 (SF2 addresses).
#
# void EGSDeviceProtectedCall(void (*fn)(void *) /*a0*/, uint8_t flag /*a1*/, int a2, void *arg /*a3*/): calls fn(arg)
# with the protect-return context armed, then clears it. EGSDeviceProtectReturn: abandons the protected call.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).


	.set	noreorder
	.set	noat
	.text
	.globl	EGSDeviceProtectedCall
	.ent	EGSDeviceProtectedCall
EGSDeviceProtectedCall:
	addiu	$sp, $sp, -80
	sw	$s0, 24($sp)
	sw	$s1, 28($sp)
	sw	$s2, 32($sp)
	sw	$s3, 36($sp)
	sw	$s4, 40($sp)
	sw	$s5, 44($sp)
	sw	$s6, 48($sp)
	sw	$s7, 52($sp)
	sw	$fp, 56($sp)
	sw	$a0, 60($sp)
	sw	$a1, 64($sp)
	sw	$a2, 68($sp)
	sw	$a3, 72($sp)
	sw	$ra, 76($sp)
	lui	$t0, 0x8012
	lw	$t0, -4620($t0)
	lui	$at, 0x8012
	sw	$sp, -4600($at)
	lui	$at, 0x8012
	sw	$ra, -4596($at)
	lui	$at, 0x8012
	sw	$t0, -4604($at)
	lui	$at, 0x8012
	sb	$a1, -4584($at)
	lui	$at, 0x8012
	sw	$a2, -4592($at)
	addu	$t0, $a0, $zero
	jalr	$t0
	addu	$a0, $a3, $zero
	lw	$ra, 76($sp)
	lw	$s0, 24($sp)
	lw	$s1, 28($sp)
	lw	$s2, 32($sp)
	lw	$s3, 36($sp)
	lw	$s4, 40($sp)
	lw	$s5, 44($sp)
	lw	$s6, 48($sp)
	lw	$s7, 52($sp)
	lw	$fp, 56($sp)
	lw	$a0, 60($sp)
	lw	$a1, 64($sp)
	lw	$a2, 68($sp)
	lw	$a3, 72($sp)
	addiu	$sp, $sp, 80
	lui	$at, 0x8012
	sw	$zero, -4600($at)
	lui	$at, 0x8012
	sw	$zero, -4596($at)
	lui	$at, 0x8012
	sw	$zero, -4604($at)
	jr	$ra
	nop
	.end	EGSDeviceProtectedCall
