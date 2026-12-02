#include "sf/recovered.h"

void FALLINGObjInit(uint8_t *object, int32_t mode)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_801631C0(uint8_t *object, int32_t mode);
    extern void InitCallee_80066924(uint8_t *object, int32_t a, int32_t b,
                                     int32_t c, int32_t d);
    extern void InitCallee_80039750(uint8_t *object, int32_t flags, int32_t mode);
    extern void InitCallee_8008FBA4(uint8_t *object, SfAddress value,
                                     int32_t kind, int32_t flags,
                                     int32_t one, int32_t mask);
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x24] |= 0x80;
    if (mode == 0x78) {
        object[0] = 0;
        object[1] &= 0xF8;
    } else {
        object[0] &= 0xA7;
    }
    InitCallee_801631C0(object, 1);
    if (*(SfAddress *)(object + 0x0C)) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
        InitCallee_80066924(object, 0, 0, 0, 0);
    }
    *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x40;
    InitCallee_80039750(object, 0xA000, 1);
    InitCallee_8008FBA4(object,
                         *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x0C) + 4),
                         0x666, 0x800, 1, 0xC00);
}
