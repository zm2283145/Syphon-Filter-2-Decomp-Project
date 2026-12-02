#include "sf/recovered.h"

void MenuFunction_01418(int32_t enabled)
{
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_800609A8(int32_t first, int32_t second);
    extern void MenuCallee_8002BDC0(int32_t option);
    extern uint16_t MenuGlobal_80120906;
    extern uint8_t MenuGlobal_8011F624;
    if (enabled) {
        MenuCallee_8014A1AC();
        MenuCallee_8008DF60();
        MenuCallee_800609A8(0, 0);
        MenuGlobal_80120906 &= ~1;
        MenuCallee_8002BDC0(5);
    } else if (MenuGlobal_8011F624) {
        MenuCallee_8014A1AC();
    }
}
