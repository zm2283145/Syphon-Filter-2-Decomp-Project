#include "sf/recovered.h"

void EGSMiscBitCopy(uint8_t *destination, const uint8_t *source, int32_t bits)
{
    uint32_t alignment = (uint32_t)(uintptr_t)source |
                         (uint32_t)(uintptr_t)destination;
    int32_t width;
    if (alignment & 1)
        width = 1;
    else if (alignment & 2)
        width = 2;
    else
        width = 4;
    switch (width) {
    case 1:
        while (bits > 0) {
            *destination++ = *source++;
            bits -= 8;
        }
        break;
    case 2:
        while (bits > 0) {
            *(uint16_t *)destination = *(const uint16_t *)source;
            source += 2;
            bits -= 16;
            destination += 2;
        }
        break;
    case 4:
        while (bits > 0) {
            *(uint32_t *)destination = *(const uint32_t *)source;
            source += 4;
            bits -= 32;
            destination += 4;
        }
        break;
    }
}

void SysSetMusicExciteLevel(uint8_t value)
{
    snd_SetGlobalExcite(value);
}

void SysUpdateMusicExciteLevel(int32_t target)
{
    int32_t current = snd_GetGlobalExcite();
    if (target < current)
        current = (int32_t)((uint32_t)current - 5u);
    if (current < target)
        current = target;
    snd_SetGlobalExcite((uint8_t)current);
}
