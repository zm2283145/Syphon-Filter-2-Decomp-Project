#include "sf/recovered.h"

void MenuFunction_01634(int32_t index)
{
    extern SfAddress menuPointerTable_8014B4D8[];
    extern void MenuCallee_80143680(SfAddress value);
    MenuCallee_80143680(menuPointerTable_8014B4D8[index]);
}

void MenuFunction_01494(int32_t enabled)
{
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_800609A8(uint32_t a, uint32_t b);
    extern void MenuCallee_8002D8D0(void);
    if (enabled) {
        MenuCallee_8014A1AC();
        MenuCallee_8008DF60();
        MenuCallee_800609A8(0, 0);
        MenuCallee_8002D8D0();
    }
}

void MenuFunction_01BF4(void)
{
    extern uint32_t menuWord_8011F63C;
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_80013610(void *callback, uint32_t a, uint32_t b);
    extern void MenuCallback_8002D6D8(void);
    menuWord_8011F63C = 1;
    MenuCallee_8014A1AC();
    MenuCallee_80013610((void *)MenuCallback_8002D6D8, 1, 1);
}
