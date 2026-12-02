#include "sf/recovered.h"

void Menu_iExecuteQuery(void)
{
    extern int32_t MenuGlobal_8014AC40;
    extern uint32_t MenuGlobal_8014AEDC;
    extern SfAddress MenuGlobal_8014AEE0;
    extern void MenuCallee_801434C8(void);
    int32_t saved;
    uint32_t mode;
    saved = MenuGlobal_8014AC40;
    MenuCallee_801434C8();
    mode = MenuGlobal_8014AEDC;
    if (mode < 2) {
        goto low_mode;
    }
    if (mode == 2) {
        goto saved_mode;
    }
    return;
low_mode:
    {
        SfAddress callback = MenuGlobal_8014AEE0;
        if (!callback) {
            return;
        }
        ((void (*)(int32_t))(uintptr_t)callback)(1);
        return;
    }
saved_mode:
    ((void (*)(int32_t))(uintptr_t)MenuGlobal_8014AEE0)(saved);
}
