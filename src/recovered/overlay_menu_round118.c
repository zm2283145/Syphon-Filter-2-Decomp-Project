#include "sf/recovered.h"

void iMenuStart(void)
{
    extern uint16_t MenuGlobal_80120906;
    extern SfAddress MenuGlobal_8011F668;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC34;
    extern int32_t MenuGlobal_8014AC38;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014B0D8;
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014B1B4;
    extern int32_t MenuGlobal_8014AEF4;
    extern int32_t MenuGlobal_8014AC40;
    extern uint8_t MenuGlobal_8014AEF8;
    extern SfAddress MenuGlobal_8014AEE4;
    extern void MenuCallee_80022428(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void MenuCallee_8008D7A0(int32_t value);
    int32_t minus_one;
    int32_t ten;
    SfAddress value;
    MenuGlobal_80120906 = (MenuGlobal_80120906 & ~1) | 0x80;
    MenuCallee_80022428(2, 0, 0, 0);
    MenuCallee_80022428(2, 4, 0, 0);
    MenuCallee_8008D7A0(1);
    minus_one = -1;
    value = MenuGlobal_8011F668;
    ten = 10;
    MenuGlobal_8014AC30 = minus_one;
    MenuGlobal_8014AC34 = minus_one;
    MenuGlobal_8014AC38 = minus_one;
    MenuGlobal_8014AC3C = minus_one;
    MenuGlobal_8014B0D8 = ten;
    MenuGlobal_8014B0DC = ten;
    MenuGlobal_8014B1B4 = minus_one;
    MenuGlobal_8014AEF4 = 0;
    MenuGlobal_8014AC40 = 0;
    MenuGlobal_8014AEF8 = 0;
    MenuGlobal_8014AEE4 = value;
}
