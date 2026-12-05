#include "sf/recovered.h"

void NPCDoDamage(uint8_t *npc)
{
    extern int16_t msggameDamageSenderID;
    extern int32_t gLevelGameObjCount;
    extern int32_t npcPos[4];
    extern uint8_t gPlayerInfo[];
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void NPCDamaged(int32_t npc, int32_t sender);
    extern void NPCRecordPlayerSighting(uint8_t *npc);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t reason);
    extern void CASRequestAction(int16_t index, int32_t action);
    extern void SysPlaySong(int32_t bank, int32_t sound, uint8_t *gobj, int32_t *position);
    uint8_t *ai;
    uint8_t *pos;
    int16_t hits;
    int32_t maxHits;

    maxHits = *(int16_t *)(*(uint8_t **)(npc + 0x18) + 6);
    ai = *(uint8_t **)(npc + 0x1c);
    if (maxHits < 100) {
        maxHits = 100;
    }
    NPCSoundGobj(3, msggameDamageSenderID, 0,
                 *(int16_t *)(*(uint8_t **)(npc + 0x18) + 8) * 64000 / maxHits + 0x280);
    hits = *(int16_t *)(*(uint8_t **)(npc + 0x18) + 8);
    if (hits > 0 && hits != -2) {
        if (msggameDamageSenderID >= 0 && msggameDamageSenderID < gLevelGameObjCount) {
            NPCDamaged(*(int16_t *)(npc + 2), msggameDamageSenderID);
        }
        pos = *(uint8_t **)(*(uint8_t **)(npc + 8) + 0xc);
        npcPos[0] = *(int32_t *)(pos + 0x14);
        npcPos[1] = *(int32_t *)(pos + 0x18);
        npcPos[2] = *(int32_t *)(pos + 0x1c);
        npcPos[1] = -npcPos[1];
        NPCRecordPlayerSighting(npc);
        NPCSetAwarenessLevel(npc, 2, 3);
        if (*(int16_t *)(*(uint8_t **)(npc + 0x18) + 0xc) != 0 && !(*(uint32_t *)ai & 1)
            && !(*(uint32_t *)(ai + 4) & 0x400)) {
            if (ai[0x13] > 0x28) {
                ai[0x13] -= 0x14;
            }
            *(uint32_t *)ai |= 0x10000;
            ai[0x17] = 0x28;
            if (ai[0x16] == 0 && (*(uint32_t *)(gPlayerInfo + 0x20c) & 0x14d2)) {
                if (!(*(uint32_t *)ai & 0x4000)) {
                    CASRequestAction(*(int16_t *)(npc + 2), 0xb);
                    *(uint32_t *)ai |= 0x4000;
                }
                ai[0x16] = 0xff;
                ai[0x17] = 0xff;
            }
        }
        SysPlaySong(2, rand() % 5 + 0x25, npc, 0);
    } else if (!(**(uint32_t **)(npc + 0x1c) & 4)) {
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(npc + 2) | 0x70000, 0, 0, 0);
    }
}