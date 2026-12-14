/* CheckCallback reads the upper halfword of the first callback state word. */
__asm__(".globl callbackStateWord\n.set callbackStateWord, D_8011BD98 + 88\n"
        ".size callbackStateWord, 4");
__asm__(".globl sf_main_half_8011bdf2\n.set sf_main_half_8011bdf2, D_8011BD98 + 90\n"
        ".size sf_main_half_8011bdf2, 2");
