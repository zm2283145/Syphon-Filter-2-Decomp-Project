#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C, then rebuilt
 * independently against the SF2 NTSC-U retail executable. */

uint8_t *EGSDisplayHAGetHipMotionArray(const uint8_t *owner)
{
    SfAddress animation = *(const SfAddress *)(owner + 0x0c);
    uint32_t marker = *(const uint32_t *)(uintptr_t)(animation - 4);
    uint32_t distance;
    uint8_t *header;
    if ((marker & 0xffffu) != 0xefefu)
        return 0;
    distance = ((int32_t)marker >> 8 & 0xff00) + (marker >> 24);
    header = (uint8_t *)(uintptr_t)(animation - distance);
    if (*header != 0xeau)
        return 0;
    return header + 4;
}

void iFaceCollisionClearOutTempProximityBits(uint8_t *face)
{
    if (face == 0)
        return;
    do {
        uint32_t mask = 0xfffffff1u;
        uint16_t *flags = (uint16_t *)(face + 0x1a);
        *flags = (uint16_t)(*flags & mask);
        face = (uint8_t *)(uintptr_t)*(SfAddress *)(face + 4);
    } while (face != 0);
}

void snd_ToneOwnerProc(uint32_t tone, uint8_t *owner, int32_t event)
{
    if (event < 5) {
        if (event > 0)
            *(uint32_t *)(owner + 0x1c) &= ~(1u << tone);
    }
}

void TextSpriteInitialize(uint8_t *sprites, uint32_t count)
{
    /* The eight-byte stack reservation is observed in both retail builds. */
    volatile uint8_t frame[8];
    uint8_t *word = sprites;
    int32_t i = (int32_t)count - 1;
    if (count != 0) {
        do {
            sprites[15] = 8;
            sprites[4] = 0;
            sprites[5] = 0;
            sprites[6] = 0;
            sprites += 16;
            *(uint32_t *)word = 0;
            word += 16;
        } while (--i != -1);
    }
}
