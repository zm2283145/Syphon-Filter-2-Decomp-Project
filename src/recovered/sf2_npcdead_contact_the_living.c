#include "sf/recovered.h"

void NPCDeadContactTheLiving(uint8_t *dead)
{
    extern int npcGetActive(int start, int kind);
    extern void NPCRecordPlayerSighting(uint8_t *npc);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int level, int mode);
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    int32_t *pos;
    int id;
    uint8_t *npc;
    int32_t dist;
    int32_t v; /* one temporary: the AI record address, then the awareness level */

    if (dead[39] & 0x80)
        return;
    pos = *(int32_t **)(dead + 12);
    for (id = npcGetActive(0, 5); id >= 0; id = npcGetActive(-1, 5)) {
        npc = gGobjArray_l[id];
        if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) > 0
            && (v = *(int32_t *)(npc + 28)) != 0) {
            EGSGeometry_GetFuzzyDistancePoint2Point(*(int32_t **)(npc + 12), pos, &dist);
            if (dist < 480 && !(*(uint32_t *)(v + 12) & 0x30)) {
                NPCRecordPlayerSighting(npc);
                v = 1;
                if (*(int8_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 57))
                    v = 2;
                NPCSetAwarenessLevel(npc, v, 2);
            }
        }
    }
}
