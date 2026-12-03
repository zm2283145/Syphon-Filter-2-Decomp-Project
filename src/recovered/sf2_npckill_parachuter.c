#include "sf/recovered.h"

#include "sf/recovered.h"

/* NPCKillParachuter: SYPHON.MAP name. Kills a parachuting NPC: if it is still more than 960 units above the player
 * it screams and is flagged as falling, then it is destroyed (credited to 'killer' when given), its death actions
 * are requested, it leaves the radar and its collision box is removed. */
void NPCKillParachuter(uint8_t *gobj, uint8_t *killer)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern Vec3 pcPos;
    extern void NPCShortScream(int id, int type);
    extern void DamageDestroyImmediately(int killer, int victim);
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    extern void NPCRadarRemove(int id);
    extern void CobjRemoveCollisionBoxGobj_l(uint8_t *gobj) __asm__("CobjRemoveCollisionBoxGobj");
    uint8_t *m = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    Vec3 pos;

    pos.x = *(int *)(m + 20);
    pos.y = *(int *)(m + 24);
    pos.z = *(int *)(m + 28);
    pos.y = -pos.y;
    if (pos.y - pcPos.y > 960) {
        NPCShortScream(*(int16_t *)(gobj + 2), 2);
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) |= 0x400000;
    }
    DamageDestroyImmediately(killer ? *(int16_t *)(killer + 2) : -1, *(int16_t *)(gobj + 2));
    CASRequestAction_l(*(int16_t *)(gobj + 2), 115);
    CASRequestAction_l(*(int16_t *)(gobj + 2), 89);
    *(*(uint8_t **)(gobj + 12) + 258) = 5;
    NPCRadarRemove(*(int16_t *)(gobj + 2));
    if (**(uint32_t **)(gobj + 28) & 0x8000) {
        CobjRemoveCollisionBoxGobj_l(gobj);
        **(uint32_t **)(gobj + 28) &= ~0x8000;
    }
}

