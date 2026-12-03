#include "sf/recovered.h"

int32_t npcReturnNextEnemyNPCID(SfAddress object)
{
    uint8_t *npc = (uint8_t *)object;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0"); /* retail reaches gGobjArray with lui here */
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern unsigned char npcReturnEnemyNPCIDIndex;
    extern int npcGetActive(int, int);
    extern int npcAreYouAnEnemy(uint8_t *, uint8_t *);
    int id;
    do {
        if (npcReturnEnemyNPCIDIndex == 0) {
            id = *(short *)(gPlayerInfo[0].gobj + 2);
            if (*(int *)(*(uint8_t **)(npc + 28) + 4) & 0x80) {
                int r = npcGetActive(0, 11);
                if (r >= 0) {
                    npcReturnEnemyNPCIDIndex++;
                    id = r;
                }
            }
        } else {
            if (npcReturnEnemyNPCIDIndex == 1)
                id = npcGetActive(0, 11);
            else
                id = npcGetActive(-1, 11);
        }
        npcReturnEnemyNPCIDIndex++;
    } while (id >= 0 && !npcAreYouAnEnemy(npc, (uint8_t *)(*gGobjArrayFar)[id]));
    return id;
}
