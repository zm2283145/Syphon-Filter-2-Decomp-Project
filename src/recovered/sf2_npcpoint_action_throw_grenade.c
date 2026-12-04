#include "sf/recovered.h"

/* NPCPointActionThrowGrenade: SYPHON.MAP name (ported from the SF3 main-a match) (NPCThrowGrenade, NPCPointActionThrowGrenade; 612 bytes
 * in both games). Point action: when the NPC holds a ready grenade, has no fire delay pending and state bit 24 is
 * clear, it throws the grenade at the player position (pcPos; height from the player's model when below the
 * threshold) if it has a grenade link and is far enough (+14 >= 640): faces the action point, aims, requests CAS
 * action 116, stamps the action time, marks the player as seen and sets the next fire delay. Otherwise it switches
 * back to its stored weapon (+24) and clears the action timer. */
void NPCPointActionThrowGrenade(uint8_t *npc)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* authored name (second player info pointer) */
    extern int32_t gExeTickFar[] __asm__("gExeTick");
    extern int32_t pcPos[];
    extern uint8_t *npcFindGrenade(uint8_t *npc);
    extern int32_t NPCGetGrenadeLink(uint8_t *npc);
    extern void NPCChangeWeapon(int32_t id, int32_t weapon);
    extern void npcSetGrenadeDestination(uint8_t *grenade, int32_t *dest, int32_t flag);
    extern void NPCSetLOSFirstSeen(uint8_t *npc, int32_t flag);
    extern int32_t WeaponGetFireRate(int32_t weapon);
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int flag) __asm__("MovementGobjSetOrientationXZ");
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    uint8_t *grenade = npcFindGrenade(npc);
    int32_t dest[3];
    int32_t weapon;
    int32_t rate;

    if (grenade == 0 || !grenade[0] || state[56])
        return;
    if (BIT_ARRAY_TEST(*(uint8_t **)(npc + 16), 24))
        return;
    if (NPCGetGrenadeLink(npc) >= 0 && *(int16_t *)(ai + 14) >= 640) {
        MovementGobjSetOrientationXZ_l(npc, (int32_t *)(state + 16), 0);
        *(int32_t *)(grenade + 4) = 22;
        dest[0] = pcPos[0];
        dest[2] = pcPos[2];
        if (dest[1] < pcPos[5])
            dest[1] = *(int16_t *)(*(uint8_t **)(gPlayerInfo + 12) + 266);
        else
            dest[1] = pcPos[1];
        npcSetGrenadeDestination(grenade, dest, 0);
        CASRequestAction(*(int16_t *)(npc + 2), 116);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 28) = gExeTickFar[0];
        NPCSetLOSFirstSeen(npc, 1);
        if (npc == gPlayerInfo || npc == sf_gPlayer2Info)
            weapon = *(int32_t *)(*(uint8_t **)(npc + 32) + 204);
        else
            weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(npc + 2) * 76 + 36) & 0x3F;
        rate = WeaponGetFireRate(weapon);
        state[56] = rate + 20 + (rand() & 0x1F);
        *(int32_t *)(state + 36) &= ~0x1F0000;
        *(int32_t *)(ai + 4) &= ~0x800;
        return;
    }
    NPCChangeWeapon(*(int16_t *)(npc + 2), ai[24]);
    *(int16_t *)(state + 40) = 0;
}