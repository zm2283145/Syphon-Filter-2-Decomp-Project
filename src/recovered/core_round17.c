#include "sf/recovered.h"

/* Register bindings retain the observed PS1 instruction order. */
void iGameCameraScriptedCamCollapsePathToSinglePoint(uint8_t *path,
                                                      int32_t count)
{
    int32_t i = 1;
    if (i < count) {
        register uint16_t *entry __asm__("$3") = (uint16_t *)(path + 8);
        do {
            entry[0] = *(const uint16_t *)(path + 0);
            entry[1] = *(const uint16_t *)(path + 2);
            entry[2] = *(const uint16_t *)(path + 4);
            ++i;
            entry += 4;
        } while (i < count);
    }
}

void iTextAnimateStringOff(uint8_t *node)
{
    register uint8_t *cursor __asm__("$7") = node;
    while (cursor) {
        int32_t count = *(uint16_t *)(cursor + 0x0c);
        register uint8_t *data __asm__("$3") =
            (uint8_t *)(uintptr_t)*(SfAddress *)cursor;
        if (count > 0) {
            register uint8_t *sprite __asm__("$5") = data + 6;
            do {
                --count;
                sprite[-2] -= sprite[-2] >> 2;
                sprite[-1] -= sprite[-1] >> 2;
                sprite[0] -= sprite[0] >> 2;
                sprite += 16;
            } while (count > 0);
        }
        cursor = (uint8_t *)(uintptr_t)*(SfAddress *)(cursor + 0x18);
    }
}

int32_t movementGobjIsStopMovingAndRotating(uint8_t *object)
{
    uint8_t *movement = *(uint8_t **)(object + 0x0c);
    uint32_t flags = *(uint32_t *)(movement + 0x104);

    if ((flags & 0x400) != 0 &&
        (*(uint32_t *)(movement + 0x154) & 0x40000) != 0) {
        /* Keep checking the movement and rotation axes. */
    } else if ((flags & 0x200) != 0)
        return 0;

    if ((uint32_t)(*(int32_t *)(movement + 0x60) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x64) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x68) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe0) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe4) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe8) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xf0) + 0x1200) <= 0x2400 &&
        (uint32_t)(*(int32_t *)(movement + 0xf4) + 0x1200) <= 0x2400) {
        register uint32_t test __asm__("$2");
        test = (uint32_t)(*(int32_t *)(movement + 0xf8) + 0x1200) <= 0x2400;
        if (test)
            return 1;
    }
    return 0;
}
