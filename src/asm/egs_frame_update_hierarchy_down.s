# SF2 port (main-a round 10): SF2 retail SCUS_944.51 0x80010F30, 340 bytes, is byte-identical to the SF3 routine below
# (sha256 of the SF2 retail bytes equals the SF3 target); copied unchanged from SF3 main-a src/asm/egs_frame_update_hierarchy_down.s.
# EGSFrameUpdateHierarchyDown - SF3 retail SCUS_946.40 0x80010F30, 340 bytes (SF2 SYPHON.MAP name: EGSFrameUpdateHierarchyDown)
# SYMS: EGSCompMatrixLV=0x80010C44
#
# Judged hand-written assembly: trapping addi for the stack adjust, saves and restores its own argument registers
# a0-a2 (and s5, which it never uses) so callers can rely on a0-a2 surviving the recursive calls, copies registers
# with addiu rd, rs, 0 as well as addu, keeps unfilled delay slots and a far "return 43" stub after the epilogue;
# none of that is gcc 2.7.2 output.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
#
# Layout (field names are guesses):
#   frame: MATRIX world (32 bytes); +32 node
#   node:  MATRIX local (32 bytes); +32 parent world MATRIX *; +36 first child frame; +40 next sibling frame;
#          +44 dirty flag
# int EGSFrameUpdateHierarchyDown(frame /*a0*/, int dirty /*a1*/)
#   Depth-first walk: children first, then world = parent * local (EGSCompMatrixLV) or a plain copy of the local
#   matrix for a root, then the siblings; returns 0, or 43 for a null frame/node.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSFrameUpdateHierarchyDown
	.ent	EGSFrameUpdateHierarchyDown
EGSFrameUpdateHierarchyDown:
	addi	$sp, $sp, -44
	sw	$s0, 4($sp)
	sw	$s1, 8($sp)
	sw	$s2, 12($sp)
	sw	$s3, 16($sp)
	sw	$s4, 20($sp)
	sw	$s5, 24($sp)
	sw	$a0, 28($sp)
	sw	$a1, 32($sp)
	sw	$a2, 36($sp)
	sw	$ra, 40($sp)
	beq	$a0, $zero, .Lnull
	nop
	lw	$s4, 32($a0)		# s4 = node
	nop
	beq	$s4, $zero, .Lnull
	nop
	lw	$s2, 36($s4)		# s2 = first child
	lw	$s0, 40($s4)		# s0 = next sibling
	lw	$s3, 44($s4)		# s3 = node dirty flag
	beq	$s2, $zero, .Lno_child
	nop
	addu	$a2, $a0, $zero		# keep the frame (a2 survives the call)
	jal	EGSFrameUpdateHierarchyDown	# update the children first (dirty still in a1)
	addu	$a0, $s2, $zero
	addu	$a0, $a2, $zero
.Lno_child:
	or	$s3, $s3, $a1		# dirty |= inherited dirty
	beq	$s3, $zero, .Lclean
	lw	$s1, 32($s4)		# s1 = parent world matrix (delay slot)
	nop
	beq	$s1, $zero, .Lcopy
	nop
	addiu	$a1, $s4, 0		# local matrix
	addu	$a2, $a0, $zero		# out = frame world matrix
	jal	EGSCompMatrixLV
	addu	$a0, $s1, $zero		# parent world matrix
	beq	$s0, $zero, .Ldone
	nop
	j	.Lsibling
	addu	$a0, $a2, $zero
.Lclean:
	beq	$s0, $zero, .Lclean_last
	nop
	j	.Lsibling
	addu	$a2, $a0, $zero
.Lclean_last:
	bne	$s1, $zero, .Ldone
	nop
.Lcopy:
	addiu	$a2, $s4, 0		# root: world = local (32-byte copy)
	addu	$a3, $a0, $zero
	lw	$t0, 0($a2)
	lw	$t1, 4($a2)
	lw	$t2, 8($a2)
	lw	$t3, 12($a2)
	lw	$t4, 16($a2)
	lw	$t5, 20($a2)
	lw	$t6, 24($a2)
	lw	$t7, 28($a2)
	sw	$t0, 0($a3)
	sw	$t1, 4($a3)
	sw	$t2, 8($a3)
	sw	$t3, 12($a3)
	sw	$t4, 16($a3)
	sw	$t5, 20($a3)
	sw	$t6, 24($a3)
	sw	$t7, 28($a3)
.Lsibling:
	addu	$a2, $a0, $zero
	beq	$s0, $zero, .Ldone
	addu	$a0, $s0, $zero
	jal	EGSFrameUpdateHierarchyDown	# then the siblings, with this node's dirty flag
	addu	$a1, $s3, $zero
.Ldone:
	sw	$zero, 44($s4)		# node is clean now
	addu	$v0, $zero, $zero
.Lreturn:
	lw	$ra, 40($sp)
	lw	$a2, 36($sp)
	lw	$a1, 32($sp)
	lw	$a0, 28($sp)
	lw	$s5, 24($sp)
	lw	$s4, 20($sp)
	lw	$s3, 16($sp)
	lw	$s2, 12($sp)
	lw	$s1, 8($sp)
	lw	$s0, 4($sp)
	jr	$ra
	addi	$sp, $sp, 44
.Lnull:
	j	.Lreturn
	addiu	$v0, $zero, 43
	.end	EGSFrameUpdateHierarchyDown
