#include "sf/recovered.h"

void NPCSetLOSFirstSeen(uint8_t *npc, int seen)
{
    struct npcflags { unsigned int pad : 19; unsigned int first_seen : 1; };
    extern int gNpcAllOnRadarFlag;
    extern void NPCRadarAdd(int);
    extern void NPCRecordPlayerSighting(uint8_t *);
    extern void NPCRadarRemove(int);
    if ((*(struct npcflags **)(npc + 20))->first_seen != seen) {
        if (!gNpcAllOnRadarFlag) {
            if (seen) {
                if (*(short *)(*(uint8_t **)(npc + 24) + 8) > 0) {
                    NPCRadarAdd(*(short *)(npc + 2));
                    NPCRecordPlayerSighting(npc);
                }
            } else {
                NPCRadarRemove(*(short *)(npc + 2));
            }
        }
        (*(struct npcflags **)(npc + 20))->first_seen = seen;
    }
}
