#include "sf/recovered.h"

void MenuFunction_05500(void)
{
    extern SfAddress menuPool_8011F9C4;
    extern SfAddress menuBase_80114920;
    extern uint32_t menuFlags_8014AC44;
    extern SfAddress MenuCallee_80025C3C(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80144AFC(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80114920;
    uint8_t *source = base + 0x1CF9C;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80025C3C((uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + 0x1CFC4) = first;
    second = MenuCallee_80025C3C(pool2, source2);
    flags = menuFlags_8014AC44;
    *(SfAddress *)(base + 0x1CFF0) = second;
    menuFlags_8014AC44 = flags | 0x80;
    MenuCallee_80144AFC(-1);
}
