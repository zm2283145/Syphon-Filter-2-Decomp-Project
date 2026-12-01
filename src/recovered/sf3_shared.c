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

void iTranslateString(uint8_t *node, int32_t dx, int32_t dy)
{
    /* Retail reserves eight stack bytes; the original local is unknown. */
    volatile uint8_t frame[8];
    register uint8_t *cursor __asm__("$8") = node;
    while (cursor) {
        int32_t count = *(const uint16_t *)(cursor + 0x0c);
        int32_t i = 0;
        if (count > 0) {
            do {
                register uint32_t offset __asm__("$4") = (uint32_t)i << 4;
                {
                    register uint8_t *sprite __asm__("$3") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 8) += dx;
                }
                {
                    register uint8_t *sprite __asm__("$4") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 10) += dy;
                }
                ++i;
            } while (i < *(const uint16_t *)(cursor + 0x0c));
        }
        cursor = (uint8_t *)(uintptr_t)
                 *(const SfAddress *)(cursor + 0x18);
    }
}

void ShadowCalculateProjectionMatrixTranslation(const uint8_t *shadow,
                                                 uint8_t *projection)
{
    typedef struct SfShadowMatrixWords {
        uint32_t word[4];
    } SfShadowMatrixWords;
    SfShadowMatrixWords matrix = *(const SfShadowMatrixWords *)(uintptr_t)
                                 *(const SfAddress *)(shadow + 0x0c);
    matrix.word[1] = *(const int16_t *)(uintptr_t)
                     (*(const SfAddress *)(shadow + 0x0c) + 0x106);
    *(uint32_t *)(projection + 0x14) = matrix.word[0];
    *(uint32_t *)(projection + 0x18) = matrix.word[1];
    *(uint32_t *)(projection + 0x1c) = matrix.word[2];
}
