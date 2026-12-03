#include "sf/recovered.h"

void NPCStand(uint8_t *npc)
{
    extern int npcRequestKneel(uint8_t *npc);
    extern int npcRequestKneelRelease(uint8_t *npc);
    if (npcRequestKneelRelease(npc) == 0)
        *(int16_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 40) = 0;
}
