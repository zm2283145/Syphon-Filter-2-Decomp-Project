#include "sf/recovered.h"

void NPCListDelete(SfNpcSlot *npc)
{
    extern int npcList[];
    char *info = *(char **)((char *)npc + 0x1c);
    npcList[(int)(*(unsigned int *)(info + 12) << 20) >> 28] = -1;
    *(int *)(*(char **)((char *)npc + 0x1c) + 8) = 0;
    NPCUninitSlot(npc);
}
