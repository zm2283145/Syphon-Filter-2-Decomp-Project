#include "sf/recovered.h"

void npcSetupHooks(uint32_t index, SfAddress first, SfAddress second, SfAddress third)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    uint8_t *flags;
    extern SfAddress sf_npc_hook_first, sf_npc_hook_second, sf_npc_hook_third;
    sf_npc_hook_first = first;
    sf_npc_hook_second = second;
    sf_npc_hook_third = third;
    flags = (uint8_t *)(uintptr_t)*(const SfAddress *)(object + 28);
    *(uint32_t *)(flags + 4) |= 0x40000u;
}
