#include "sf/recovered.h"

void NPCRemoveDead(void)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern int npcGetActive(int, int);
    extern void NPCDeactivateGenerated(uint8_t *npc);
    int32_t oldest = 0;
    uint8_t *victim = 0;
    int32_t id;

    for (id = npcGetActive(0, 5); id >= 0; id = npcGetActive(-1, 5)) {
        uint8_t *npc = (uint8_t *)gGobjArray[id];
        uint8_t *ai;
        int32_t age;
        if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) != -1)
            continue;
        if (npc[38] == 17)
            continue;
        if ((*(uint8_t **)(npc + 8))[8] & 0x40)
            continue;
        if (id == **(int16_t **)(gPlayerInfo[0].gobj + 20))
            continue;
        ai = *(uint8_t **)(npc + 28);
        age = *(int16_t *)(ai + 14);
        if (*(uint32_t *)ai & 4)
            age += 100;
        if (oldest < age) {
            oldest = age;
            victim = npc;
        }
    }
    if (victim) {
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(victim + 28) + 8) + 36) &= 0xffe0ffff;
        if (**(uint32_t **)(victim + 28) & 4)
            NPCDeactivateGenerated(victim);
        else
            victim[39] |= 2;
    }
}
