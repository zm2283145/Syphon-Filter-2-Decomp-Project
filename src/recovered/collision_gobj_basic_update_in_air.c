#include "sf/recovered.h"

/* iCollisionGobjBasicUpdateInAir (SYPHON.MAP name by position, SF2 prototype 0x8008C9A0 with the same size) */

/* iCollisionGobjBasicUpdateInAir (SYPHON.MAP name by position: SF2 prototype 0x8008C9A0, same size, between
 * iCollisionGobjUpdateFallState and iCollisionGobjUpdateRotation). Updates the airborne bits of the collision
 * flags (gobj+0xC -> +0x154) from the fall speed: on ground (bit 1) clears 0x80, bit 18 clears bit 17; slow
 * falls (<= 0x40000) or grounded objects set bit 17 unless bit 18 is set; fast falls while airborne set 0x80. */

void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t fall)
{

#define AIR_FLAGS (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154))
    if (AIR_FLAGS & 2) AIR_FLAGS &= ~0x80;
    if (AIR_FLAGS & 0x40000) AIR_FLAGS &= ~0x20000;
    if (fall <= 0x40000 || (AIR_FLAGS & 2)) {
        if (!(AIR_FLAGS & 0x40000)) AIR_FLAGS |= 0x20000;
    }
    if (fall > 0x40000 && !(AIR_FLAGS & 2)) AIR_FLAGS |= 0x80;
#undef AIR_FLAGS
}