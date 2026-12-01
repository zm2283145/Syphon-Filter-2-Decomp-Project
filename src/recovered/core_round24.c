#include "sf/recovered.h"

int32_t NPCDeltaToPathPoint(const uint8_t *path, const uint8_t *object,
                            uint32_t index, uint32_t *output)
{
    register const uint8_t *point __asm__("$2") =
        (const uint8_t *)(index * 12 + (uintptr_t)path);
    const uint32_t *position =
        (const uint32_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    uint32_t delta[3];

    /* Retain the retail address calculation without emitting instructions. */
    __asm__ volatile ("" : "+r" (point));
    delta[0] = *(const int16_t *)(point + 0) - position[0];
    delta[1] = 0;
    delta[2] = *(const int16_t *)(point + 4) - position[2];
    return GTEMath_VectorNormal(delta, output);
}

void iMovementGobjUpdateMovement(uint8_t *object, uint8_t translate,
                                  uint8_t rotate)
{
    uint8_t *movement =
        (uint8_t *)(uintptr_t)*(SfAddress *)(object + 0x0c);
    if (translate) {
        uint32_t current_x = *(uint32_t *)(movement + 0x50);
        uint32_t x = *(uint32_t *)(movement + 0x60);
        uint32_t y = *(uint32_t *)(movement + 0x64);
        uint32_t z = *(uint32_t *)(movement + 0x68);
        *(uint32_t *)(movement + 0x50) = current_x + x;
        *(uint32_t *)(movement + 0x54) += y;
        *(uint32_t *)(movement + 0x58) += z;
    }
    if (rotate) {
        uint32_t current_x = *(uint32_t *)(movement + 0xd0);
        uint32_t x = *(uint32_t *)(movement + 0xe0);
        uint32_t y = *(uint32_t *)(movement + 0xe4);
        uint32_t z = *(uint32_t *)(movement + 0xe8);
        *(uint32_t *)(movement + 0xd0) = current_x + x;
        *(uint32_t *)(movement + 0xd4) += y;
        *(uint32_t *)(movement + 0xd8) += z;
    }
}
