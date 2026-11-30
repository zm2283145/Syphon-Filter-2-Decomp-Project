#include "sf/recovered.h"

/* Bounded views of observed retail offsets; original structures are unknown. */

uint32_t WeaponNumAvailable(const uint8_t *owner)
{
    const uint32_t *weapons = (const uint32_t *)(uintptr_t)*(const uint32_t *)(owner + 32);
    const uint32_t *masks = weapons + 15;
    uint32_t count = 0;
    uint32_t bits = masks[0];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    bits = masks[1];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    return count;
}

void CollisionGetHumanSphereCenter(const uint8_t *gobj, uint32_t height, int32_t *output)
{
    const uint8_t *sphere = (const uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 12);
    int32_t y;
    output[0] = *(const int16_t *)(sphere + 0x108);
    output[1] = *(const int16_t *)(sphere + 0x10a);
    y = *(volatile int32_t *)(output + 1);
    output[2] = *(const int16_t *)(sphere + 0x10c);
    output[1] = y + height;
}

uint32_t IsWideDoor(const uint8_t *gobj)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 8);
    const uint8_t *door = (const uint8_t *)(uintptr_t)*(const uint32_t *)(owner + 16);
    uint32_t wide = 0;
    if (*(const int32_t *)(door + 16) - *(const int32_t *)(door + 0) >= 225 ||
        *(const int32_t *)(door + 24) - *(const int32_t *)(door + 8) >= 225)
        wide = 1;
    return wide;
}

uint32_t iBonesModGetSkeletonState(uint8_t a0, uint8_t a1, uint8_t a2,
                                   uint8_t a3, uint8_t a4, uint8_t a5)
{
    uint32_t state = a0 != 0;
    if (a1) state = 2;
    if (a2) state = 3;
    if (a3) state = 4;
    if (a4) state = 5;
    if (a5) state = 6;
    return state;
}
