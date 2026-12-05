#include "sf/recovered.h"

/* Bulk-sweep round 3: ranked near misses refined into exact MAIN C. */

/* Called by NPCShoot as doShootingLogic(npc, 0). Checks the NPC's weapon, AI
 * state and target, then may call npcRequestKneelRelease and stores a
 * randomised count, scaled by the weapon's ammo class, in its AI state. */
void doShootingLogic(uint8_t *gobj, int32_t arg1)
{
#define NPC_WEAPON(g) ({ int32_t w_; if ((g) == gPlayerInfo || (g) == sf_gPlayer2Info) { w_ = *(int32_t *)(*(uint8_t **)((g) + 0x20) + 0xCC); } else { w_ = *(uint16_t *)(gameObjectsInfo + *(int16_t *)((g) + 2) * 0x4C + 0x24) & 0x3F; } w_; })
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t npcPos[];
    extern int32_t gWeaponPickupAmmo[][9];
    extern void npcRequestKneelRelease(uint8_t *gobj);
    extern int rand(void);
    uint8_t *ai;
    uint8_t *target;
    uint8_t *other;
    int32_t *frame;
    int32_t kneel;
    int32_t flag;
    uint8_t *state;
    int32_t bit;
    uint32_t *bits;
    int16_t index;
    int32_t pos[3];
    int32_t dist;

    ai = *(uint8_t **)(gobj + 0x1C);
    state = *(uint8_t **)(ai + 8);
    flag = 0;
    if (**(int16_t **)(gobj + 0x14) < 0) return;
    if (((struct { uint8_t pad[0x26]; uint16_t n : 5; } *)state)->n > 0) return;
    if (*(int32_t *)(state + 0x30) != 0) return;
    if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) <= 0) return;
    if (NPC_WEAPON(gobj) == 0) return;
    if (NPC_WEAPON(gobj) == 0x16) return;
    if (NPC_WEAPON(gobj) == 0x17) return;
    if ((*(int32_t *)(ai + 0xC) & 0xF) == 1) return;
    if (*(int16_t *)(ai + 0xE) < 0x140
        && (**(int16_t **)(gobj + 0x14) == *(int16_t *)(gPlayerInfo + 2)
            || (gMultiPlayerFlag != 0 && **(int16_t **)(gobj + 0x14) == *(int16_t *)(sf_gPlayer2Info + 2)))
        && (**(int32_t **)(gobj + 0x14) & 0x20000)) {
        flag = 1;
        state[0x38] = 0;
    } else if (state[0x38] == 0) {
        if ((uint32_t)((*(int32_t *)(ai + 0xC) & 0xF) - 2) < 2) {
            flag = 1;
        } else if ((*(int32_t *)ai & 0x40) && *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) > 0) {
            if (*(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x18) + 8) > 0) {
                flag = 1;
            }
        } else {
            index = *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x42);
            if (index >= 0 && (**(int32_t **)(gobj + 0x14) & 0x80000)) {
                other = (uint8_t *)gGobjArray[index];
                if (*(int16_t *)(*(uint8_t **)(other + 0x18) + 8) > 0 && *(int32_t *)(other + 0x1C) == 0) {
                    frame = *(int32_t **)(*(uint8_t **)(other + 8) + 0xC);
                    pos[0] = frame[5];
                    pos[1] = frame[6];
                    pos[2] = frame[7];
                    pos[1] = -pos[1];
                    EGSGeometry_GetFuzzyDistancePoint2Point(npcPos, pos, &dist);
                    if (dist > 0x280) {
                        flag = 1;
                    }
                }
            }
        }
    }
    if (flag == 0) return;
    {
        int32_t ammo = gWeaponPickupAmmo[NPC_WEAPON(gobj)][1] & 7;
        kneel = 3;
        if (!ammo) {
            kneel = 1;
        }
    }
    bits = *(uint32_t **)(gobj + 0x10);
    bit = 6;
    if ((uint32_t)bits & 3) {
        bit = ((uint32_t)bits & 3) * 8 + 6;
        bits = (uint32_t *)((uint32_t)bits & ~3);
    }
    index = bit >> 5;
    bit &= 0x1F;
    {
        uint32_t m_ = 1 << bit;
        if (!(bits[index] & m_)) {
            npcRequestKneelRelease(gobj);
        }
    }
    *(uint32_t *)(state + 0x24) = (*(uint32_t *)(state + 0x24) & 0xFFE0FFFF) | ((kneel * ((rand() & 3) + 1)) << 16);
    if (NPC_WEAPON(gobj) == 0x1C) {
        *(uint32_t *)(state + 0x24) = (*(uint32_t *)(state + 0x24) & 0xFFE0FFFF) | 0x10000;
    }
