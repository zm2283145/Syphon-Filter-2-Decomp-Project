/* MAIN .sdata 0x8011F04C-0x8011F064 (24 bytes), 1 object(s).
 * gp-relative scalars split at the addresses the code reads or writes (by access width) and at named globals.
 * Names come from the prototype SYPHON.MAP where it has the object; D_/jtbl_<address> are placeholders.
 * Element types are storage widths; the original declarations are not reconstructed. */

extern char mGameCameraLagInfo[];

unsigned int D_8011F04C[6] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00F00180, 0x0000033B, (unsigned int)mGameCameraLagInfo, 0x00000000, 0x00000000,
};
