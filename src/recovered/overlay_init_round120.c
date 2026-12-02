#include "sf/recovered.h"

void IMAGEObjInit(uint8_t *object, int32_t mode, int32_t option)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_8004CD34(uint8_t *object, void *source, int32_t zero);
    extern uint8_t InitGlobal_8012C7D8;
    SfAddress inner;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 0;
    InitCallee_8004CD34(object, &InitGlobal_8012C7D8, 0);
    *(SfAddress *)(object + 0x10) = 0;
    object[0] &= 0x7F;
    if (mode != 0x2F || option != 1) {
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 8) &= 0xF7;
        object[0x24] |= 0x80;
    } else {
        inner = *(SfAddress *)(object + 8);
        *(uint8_t *)(uintptr_t)(inner + 8) |= 8;
    }
}
