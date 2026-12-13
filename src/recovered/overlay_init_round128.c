#include "sf/recovered.h"

void ROTATINGObjInit(uint8_t *object, int32_t unusedKind)
{
    typedef struct EffectRecord {
        uint8_t pad[0x4A];
        int16_t effect;
        uint8_t tail[76 - 0x4C];
    } EffectRecord;
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_8004CD34(uint8_t *object, void *source, int32_t zero);
    extern void InitCallee_8015E370(uint8_t *object, int32_t a, int32_t b, int32_t c);
    extern void InitCallee_80066924(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_80039750(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_8008FBA4(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t zero);
    extern SfAddress InitGlobal_8011EEF8;
    extern uint8_t InitGlobal_8012C7D8;
    int32_t effect = ((EffectRecord *)(uintptr_t)InitGlobal_8011EEF8)[*(int16_t *)(object + 2)].effect;
    (void)unusedKind;
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    InitCallee_8004CD34(object, &InitGlobal_8012C7D8, 0);
    *(int16_t *)(*(SfAddress *)(object + 0x18) + 8) = 0x7FFF;
    object[0] &= 0x3F;
    if (effect == 0) {
        object[0] &= 0xFE;
    } else {
        object[0] |= 1;
    }
    *(uint8_t *)(*(SfAddress *)(object + 8) + 9) = 0x40;
    InitCallee_8015E370(object, 0x20, 0x20, 0x20);
    InitCallee_80066924(object, 0, 0, 0, 0);
    InitCallee_80039750(object, 0x800, 1);
    InitCallee_8008FBA4(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         0x666, 0x1000, 0x800, 0);
}
