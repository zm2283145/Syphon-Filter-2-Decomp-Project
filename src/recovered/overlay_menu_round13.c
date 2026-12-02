#include "sf/recovered.h"

void MenuFunction_030C8(void)
{
    extern SfAddress menuHeap_80114920;
    extern void MenuCallee_80143BA8(void *slot);
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_80114920 + 0x5F9C);
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_80143BA8(slot);
}
