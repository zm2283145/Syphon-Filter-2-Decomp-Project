#include "sf/recovered.h"

void MenuFunction_06848(void)
{
    typedef struct MenuBytePair { uint8_t first, second; } MenuBytePair;
    extern uint8_t MenuGlobal_8014AEF8;
    extern MenuBytePair MenuTable_8014B388[];
    extern uint32_t MenuGlobal_8014AC30;
    extern uint32_t MenuGlobal_80114714;
    extern void MenuCallee_800A4450(int32_t option, int32_t extra);
    extern void MenuCallee_80142DE0(int32_t mode, int32_t count);
    int32_t value = MenuTable_8014B388[MenuGlobal_8014AEF8 - 1].second;
    int32_t option = 0;
    if (value >= 8 && value != 21) {
        option = value < 23;
    }
    MenuGlobal_80114714 = MenuGlobal_8014AC30;
    MenuCallee_800A4450(option, 0);
    MenuCallee_80142DE0(4, 10);
}
