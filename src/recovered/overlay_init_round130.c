#include "sf/recovered.h"

int32_t AnimateLoadingScreen(uint8_t flag, void *screen)
{
    extern uint8_t InitGlobal_80168AE8;
    extern uint8_t InitGlobal_80168ED8;
    extern uint8_t InitGlobal_801692C8;
    extern int32_t InitGlobal_80114710[];
    extern uint32_t InitGlobal_801696E8[];
    extern uint8_t InitGlobal_80169718[];
    extern SfAddress InitGlobal_8011F9C4;
    extern void InitCallee_800624CC(void *screen, int32_t kind, void *a, void *b);
    extern void InitCallee_800626AC(void *screen, int32_t kind, int32_t value, void *b);
    extern void InitCallee_800A5DCC(int32_t value);
    extern void InitCallee_800128D8(SfAddress global, void *item);
    uint8_t *item;
    int32_t index;
    InitCallee_800624CC(screen, 0x15, &InitGlobal_80168AE8, &InitGlobal_80168ED8);
    InitCallee_800626AC(screen, 0x1B, 0x11, &InitGlobal_801692C8);
    if (flag != 0) return 1;
    {
        int32_t *status = InitGlobal_80114710;
        if (*status != -1) {
            InitCallee_800A5DCC(*status);
            *status = -1;
        }
    }
    {
        uint32_t *slot = InitGlobal_801696E8;
        if (*slot != 0) InitCallee_800128D8(InitGlobal_8011F9C4, slot);
    }
    item = InitGlobal_80169718;
    index = 0;
    do {
        if (*(uint32_t *)item != 0) {
            InitCallee_800128D8(InitGlobal_8011F9C4, item);
        }
        index++;
        item += 0x18;
    } while (index < 5);
    return 1;
}
