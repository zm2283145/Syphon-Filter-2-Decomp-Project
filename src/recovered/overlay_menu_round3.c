#include "sf/recovered.h"

/* The original function and storage names are not yet established. */
void MenuFunction_01BCC(void)
{
    extern uint32_t menuWord_8014AC40;
    extern void MenuCallee_80144890(uint32_t value);
    MenuCallee_80144890(menuWord_8014AC40 + 1);
}

void MenuFunction_01D20(void)
{
    extern void MenuCallee_801433C4(uint32_t value);
    extern void MenuCallee_80142F4C(uint32_t a, uint32_t b,
                                    uint32_t c, uint32_t d);
    MenuCallee_801433C4(13);
    MenuCallee_80142F4C(0, 0, 0, 0);
}

void MenuFunction_00458(void)
{
    extern void MenuCallee_8008D7A0(uint32_t mode);
    extern void MenuCallee_8008D4B8(uint32_t mode, uint32_t value);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008DF60(void);
    MenuCallee_8008D7A0(1);
    MenuCallee_8008D4B8(1, 23);
    if (MenuCallee_8008D804())
        MenuCallee_8008DF60();
}

void MenuFunction_03A6C(void)
{
    extern void MenuCallee_8008D7A0(uint32_t mode);
    extern void MenuCallee_8008D4B8(uint32_t mode, uint32_t value);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008DF60(void);
    MenuCallee_8008D7A0(0);
    MenuCallee_8008D4B8(1, 23);
    if (MenuCallee_8008D804())
        MenuCallee_8008DF60();
}
