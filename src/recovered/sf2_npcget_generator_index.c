#include "sf/recovered.h"

int32_t NPCGetGeneratorIndex(int32_t npc)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray");
    extern int16_t generatorSlotID;
    extern uint8_t genData[];
    int32_t index = -1;
    if (**(uint32_t **)(gGobjArrayFar[0][npc] + 0x1c) & 4)
        index = genData[(npc - generatorSlotID) * 4];
    return index;
}
