# SF2 port (main-a round 11): SF2 retail SCUS_944.51 0x80075FF4, 80 bytes. Same instructions as the SF3 routine below
# (SF3 address 0x800784A4) except: ParticleTransformWorldToScreen 0x800784F4 -> 0x80076044; 1368($gp) -> 1284($gp); 1364($gp) -> 1280($gp); gp+1364 -> gp+1280; gp+1368 -> gp+1284.
# ParticleUpdateGlass - SF3 retail SCUS_946.40 0x800784A4, 80 bytes (SF2 SYPHON.MAP name and size by position, followed by
# ParticleTransformWorldToScreen 112).
#
# Judged hand-written assembly: 8-byte frame with ra at 0(sp) around a jal (gcc 2.7.2 always reserves the 16-byte
# outgoing argument area), a dead 'lw t4' that is immediately overwritten, and it ends by jumping into the epilogue
# stored at the end of the ParticleTransformWorldToScreen code slot (0x80078554) instead of returning itself.
# Self-modifying: on first use it copies 24 instruction words of EGSDisplayTransformWorldToScreen into the 96-byte
# zero code slot at ParticleTransformWorldToScreen (EGSMiscMemcpy, word count), stores the slot address in the
# routine pointer at gp+1280 and sets the flag byte at gp+1284. The 96-byte slot itself is runtime-filled data
# inside .text. The linked allocation includes the slot but only the 80-byte
# head and the 16-byte return path at 0x800760A4 are executable at load time.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: ParticleTransformWorldToScreen=0x80076044 EGSDisplayTransformWorldToScreen=0x800107B4 EGSMiscMemcpy=0x80010750

	.set	noreorder
	.set	noat
	.text
	.globl	ParticleUpdateGlass
	.ent	ParticleUpdateGlass
ParticleUpdateGlass:
	lbu	$v0, 1284($gp)		# code slot already filled?
	addiu	$sp, $sp, -8		# 8-byte frame: no outgoing argument area (gcc always reserves 16)
	bne	$v0, $zero, .Ldone
	sw	$ra, 0($sp)
	lui	$a0, %hi(ParticleTransformWorldToScreen)
	addiu	$a0, $a0, %lo(ParticleTransformWorldToScreen)
	lui	$a1, %hi(EGSDisplayTransformWorldToScreen)
	addiu	$a1, $a1, %lo(EGSDisplayTransformWorldToScreen)
	addiu	$a2, $zero, 24
	jal	EGSMiscMemcpy		# copy 24 instruction words into the empty code slot
	nop
	lui	$t0, %hi(ParticleTransformWorldToScreen)
	addiu	$t0, $t0, %lo(ParticleTransformWorldToScreen)
	lw	$t4, 1280($gp)		# dead load (overwritten next) - not compiler output
	addu	$t4, $t0, $zero
	addiu	$v0, $zero, 1
	sw	$t4, 1280($gp)		# routine pointer = patched slot
	sb	$v0, 1284($gp)		# slot filled
.Ldone:
	j	.Lreturn
	nop
	.type	ParticleTransformWorldToScreen, @object
ParticleTransformWorldToScreen:
	.space	96
	.size	ParticleTransformWorldToScreen, .-ParticleTransformWorldToScreen
.Lreturn:
	lw	$ra, 0($sp)
	addiu	$sp, $sp, 8
	jr	$ra
	nop
	.end	ParticleUpdateGlass
