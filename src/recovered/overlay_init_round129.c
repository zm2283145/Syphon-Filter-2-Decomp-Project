#include "sf/recovered.h"

void HELICOPTERObjInit(uint8_t *object, int32_t mode)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_8004CD34(uint8_t *object, void *source, int32_t mode);
    extern int32_t InitCallee_8015E6E8(uint8_t *object);
    extern void InitCallee_8002CED4(uint8_t *value, int32_t zero);
    extern void InitCallee_80066924(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_80039750(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_8008FBA4(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t extra);
    extern void InitCallee_8015ECC0(uint8_t *object);
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 0x11;
    *(SfAddress *)(object + 0x10) = 0;
    InitCallee_8004CD34(object, (void *)(uintptr_t)*(SfAddress *)(object + 0x14), 3);
    object[0x24] = (object[0x24] | 0x10) & 0x7F;
    object[0] &= 0x17;
    if ((uint8_t)InitCallee_8015E6E8(object) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
    }
    InitCallee_8002CED4((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
    InitCallee_80066924(object, 0, 0, 0, 0);
    InitCallee_80039750(object, 0xA000, 1);
    InitCallee_8008FBA4(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         -1, 0x800, -1, 0xC00);
    if (mode == 0x2D) InitCallee_8015ECC0(object);
}
