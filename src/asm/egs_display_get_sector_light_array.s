# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x80010418, 44 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/egs_display_get_sector_light_array.s.
# EGSDisplayGetSectorLightArray - SF3 retail SCUS_946.40 0x80010418, 44 bytes (SF2 SYPHON.MAP / SF1 SIPHON.MAP name: EGSDisplayGetSectorLightArray)
# Ported unchanged from the SF1 repository src/asm/egs_display_get_sector_light_array.s (SF1 0x800C6A94); the SF3 bytes are identical.
#
# Judged hand-written assembly: compares through t0 loaded with li -1 before the branch, keeps unfilled branch delay slots and two separate jr returns; gcc would test a0 against -1 with addiu/bne on v-registers and share one return.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayGetSectorLightArray
	.ent	EGSDisplayGetSectorLightArray
EGSDisplayGetSectorLightArray:
	# uint16_t *EGSDisplayGetSectorLightArray(SECTOR *sector /*a0*/)
	# Returns sector->lightArray (offset 128), or NULL when sector is -1 or the array is NULL.
	li	$t0, -1
	beq	$t0, $a0, .Lnone	# sector == -1 (no sector)
	nop
	lw	$t0, 128($a0)		# sector->lightArray
	nop
	bnez	$t0, .Lhave
	nop
.Lnone:
	jr	$ra
	addu	$v0, $zero, $zero
.Lhave:
	jr	$ra
	addu	$v0, $t0, $zero
	.end	EGSDisplayGetSectorLightArray
