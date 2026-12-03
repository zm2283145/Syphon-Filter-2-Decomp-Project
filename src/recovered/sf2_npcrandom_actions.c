#include "sf/recovered.h"

/* NPCRandomActions: SYPHON.MAP name. While the player is in the NPC's sector, counts up the NPC's idle timer and, after
 * 20 ticks, makes an unarmed civilian surrender, or after 60 ticks randomly kneels / stands up. */
void NPCRandomActions(uint8_t *npc)
{
    extern uint8_t gPlayerInfo[];
    extern int rand(void);
    extern unsigned char EGSDisplayHMDInActiveSector(void *hmd, void *frame);
    extern void NPCSurrender(uint8_t *npc);
    extern void npcRequestKneel(uint8_t *npc);
    extern void npcRequestKneelRelease(uint8_t *npc);
    uint8_t *state = *(uint8_t **)(npc + 28);
    uint8_t *ai = *(uint8_t **)(state + 8);

    if (!EGSDisplayHMDInActiveSector(**(void ***)(gPlayerInfo + 224), *(void **)(npc + 8)))
        return;
    if (!(**(uint32_t **)(npc + 20) & 0x80000))
        return;
    if (*(uint32_t *)(*(uint8_t **)(npc + 28) + 4) & 1)
        return;
    if (++ai[59] <= 20)
        return;
    if ((*(uint16_t *)(gameObjectsInfo + *(int16_t *)(npc + 2) * 76 + 36) & 0x3F) == 0 && state[19] == 0) {
        uint32_t *flags = *(uint32_t **)(npc + 28);
        if (*flags & 0x20000)
            return;
        *flags |= 0x20000;
        NPCSurrender(npc);
        return;
    }
    if (ai[59] <= 60)
        return;
    if (**(uint32_t **)(npc + 28) & 0x20000)
        return;
    if (*(uint32_t *)state & 0x100)
        return;
    if (*(uint32_t *)(ai + 36) & 0x1F0000)
        return;
    if ((rand() & 7) < 4) {
        if (*(uint8_t *)(*(uint8_t **)(npc + 16) + 12) == 2)
            npcRequestKneelRelease(npc);
        else
            npcRequestKneel(npc);
    }
    ai[59] = 0;
}