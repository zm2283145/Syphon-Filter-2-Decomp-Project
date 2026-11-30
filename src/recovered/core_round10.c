#include "sf/recovered.h"

/* Retail field offsets and packet operations; original layouts are unknown. */

void EGSDisplayFlashlightInit(uint32_t *light)
{
    uint32_t mask = 0x00ffffff;
    int32_t index = 3;
    uint32_t *end = light + 3;
    light[3] = 80;
    light[4] = 14;
    light[0] = 0;
    light[2] = 0;
    light[1] = 0;
    light[5] = 6;
    light[6] = 0;
    light[7] = mask;
    do {
        end[16] = 0;
        --index;
        --end;
    } while (index >= 0);
}

uint32_t GetTPage(uint32_t type, uint32_t abr, uint32_t x, uint32_t y)
{
    return ((type & 3) << 7) | ((abr & 3) << 5) |
           (((int32_t)(y & 0x100)) >> 4) |
           (((int32_t)(x & 0x3ff)) >> 6) | ((y & 0x200) << 2);
}

uint32_t ReadVarLen(const uint8_t *data, uint32_t *length)
{
    uint32_t value = *data;
    uint32_t count = 1;
    uint32_t next;
    if (value & 0x80) {
        value &= 0x7f;
        do {
            ++data;
            ++count;
            next = *data;
            value = (value << 7) + (next & 0x7f);
        } while (next & 0x80);
    }
    *length = count;
    return value;
}

void snd_ResetControllers(uint8_t *state)
{
    int32_t index;
    *(uint16_t *)(state + 64) = 0;
    for (index = 0; index < 16; ++index) {
        (state + index)[68] = 0;
        (state + index)[84] = 127;
        *(uint16_t *)(state + 100 + index * 2) = 0;
        *(uint16_t *)(state + 132 + index * 2) = 8192;
    }
    *(uint16_t *)(state + 66) = 0;
}
