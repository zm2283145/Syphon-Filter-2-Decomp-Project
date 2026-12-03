#include "sf/recovered.h"

#include "sf/recovered.h"

/* NPCSetAwarenessLevel: SYPHON.MAP name. Raises an NPC to awareness 1 (suspicious: kneel) or 2 (combat: record the
 * player sighting, notify mNPCCombatModeCallback, stand up, claim aimID). Ignored while the player is invisible, when
 * the level is unchanged or the NPC is scripted; a pending path state is dropped first. Posts the awareness message
 * unless 'reason' is 4; on level 14 a combat-capable NPC's target is set to pcPos. */
void NPCSetAwarenessLevel(uint8_t *gobj, int level, int reason)
{
    typedef struct { uint32_t lo : 4; uint32_t awareness : 2; uint32_t hi : 26; } AwareWord;
    typedef struct { int v[4]; } Vec4;
    extern uint8_t npcPCInvisibleFlag;
    extern void (*mNPCCombatModeCallback)(int id);
    extern int16_t aimID;
    extern Vec4 pcPos_l __asm__("pcPos");
    extern int16_t gSysInfo;
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    extern void npcRequestKneelRelease(uint8_t *gobj);
    extern void npcRequestKneel(uint8_t *gobj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);

    if (npcPCInvisibleFlag) {
        return;
    }
    if (level == 2) {
        NPCRecordPlayerSighting(gobj);
    }
    if (level == ((AwareWord *)(npc + 12))->awareness) {
        return;
    }
    if (*(uint32_t *)(npc + 4) & 0x4000) {
        return;
    }
    if (*(uint32_t *)(npc + 4) & 0x80000) {
        if (**(uint32_t **)(gobj + 28) & 0x80) {
            *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xffe0ffff;
            if (**(int16_t **)(gobj + 20) == *(int16_t *)(*(uint8_t **)(gobj + 28) + 16)) {
                **(int16_t **)(gobj + 20) = -1;
            }
        }
        *(int16_t *)(*(uint8_t **)(gobj + 28) + 16) = -1;
        **(uint32_t **)(gobj + 28) &= 0xfffbffff;
    }
    if (level == 2) {
        if (reason != 4 && mNPCCombatModeCallback) {
            mNPCCombatModeCallback(*(int16_t *)(gobj + 2));
        }
        ((AwareWord *)(npc + 12))->awareness = 2;
        npcRequestKneelRelease(gobj);
        if (aimID < 0) {
            aimID = *(int16_t *)(gobj + 2);
        }
    } else {
        ((AwareWord *)(npc + 12))->awareness = 1;
        npcRequestKneel(gobj);
    }
    if (reason != 4) {
        SysPostMessage(1, 2, 0xffff, 0xffff, ((*(int16_t *)(gobj + 2) | (reason << 9)) & 0xffff) | 0x190000, 0, 0, 0);
    }
    if (gSysInfo == 14 && (*(uint32_t *)npc & 0x80)) {
        *(Vec4 *)*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) = pcPos_l;
    }
}

