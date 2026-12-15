/* English PAL variant of src/data/sdata_8011F04C.c.
 * PAL height is 255 in this packed pair. US address labels are retained for comparison. */

extern char mGameCameraLagInfo[];

unsigned int D_8011F04C[6] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00FF0180, 0x0000033B, (unsigned int)mGameCameraLagInfo, 0x00000000, 0x00000000,
};
