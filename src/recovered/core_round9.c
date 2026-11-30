#include "sf/recovered.h"

/* Observed retail packet and linked-node offsets. */

void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x03000000;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x40000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
}

void EGSDisplayBuildTile1(uint8_t *packet, uint32_t color, uint32_t xy)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x02000000;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x68000000;
    *(uint32_t *)(packet + 16) = xy;
}

uint8_t *EGSDisplayGetHA(const uint8_t *gobj, int32_t type)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 32);
    while (node) {
        uint8_t *item = (uint8_t *)(uintptr_t)*(const uint32_t *)node;
        if (type < 0 || *(int16_t *)(item + 4) == type)
            return item;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}

uint8_t *iGameCameraFindFirstFixedCamWithMatchingCameraMode(const uint8_t *camera,
                                                            uint32_t mode)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)(camera + 0x14a0);
    while (node) {
        uint8_t *fixed = (uint8_t *)(uintptr_t)*(const uint32_t *)node;
        if (*(uint32_t *)fixed == mode)
            return fixed;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}
