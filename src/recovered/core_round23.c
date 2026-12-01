#include "sf/recovered.h"

/* Volatile stack argument reads retain the observed retail instruction order. */
void EGSDisplayBuildPoly4FTrans(uint8_t *packet, uint32_t color, uint32_t xy0,
                                uint32_t xy1, uint32_t xy2, uint32_t xy3,
                                uint32_t blend_mode)
{
    register uint8_t *output __asm__("$8") = packet;
    *(uint32_t *)(output + 8) = 0x05000000;
    *(volatile uint16_t *)(output + 4) = 0;
    {
        register uint32_t third __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth __asm__("$4") = *(volatile uint32_t *)&xy3;
        register uint32_t mode __asm__("$9") =
            *(volatile uint32_t *)&blend_mode;
        *(uint32_t *)(output + 12) = color | 0x28000000;
        *(uint32_t *)(output + 16) = xy0;
        *(uint32_t *)(output + 20) = xy1;
        *(uint32_t *)(output + 24) = third;
        *(uint32_t *)(output + 28) = fourth;
        if (mode < 4) {
            *(uint16_t *)(output + 6) = mode;
            output[15] |= 2;
        } else {
            *(uint16_t *)(output + 6) = 4;
        }
    }
}

int32_t NPCPathDeltaToAction(uint32_t unused, const uint8_t *object,
                             const uint32_t *target, uint32_t *output)
{
    const uint32_t *position =
        (const uint32_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    uint32_t delta[3];

    delta[0] = target[0] - position[0];
    delta[1] = 0;
    delta[2] = target[2] - position[2];
    return GTEMath_VectorNormal(delta, output);
}
