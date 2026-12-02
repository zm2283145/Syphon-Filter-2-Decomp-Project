#include "sf/recovered.h"

void EFFECTS2ObjInit(uint8_t *object, uint32_t mode)
{
    extern void InitCallee_8015BB50(int16_t type, uint32_t zero);
    extern void InitCallee_8002D3A8(int16_t type, SfAddress *first,
                                     SfAddress *second);
    uint8_t flags;
    SfAddress first;
    SfAddress second;

    object[0x26] = 0x10;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = 0x7fff;
    flags = object[0];
    object[0] = flags & 0xbf;
    if (mode == 0x52) {
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 8) |= 8;
    } else if (mode == 0x53) {
        object[0] = flags & 0xbd;
        InitCallee_8002D3A8(*(int16_t *)(object + 2), &first, &second);
        if (second)
            *(SfAddress *)(uintptr_t)(second + 4) = second + 8;
    }
}
