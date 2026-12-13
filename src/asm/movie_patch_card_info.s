    .set noreorder
    .set noat
    .text
    .globl _patch_card_info
    .ent _patch_card_info
_patch_card_info:
    # A shared save word in PATCH BSS takes the place of a stack frame.
    lui     $at,%hi(cardPatchReturn)
    sw      $ra,%lo(cardPatchReturn)($at)

    # Resolve entry 0x5B in the table returned by BIOS B0:57.
    # Clear the word at +0x1988 before flushing the instruction cache.
    addiu   $t1,$zero,0x57
    addiu   $t2,$zero,0xb0
    jalr    $t2
     nop
    addiu   $t2,$zero,9
    lw      $v0,0x16c($v0)
    nop
    addi    $v1,$v0,0x1988
    jal     FlushCache
     sw     $zero,0($v1)

    lui     $ra,%hi(cardPatchReturn)
    lw      $ra,%lo(cardPatchReturn)($ra)
    nop
    jr      $ra
     nop
    .end _patch_card_info
