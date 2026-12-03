#include "sf/recovered.h"

int32_t EGSTextureSetSpriteTransparency(uint32_t *sprite, uint32_t mode)
{
    if (sprite == 0)
        return 0x16;
    sprite[0] &= ~0x40000000u;
    sprite[0] &= ~0x10000000u;
    sprite[0] &= ~0x20000000u;
    if (mode != 4u) {
        sprite[0] |= 0x40000000u;
        sprite[0] |= (mode & 3u) << 28;
    }
    return 0;
}
