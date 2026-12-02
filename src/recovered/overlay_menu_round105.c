#include "sf/recovered.h"

void iInitializeOption(void)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern uint8_t MenuGlobal_8014ADA8;
    extern int32_t MenuCallee_8008CCB8(int32_t index);
    extern void MenuCallee_801438E0(uint8_t *entry, int32_t id, int32_t size, int32_t value);
    extern int32_t MenuCallee_8008CC64(void);
    extern void MenuCallee_801437B4(uint8_t *destination, uint8_t value, int32_t option);
    int32_t index = 0;
    int32_t id = -0x2A;
    int32_t offset = 0;
    MenuGlobal_8014AC44 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + 0x5F9C);
        int32_t value = MenuCallee_8008CCB8(index++);
        MenuCallee_801438E0(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_801437B4(&MenuGlobal_8014ADA8, MenuCallee_8008CC64(), 0);
}
