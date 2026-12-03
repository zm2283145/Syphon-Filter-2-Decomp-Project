#include "sf/recovered.h"

/* ssGobjForceSorting: SYPHON.MAP name (SF2 counterpart by position, size 180 and references gGobjArray). Sets/clears the forced-sorting flag (bit 24) of a gobj model and its 7-bit depth bias (bits 25-31). The goto layout reproduces retail's linear compare chain with the case bodies in reverse order. */

void ssGobjForceSorting(uint16_t index, int32_t mode)
{
    uint8_t *model;
    int32_t bias;

    model = *(uint8_t **)((uint8_t *)gGobjArray[index] + 8);
    if (mode == 0) {
        *(uint32_t *)(model + 0x14) &= ~0x01000000;
        return;
    }
    *(uint32_t *)(model + 0x14) |= 0x01000000;
    if (mode == 1) goto back2;
    if (mode == 2) goto back1;
    if (mode == 3) goto level;
    bias = 16;
    if (mode != 4) goto set;
    bias = 8;
    goto set;
level:
    bias = 0;
    goto set;
back1:
    bias = -8;
    goto set;
back2:
    bias = -16;
set:
    *(uint32_t *)(model + 0x14) = (*(uint32_t *)(model + 0x14) & 0x01FFFFFF) | (bias << 25);
}
