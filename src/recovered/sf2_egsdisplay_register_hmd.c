#include "sf/recovered.h"

/* EGSDisplayRegisterHMD: SYPHON.MAP name. Sums the vertex-triplet counts (+8) of an HMD's primitive blocks (count +4,
 * blocks chained by their size word from 36 + 4 * word +8) and raises gHMDVertTriplets to it; a 15-block model gets
 * its fixed light offsets patched (+420/+436/+452/+468 of the block at +20). */
void EGSDisplayRegisterHMD(int32_t *hmd)
{
    extern int16_t gHMDVertTriplets_s __asm__("gHMDVertTriplets");
    int32_t pad[1];
    int32_t i;
    int32_t total = 0;
    int32_t *blk = (int32_t *)(hmd[2] * 4 + (uintptr_t)hmd + 36);

    for (i = 0; i < hmd[1]; i++) {
        total += blk[2];
        blk = (int32_t *)((uint8_t *)blk + blk[0]);
    }
    if (gHMDVertTriplets_s < total)
        gHMDVertTriplets_s = total;
    if (hmd[1] == 15) {
        typedef struct { int32_t a[4]; } L4;
        L4 *l = (L4 *)((uint8_t *)hmd + hmd[5] + 420);

        l[0].a[0] = -51;
        l[1].a[0] = -10;
        l = (L4 *)((uint8_t *)hmd + hmd[5] + 420);
        l[2].a[0] = -20;
        l[3].a[0] = 20;
    }
}