#undef NPC_WEAPON
}

/* SYPHON.MAP iObjectSoundBlockLoopCallback. Starts the looping sound on the
 * live members of a sound block (all of them, or only the one nearest the
 * player) and re-queues itself every five ticks. */
void iObjectSoundBlockLoopCallback(uint8_t *block)
{
#define ALIVE(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8) > 0 || (g)[0x26] == 7 || (g)[0x26] == 0x11 || (gameObjectsInfo + *(int16_t *)((g) + 2) * 0x4C)[0x2A] == 0x1F)
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int16_t id, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);
    extern void ObjectSndGenStart(int32_t snd, int32_t arg, uint8_t *gobj);
    extern void ObjectSndGenStop(int32_t snd, uint8_t *gobj);
    extern void SysExeTickQueueTimer(void (*cb)(uint8_t *), int32_t ticks, uint8_t *arg);
    struct { int32_t v[4]; } pos;
    struct { int32_t v[4]; } player;
    int32_t dist;
    int32_t bestId;
    int32_t best;
    int32_t active;
    int32_t count;
    int32_t i;
    uint8_t *gobj;

    bestId = -1;
    if (*(int32_t *)(block + 4) == 0) return;
    best = 0x7FFFFFFF;
    player = *(typeof(player) *)*(uint8_t **)(gPlayerInfo + 0xC);
    active = 0;
    count = *(int32_t *)(block + 4);
    for (i = 0; i < count; i++) {
        gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
        ObjectIDGetPosition(((int32_t *)(block + 8))[i], pos.v);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(player.v, pos.v, &dist);
        if ((gobj[0] & 0x40) && ALIVE(gobj)) {
            if (*(int32_t *)block >= 2) {
                if (active == *(int32_t *)block) continue;
                if (!(gobj[1] & 0x7F)) {
                    ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
                }
            } else if (dist < best) {
                bestId = ((int32_t *)(block + 8))[i];
                best = dist;
            }
            if (gobj[1] & 0x7F) {
                active++;
            }
        }
        if ((gobj[1] & 0x7F) && !(gobj[0] & 0x40) && ALIVE(gobj)) {
            ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
        }
    }
    if (*(int32_t *)block == 1 && bestId != -1) {
        if (active > 0) {
            for (i = 0; i < count; i++) {
                gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
                if (*(int16_t *)(gobj + 2) != bestId && (gobj[1] & 0x7F)) {
                    ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
                }
            }
        }
        gobj = (uint8_t *)gGobjArray[bestId];
        if (!(gobj[1] & 0x7F)) {
            ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
        }
    }
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 5, block);
#undef ALIVE
}

/* SYPHON.MAP NPCActivate (called by NPCActivateImmediate). Brings an NPC
 * into the active lists, restores its weapon, collision and radar state and
 * posts the generator message. Built with --dont-force-G0. */
