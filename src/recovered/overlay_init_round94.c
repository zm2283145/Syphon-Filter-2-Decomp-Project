#include "sf/recovered.h"

void PATHObjInit(uint8_t *object, int32_t variant)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t option);
    extern void InitCallee_801631C0(uint8_t *object, int32_t option);
    (void)variant;
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    *(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = 0x7FFF;
    *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x40;
    object[0] &= 0xD7;
    InitCallee_801631C0(object, 1);
    if (*(SfAddress *)(object + 0xC)) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
    }
}
