#include "sf/recovered.h"

void NPCListAdd(short *npc)
{
    extern int npcList[];
    extern char npcActiveIQ[];
    extern void NPCInitSlot(short *, int);
    int slot = -1;
    int i;
    for (i = 0; i < 5; i++) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = npc[1];
    *(char **)(*(char **)(npc + 14) + 8) = npcActiveIQ + slot * 64;
    EGSMiscMemset(*(uint32_t **)(*(char **)(npc + 14) + 8), 0, 64);
    NPCInitSlot(npc, slot);
}
