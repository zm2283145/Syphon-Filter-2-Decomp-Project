/* Internal pointers in the CD driver refer to the mode byte and word 142. */
_Static_assert(sizeof(CD_mode) == 4 && sizeof(CD_intstr) == 157 * 4, "CD driver layout");
__asm__(".globl asyncCommand\n.set asyncCommand, CD_intstr + 32\n.size asyncCommand, 256\n"
        ".globl hasStatus\n.set hasStatus, CD_intstr + 288\n.size hasStatus, 256\n"
        ".globl reg0\n.set reg0, CD_intstr + 544\n.size reg0, 4\n"
        ".globl reg1\n.set reg1, CD_intstr + 548\n.size reg1, 4\n"
        ".globl reg2\n.set reg2, CD_intstr + 552\n.size reg2, 4\n"
        ".globl reg3\n.set reg3, CD_intstr + 556\n.size reg3, 4");
__asm__(".globl D_8011D1D9\n.set D_8011D1D9, CD_mode + 1\n.size D_8011D1D9, 1\n"
        ".globl D_8011D498\n.set D_8011D498, CD_intstr + 568\n.size D_8011D498, 4");