int32_t NPCActivate(int32_t id)
{
    extern int32_t gNpcAllOnRadarFlag;
    extern uint32_t *D_gGobjArray[] __asm__("gGobjArray");
    extern uint8_t *D_gameObjectsInfo[] __asm__("gameObjectsInfo");
#define gGobjArray (D_gGobjArray[0])
#define gameObjectsInfo (D_gameObjectsInfo[0])
    extern int16_t D_gSysInfo[] __asm__("gSysInfo");
    extern int32_t *D_generatorInfo[] __asm__("generatorInfo");
    extern int32_t pcPos[];
    extern uint32_t D_8012F630[][9] __asm__("gWeaponPickupAmmo");
    uint8_t *gobj;
    uint8_t *ai;
    uint32_t old;
    int32_t pos[3];
    int32_t dist;

    gobj = (uint8_t *)gGobjArray[id];
    ai = *(uint8_t **)(gobj + 0x1C);
    if (*(int32_t *)ai & 0x80) return 0;
    *(int32_t *)ai |= 0x80;
    if (ai[0x12] == 0xFF) {
        ai[0x12] = 0;
    }
    EGSDisplayHMDCache(*(int32_t *)(gobj + 8), 1);
    NPCListAdd(gobj);
    MovementAddGobj(gobj);
    if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) == -2) {
        CASRequestAction(id, 0x78);
        WeaponDrop(gobj, 0);
        *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) &= 0xFFC0;
    } else {
        WeaponReplace(gobj);
    }
    CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
    PlayerCASInit(gobj, (D_8012F630[*(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F][0] >> 27) & 7);
    if (*(int32_t *)ai & 1) {
        *(int32_t *)(ai + 0xC) = (*(int32_t *)(ai + 0xC) & ~0x30) | 0x20;
        NPCPutFireOnNPCShow(id);
        if (D_gSysInfo[0] == 0xF && (*(int32_t *)ai & 4)) {
            CASRequestAction(*(int16_t *)(gobj + 2), 0x5A);
        }
    }
    if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0) {
        CobjAddCollisionBoxGobj(gobj, 1, 0, 1, 1);
        *(int32_t *)ai |= 0x8000;
    }
    old = *(uint32_t *)(ai + 4) >> 17;
    *(uint32_t *)(ai + 4) &= 0xFFFDFFFF;
    {
        int32_t *frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 0xC);
        pos[0] = frame[5];
        pos[1] = frame[6];
        pos[2] = frame[7];
        pos[1] = -pos[1];
    }
    EGSGeometry_GetFuzzyDistancePoint2Point(pos, pcPos, &dist);
    old &= 1;
    if (dist < 0xA00) {
        NPCSetLOSFirstSeen(gobj, old);
    }
    *(uint32_t *)(ai + 4) &= 0xFFDFFFFF;
    if (*(int32_t *)ai & 0x100000) {
        NPCSetSurrenderFlag(id, 1);
    }
    if (*(uint32_t *)(ai + 4) & 0x100) {
        *(uint32_t *)(ai + 4) &= ~0x100;
        CASRequestAction(id, 0xB);
    }
    if (*(uint32_t *)(ai + 4) & 0x200) {
        *(uint32_t *)(ai + 4) &= ~0x200;
        CASRequestAction(id, 0xC);
    }
    (*(uint8_t **)(gobj + 8))[0x16] = 0;
    if (gNpcAllOnRadarFlag != 0) {
        NPCRadarAdd(id);
    }
    if (**(int32_t **)(gobj + 0x1C) & 4) {
        int32_t *gen = (int32_t *)(NPCGetGeneratorIndex(id) * 16 + (int32_t)D_generatorInfo[0]);
        if ((*gen & 0x7FF) > 0) {
            *gen = (*gen & ~0x7FF) | (((*gen & 0x7FF) - 1) & 0x7FF);
        }
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (((id << 6) | NPCGetGeneratorIndex(id)) & 0xFFFF) | 0x60000, 0, 0, 0);
    }
    if ((*(uint8_t **)(gobj + 0x10))[0xC] == 0x13) {
        CASRequestAction(id, 0x8D);
    }
    (*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8))[0x35] = func_8007B74C(gobj);
    if ((*(uint8_t **)(gobj + 0x10))[0xC] == 0xA) {
        CASRequestAction(id, 0x3F);
    }
    CASRequestAction(id, 6);
    return 1;
#undef gGobjArray
#undef gameObjectsInfo
}
