#include "sf/recovered.h"

void InitFunction_07758(uint8_t *object, int16_t variant)
{
    extern SfAddress InitCallee_80045AA4(int16_t id, int16_t variant);
    extern void InitCallee_8002CFCC(uint8_t *other, SfAddress data);
    uint8_t *base = object;
    uint8_t *other;
    other = (uint8_t *)(uintptr_t)InitCallee_80045AA4(
        *(int16_t *)(base + 2), variant);
    if (*(int16_t *)(other + 2) != *(int16_t *)(base + 2)) {
        SfAddress info = *(SfAddress *)(base + 8);
        SfAddress linked;
        InitCallee_8002CFCC(other, *(SfAddress *)(uintptr_t)(info + 0xC));
        linked = *(SfAddress *)(other + 0x18);
        other[0x25] = 0xFF;
        *(uint16_t *)(uintptr_t)(linked + 8) = *(uint16_t *)(uintptr_t)(linked + 6);
        other[0x24] |= 0x10;
    }
}
