#include "sf/recovered.h"

void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern SfAddress MenuGlobal_8011F9C4;
    extern void MenuCallee_800A40C0(void);
    extern void MenuCallee_8001285C(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014AC44 & 0x40)) {
        MenuCallee_800A40C0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + 0x1CFF4);
    first = MenuGlobal_8011F9C4;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_8001285C(first, entry);
        }
    }
}
