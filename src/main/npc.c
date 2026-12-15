#include "sf/recovered.h"

void npcSetupHooks(uint32_t index, SfAddress first, SfAddress second, SfAddress third)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    uint8_t *flags;
    extern SfAddress sf_npc_hook_first, sf_npc_hook_second, sf_npc_hook_third;
    sf_npc_hook_first = first;
    sf_npc_hook_second = second;
    sf_npc_hook_third = third;
    flags = (uint8_t *)(uintptr_t)*(const SfAddress *)(object + 28);
    *(uint32_t *)(flags + 4) |= 0x40000u;
}

/* npcMovementGobjSetPathEndPoints: SYPHON.MAP name (port of SF3's match). Copies the NPC path's start and end points
 * into the path-movement info (+344 of the movement data), marks it active / teleported and, when teleporting, moves the
 * NPC to the start point raised by 105. */
void npcMovementGobjSetPathEndPoints(char *npc, int from, int to, int teleport)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPoint;
    typedef struct { int32_t v[4]; } Vec4i;
    typedef struct {
        uint32_t low : 6;
        uint32_t active : 1;
        uint32_t teleported : 1;
    } PathFlags;
    extern void LevelGetPathInfo(int id, int32_t *info, PathPoint **path);
    extern void MovementGobjTeleport(char *gobj, void *position);
    extern void movementExecuteResetFunction_ByRotation(void (*reset)(char *, void *), char *gobj, int *position, int *rotation);
    Vec4i ends[2];
    int32_t info;
    PathPoint *path;
    uint8_t *pi;

    LevelGetPathInfo(*(int16_t *)(npc + 2), &info, &path);
    ends[0].v[0] = path[from].x;
    ends[0].v[1] = path[from].y;
    ends[0].v[2] = path[from].z;
    ends[1].v[0] = path[to].x;
    ends[1].v[1] = path[to].y;
    ends[1].v[2] = path[to].z;
    pi = *(uint8_t **)(*(uint8_t **)(npc + 12) + 344);
    ((PathFlags *)(pi + 64))->active = 1;
    ((PathFlags *)(pi + 64))->teleported = teleport;
    *(Vec4i *)(pi + 68) = ends[0];
    *(Vec4i *)(pi + 84) = ends[1];
    if (teleport) {
        ends[0].v[1] += 105;
        movementExecuteResetFunction_ByRotation(MovementGobjTeleport, npc, ends[0].v, 0);
    }
}

/* NPCIsSpecial: SYPHON.MAP name. Returns 1 when the object's type (+42) and subtype (+74) pair is listed in gSpecialNPCTable. */
int NPCIsSpecial(int id)
{
    extern struct { int count; short type[6]; short sub[6]; } gSpecialNPCTable;
    uint8_t *info = (uint8_t *)(id * 76 + (int)gameObjectsInfo);
    int type = info[0x2a];
    int sub = *(short *)(info + 0x4a);
    int count = gSpecialNPCTable.count;
    int i;
    for (i = 0; i < count; i++) {
        if (gSpecialNPCTable.type[i] == type && gSpecialNPCTable.sub[i] == sub)
            return 1;
    }
    return 0;
}

int NPCGetSpecialString(int index, int type)
{
    extern struct { int count; short category[6]; short subtype[6]; unsigned char type[8]; int string[6]; } gSpecialNPCTable;
    int category = gameObjectsInfo[index * 76 + 42];
    int subtype = *(short *)(gameObjectsInfo + index * 76 + 74);
    int count = gSpecialNPCTable.count;
    int i;
    for (i = 0; i < count; i++) {
        if (gSpecialNPCTable.type[i] == type && gSpecialNPCTable.category[i] == category && gSpecialNPCTable.subtype[i] == subtype)
            return gSpecialNPCTable.string[i];
    }
    return 0;
}

void NPCShortScream(int id, int pitch)
{
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0"); /* retail reaches these with lui here */
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern unsigned char npcDeathfallScreamFlag;
    uint8_t *gobj;
    uint8_t *ai;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2))
        return;
    if (gMultiPlayerFlagFar[0] && id == *(short *)(gPlayerInfo[1].gobj + 2))
        return;
    gobj = (uint8_t *)(*gGobjArrayFar)[id];
    if (npcDeathfallScreamFlag)
        return;
    if ((unsigned char)SysSoundIsXAPlaying())
        return;
    if (*(short *)(*(uint8_t **)(gobj + 24) + 14) == 89 || *(short *)(*(uint8_t **)(gobj + 24) + 14) == 18)
        return;
    *(unsigned int *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) =
        (*(unsigned int *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) & ~0x1800000) | (((pitch + 1) & 3) << 23);
    ai = *(uint8_t **)(gobj + 28);
    npcDeathfallScreamFlag = 1;
    *(unsigned int *)(ai + 4) |= 0x80000000;
}

/* NPCProcessShortScream: SYPHON.MAP name. Plays a random short scream XA clip for a burning or falling NPC (never for
 * the players): female voices use mXAFemaleFireScream, male ones the fire or death-fall table chosen by the pending
 * scream state, which is then cleared. */
void NPCProcessShortScream(int id)
{
    typedef struct { uint32_t lo : 23; uint32_t scream : 2; uint32_t hi : 7; } ScreamWord;
    extern int16_t mXAFemaleFireScream[5][2];
    extern int16_t mXAMaleFireScream[5][2];
    extern int16_t mXAMaleDeathFallScream[5][2];
    extern int8_t gCurrentDisc;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int rand(void);
    extern void SysPlayXA_l(int xa, uint8_t *gobj, int a, int b, int volume) __asm__("SysPlayXA");
    uint8_t *gobj;
    int idx;
    int scream;

    if (id == *(int16_t *)(gPlayerInfo[0] + 2)) {
        return;
    }
    if (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2)) {
        return;
    }
    idx = (id + (rand() & 2)) % 5;
    gobj = (uint8_t *)gGobjArray[id];
    scream = ((ScreamWord *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36))->scream - 1;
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
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 30)) {
        SysPlayXA_l(mXAFemaleFireScream[idx][gCurrentDisc], gobj, 1, 0, 80);
    } else if (scream == 0) {
        SysPlayXA_l(mXAMaleFireScream[idx][gCurrentDisc], gobj, 1, 0, 80);
    } else if (scream == 2) {
        SysPlayXA_l(mXAMaleDeathFallScream[idx][gCurrentDisc], gobj, 1, 0, 80);
    }
    ((ScreamWord *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36))->scream = 0;
}

int32_t npcIsPosInThisDirection(const int32_t *position,
                                const int32_t *direction,
                                const int32_t *origin)
{
    uint32_t delta[3];
    delta[0] = (uint32_t)position[0] - (uint32_t)origin[0];
    delta[1] = (uint32_t)position[1] - (uint32_t)origin[1];
    /* Retain the intermediate Y write before flattening the vector. */
    __asm__ volatile ("" : : "m"(delta[1]) : "memory");
    delta[2] = (uint32_t)position[2] - (uint32_t)origin[2];
    delta[1] = 0;
    GTEMath_VectorNormal(delta, delta);
    return (int32_t)(SF_LINEAR_PRODUCT((int32_t)delta[0], direction[0])
                     + SF_LINEAR_PRODUCT((int32_t)delta[2], direction[2]));
}

uint32_t npcAreYouACop(char *npc)
{
    int32_t offset = *(int16_t *)(npc + 2) * 76;
    uint8_t *base = gameObjectsInfo;
    uint8_t *info = (uint8_t *)((uint32_t)offset + (uint32_t)base);
    uint32_t flags;
    if (info[0x2a] == 24)
        flags = *(uint32_t *)(info + 0x28) >> 8;
    else
        flags = *(uint16_t *)(*(char **)(npc + 0x1c) + 6);
    return flags & 1;
}

int npcAreYouAnEnemy(char *npc, char *target)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern int npcAreYouACop(char *);
    int enemy = 0;
    if (target == gPlayerInfo[0].gobj || target == gPlayerInfo[1].gobj) {
        if (!npcAreYouACop(npc))
            enemy = 1;
    } else if (*(int *)(target + 28)) {
        if (npcAreYouACop(npc)) {
            if (!npcAreYouACop(target))
                enemy = 1;
        } else {
            if (npcAreYouACop(target))
                enemy = 1;
        }
    }
    return enemy;
}

/* npcGetActiveIndex is the function-static scan index (MAP entry index 408 of npcGetActive) in SYPHON.MAP (authored name). */
int npcGetActive(int start, int limit)
{
    extern int npcList[];
    extern int npcGetActiveIndex;
    int id = -1;
    int i;
    if (start >= 0)
        npcGetActiveIndex = start;
    if (limit < 0)
        return npcGetActiveIndex;
    for (i = npcGetActiveIndex; i < limit; i++) {
        id = npcList[i];
        if (id >= 0) {
            npcGetActiveIndex = i + 1;
            return id;
        }
    }
    return id;
}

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

extern uint8_t sf3_enemy_npc_iteration_cursor;
extern int32_t npcReturnNextEnemyNPCID(SfAddress object);
int32_t npcReturnFirstEnemyNPCID(SfAddress object)
{
    sf3_enemy_npc_iteration_cursor = 0;
    return npcReturnNextEnemyNPCID(object);
}

void NPCChangingTarget(int id, int target, int previous)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *ai = *(uint8_t **)(gobj + 28);
    if (ai && (*(int *)ai & 0x80) && target != previous) {
        uint8_t *state = *(uint8_t **)(ai + 8);
        if (target == (*(unsigned short *)(state + 44) & 0x7fff)) {
            if (previous < 0 || (unsigned char)(((uint8_t *)gGobjArray[previous])[38] - 1) < 2)
                *(short *)(state + 44) = previous;
        }
        ResetProbTimers(*(uint8_t **)(gobj + 20));
        **(int **)(gobj + 20) &= ~0x20000;
    }
}

/* ===== NPCPickNPCTarget (SF2 0x80077FF4) ===== */
/* NPCPickNPCTarget: chooses the target gobj id for NPC `id`. Keeps a forced target (ai+0x10) while it is alive;
 * a friendly-escort NPC (ai+4 bit 8) targets the last enemy aimed at a player; otherwise it keeps or replaces
 * its current target from the enemy list by fuzzy distance (switching to the player when the player is
 * targeting it and wins on health), falling back to the nearest living enemy. Name from the SF2 prototype
 * SYPHON.MAP by position (after NPCChangingTarget's neighbours npcReturnFirstEnemyNPCID/NPCChangingTarget). */
extern uint8_t **sfPtGobjs __asm__("gGobjArray"); extern uint8_t gMultiPlayerFlag; extern uint8_t *gPlayerInfo; extern uint8_t *gPlayer2Info; extern void sfPtFuzzyDist(int32_t a, int32_t b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); extern int32_t npcGetActive(int32_t first, int32_t kind); extern int32_t sfNextEnemy(uint8_t *gobj) __asm__("npcReturnNextEnemyNPCID"); extern int32_t sfFirstEnemy(uint8_t *gobj) __asm__("npcReturnFirstEnemyNPCID"); int32_t NPCPickNPCTarget(int32_t id)
{
#define SfPtHP(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8))
#define SfPtID(g) (*(int16_t *)((g) + 2))
    uint8_t *gobj = sfPtGobjs[id];
    uint8_t *ai = *(uint8_t **)(gobj + 0x1C);
    int32_t target = **(int16_t **)(gobj + 0x14);
    uint8_t *tgobj = 0;
    int32_t enemy;
    int32_t best;
    int32_t bestDist;
    int32_t prev;
    int32_t dist;
    int32_t d2;
    uint8_t *g;

    if (*(int32_t *)ai & 0x100000)
        return -1;
    if (SfPtHP(gPlayerInfo) <= 0)
        return target;

    if (target >= 0) {
        tgobj = sfPtGobjs[target];
        if (SfPtHP(tgobj) == -1 || SfPtHP(tgobj) == -2 || (*(int32_t **)(tgobj + 0x1C) && !(**(int32_t **)(tgobj + 0x1C) & 0x80))) {
            target = -1;
            *(int32_t *)ai &= ~0x40000;
        }
    }

    if (*(int16_t *)(ai + 0x10) >= 0) {
        int32_t forced = *(int16_t *)(ai + 0x10);
        tgobj = sfPtGobjs[forced];
        if (SfPtHP(tgobj) == -1 || SfPtHP(tgobj) == -2) {
            *(int16_t *)(ai + 0x10) = -1;
        } else if (tgobj[0x26] != 2 || (*(int32_t *)ai & 0x80)) {
            return forced;
        }
    }

    if (*(int32_t *)(ai + 4) & 8) {
        for (enemy = npcGetActive(0, 5); enemy >= 0; enemy = npcGetActive(-1, 5)) {
            g = sfPtGobjs[enemy];
            if (SfPtHP(g) != -1 && (*(int16_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26) & 0x1F) > 0) {
                int32_t pid = **(int16_t **)(g + 0x14);
                if (pid == SfPtID(gPlayerInfo) || (gMultiPlayerFlag && pid == SfPtID(gPlayer2Info))) {
                    target = enemy;
                    *(int32_t *)(ai + 4) |= 0x10;
                }
            }
        }
    } else {
        enemy = sfFirstEnemy(gobj);
        if (target >= 0) {
            uint8_t *state = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            prev = *(uint16_t *)(state + 0x2C);
            sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(tgobj + 0xC), &dist);
            if (*(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) <= 0) {
                if (*(int32_t *)ai & 0x40000) {
                    target = -1;
                    *(int32_t *)ai &= ~0x40000;
                }
                if ((int16_t)prev != -1 && ((int16_t)prev & 0x8000))
                    target = prev & 0x7FFF;
            }
            if (target >= 0) {
                if (!(*(int32_t *)ai & 0x40000)) {
                    if ((enemy == SfPtID(gPlayerInfo) || (gMultiPlayerFlag && enemy == SfPtID(gPlayer2Info)))
                        && target != SfPtID(gPlayerInfo)
                        && (!gMultiPlayerFlag || target != SfPtID(gPlayer2Info))
                        && (*(int32_t *)(ai + 4) & 0x1000)
                        && **(int16_t **)(tgobj + 0x14) != id
                        && **(int16_t **)(gPlayerInfo + 0x14) == id
                        && *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) / 2 < *(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x14) + 0x3E)) {
                        if ((uint8_t)(sfPtGobjs[target][0x26] - 1) < 2)
                            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = target;
                        target = SfPtID(gPlayerInfo);
                    } else {
                        bestDist = 0x7FFFFFFF;
                        best = -1;
                        if (enemy >= 0) do {
                            g = sfPtGobjs[enemy];
                            if (SfPtHP(g) > 0 && enemy != target) {
                                sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(g + 0xC), &d2);
                                if (d2 < bestDist) {
                                    bestDist = d2;
                                    best = enemy;
                                }
                            }
                            enemy = sfNextEnemy(gobj);
                        } while (enemy >= 0);
                        if (best >= 0) {
                            if ((int16_t)prev == (int16_t)(best | 0x8000)) {
                                sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(tgobj + 0xC), &d2);
                                if (bestDist < dist - (dist >> 3))
                                    target = best;
                            } else if ((uint8_t)(sfPtGobjs[best][0x26] - 1) < 2) {
                                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = best;
                            }
                        } else {
                            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = -1;
                        }
                    }
                }
                if (target >= 0)
                    return target;
            }
        }

        if (!(*(int32_t *)ai & 0x40000)) {
            bestDist = 0x7FFFFFFF;
            best = -1;
            if (enemy >= 0) do {
                g = sfPtGobjs[enemy];
                if (SfPtHP(g) > 0) {
                    sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(g + 0xC), &d2);
                    if (d2 < bestDist) {
                        bestDist = d2;
                        best = enemy;
                    }
                }
                enemy = sfNextEnemy(gobj);
            } while (enemy >= 0);
            if (best >= 0) {
                target = best;
                *(int32_t *)(ai + 4) &= ~0x20;
            }
        }
    }
    return target;
}
#undef SfPtHP
#undef SfPtID

void NPCDamaged(int npc, int attacker)
{
    extern void NPCChangingTarget(int, int, int);
    char *gobj;
    char *other;
    if (npc >= 0 && attacker >= 0) {
        gobj = (char *)gGobjArray[npc];
        other = (char *)gGobjArray[attacker];
        if (gobj[38] == 2 && (unsigned char)(other[38] - 1) < 2) {
            NPCChangingTarget(npc, attacker, **(short **)(gobj + 20));
            **(short **)(gobj + 20) = attacker;
            **(int **)(gobj + 28) |= 0x40000;
        }
    }
}

/* NPCSetHearSound: SYPHON.MAP name (port of SF3's match, SF2 shape). Unless a sound hold is running (+57 of the AI
 * state), records the heard sound type (bits 4..7 of +36) and flags the AI (0x200000); a type-5 sound while the player
 * carries weapon 19 or 20 is instead recorded as type 4 with a 20-tick hold. */
void NPCSetHearSound(uint8_t *npc, int sound)
{
    typedef struct { uint32_t low : 4; uint32_t heard : 4; } NpcHearBits;
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int8_t hold = *(int8_t *)(state + 57);
    int weapon;

    if (hold > 0)
        return;
    weapon = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0].gobj + 32) + 204);
    if (sound == 5 && hold == 0 && (uint32_t)(weapon - 19) < 2) {
        *(int8_t *)(state + 57) = 20;
        ((NpcHearBits *)(state + 36))->heard = 4;
        return;
    }
    ((NpcHearBits *)(state + 36))->heard = sound;
    *(uint32_t *)(ai + 4) |= 0x200000;
}

/* NPCSound: SYPHON.MAP name (SF2 0x800751E4, 720 bytes; SF3 740). Tells the active NPCs about a sound of 'type' and
 * loudness 'value' made by gobj 'id' at 'position' (NULL: the maker's frame position). NPCs whose hearing level
 * (anim word +36 bits 4-7) is not below the type ignore it when flag 0x200000 is set; type 4 is only heard from a
 * player with flag 0x100000. Loud sounds (>= 3200) and type 2 always reach the NPC; type 0 is ignored by enemies of
 * the maker; otherwise the NPC hears it when its distance (players: the NPC's own range +14, type 4 without flag
 * 0x80000: 3200) is below the loudness. The maker itself only reacts to type 3. */
void NPCSound(int32_t type, int32_t *position, int32_t value, int32_t id)
{
    extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Gobj __asm__("sf_gPlayer2Info");
    extern int32_t npcGetActive(int32_t start, int32_t kind);
    extern void NPCSetHearSound(uint8_t *gobj, int32_t type);
    extern int32_t npcAreYouAnEnemy(uint8_t *gobj, uint8_t *other);
    typedef struct { int32_t vx, vy, vz, pad; } SfSoundVec;
    SfSoundVec tmp;
    int32_t dist;
    int32_t n;
    uint8_t *gobj;
    uint8_t *ai;

    n = npcGetActive(0, 5);
    while (n >= 0) {
        if (n != id) {
        gobj = (uint8_t *)(uintptr_t)gGobjArray[n];
        ai = *(uint8_t **)(gobj + 28);
        if ((*(uint32_t *)(ai + 4) & 0x200000) &&
            !(((*(uint32_t *)(*(uint8_t **)(ai + 8) + 36) >> 4) & 0xf) < (uint32_t)type))
            goto next;
        if (type == 4) {
            if (id != *(int16_t *)(gPlayer1Gobj + 2) && !(gMultiPlayerFlag && id == *(int16_t *)(gPlayer2Gobj + 2)))
                goto next;
            if (!(**(uint32_t **)(gobj + 20) & 0x100000))
                goto next;
        }
        if (value >= 3200 || type == 2) {
            NPCSetHearSound(gobj, type);
        } else {
            if (type == 0 && npcAreYouAnEnemy(gobj, (uint8_t *)(uintptr_t)gGobjArray[id]))
                goto next;
            if ((id == *(int16_t *)(gPlayer1Gobj + 2) || (gMultiPlayerFlag && id == *(int16_t *)(gPlayer2Gobj + 2))) &&
                (type == 4 || position == 0)) {
                dist = *(int16_t *)(ai + 14);
                if (type == 4 && !(**(uint32_t **)(gobj + 20) & 0x80000))
                    dist = 3200;
            } else {
                if (position == 0) {
                    uint8_t *frame = *(uint8_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[id] + 8) + 12);

                    tmp.vx = *(int32_t *)(frame + 20);
                    tmp.vy = *(int32_t *)(frame + 24);
                    tmp.vz = *(int32_t *)(frame + 28);
                    tmp.vy = -tmp.vy;
                    position = (int32_t *)&tmp;
                }
                EGSGeometry_GetFuzzyDistancePoint2Point((const int32_t *)position, *(const int32_t **)(gobj + 12), &dist);
            }
            if (dist < value)
                NPCSetHearSound(gobj, type);
        }
        } else if (type == 3) {
            NPCSetHearSound((uint8_t *)(uintptr_t)gGobjArray[n], 3);
        }
    next:
        n = npcGetActive(-1, 5);
    }
}

void NPCSoundGobj(int sound, int id, int arg, int arg2)
{
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* second gPlayerInfo record (gPlayerInfo + 0x55C); authored name */
    extern void NPCSound(int sound, int arg, int arg2, int id);
    uint8_t *gobj;
    uint8_t *brain;

    if (id >= 0) {
        gobj = gGobjArray_l[id];
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            if (sound != 4) {
                sound = 6;
            }
        } else {
            brain = *(uint8_t **)(gobj + 28);
            if (brain == 0 || !(*(int32_t *)brain & 0x80)) {
                return;
            }
        }
        if (arg == 0) {
            arg = *(int32_t *)(gobj + 12);
        }
        NPCSound(sound, arg, arg2, id);
    }
}

void NPCRegPCSound(short id)
{
    extern struct { short *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void NPCSound(int, int, int, int);
    if (gExeTick & 7)
        return;
    if (id == gPlayerInfo[0].gobj[1] || (gMultiPlayerFlag && id == gPlayerInfo[1].gobj[1])) {
        if (*(unsigned char *)(*(char **)(gGobjArray[id] + 0x10) + 12) != 2)
            NPCSound(4, 0, 480, id);
    }
}

void NPCGenDispatch(uint16_t *msg)
{
    struct mat { int m[8]; };
    extern short generatorSlotID;
    extern uint8_t *genFar[] __asm__("generatorInfo+0");
    extern uint8_t *infoFar[] __asm__("gameObjectsInfo+0");
    extern uint8_t **gobjFar[] __asm__("gGobjArray+0");
    extern struct mat gEGSMathIdentityMatrix;
    extern void NPCDispatchInit(uint8_t *);
    extern void PlayerCASInit(uint8_t *, int);
    int id;
    uint8_t *info;
    uint8_t *g;
    uint8_t *gen;

    if (msg[0] != 2) {
        return;
    }
    id = *(int *)(msg + 4);
    if (generatorSlotID < 0) {
        generatorSlotID = id;
    }
    gen = genFar[0];
    if (!gen) {
        return;
    }
    info = (uint8_t *)(id * 76 + (int)infoFar[0]);
    *(int *)(info + 44) = 0;
    *(int *)info = **(uint8_t **)(gen + 12);
    *(struct mat *)(info + 4) = gEGSMathIdentityMatrix;
    g = gobjFar[0][id];
    NPCDispatchInit(g);
    PlayerCASInit(g, 0);
    **(int **)(g + 28) = 4;
    g[39] |= 2;
    (infoFar[0] + id * 76)[42] = 1;
}

/* sf_func_80078D5C: Resets an NPC to the start of its level path. Clears the NPC state words and
 * markers, looks up the object's path entry (clamping the start index), applies the record's
 * special flags (type 0x12 remapping to path mode 2), places the object and its frame at the
 * first path point, initialises its CAS mode from the flag table and picks its movement mode.
 * Register hints: retail holds the clamped start index in $a0, the remapped record flags in $v0
 * and the loaded record flags in $v1; the three local register-variable hints (st -> $4,
 * nf -> $2, fl -> $3) reproduce that allocation and emit no instructions. */
void sf_func_80078D5C(uint8_t *gobj)
{
    typedef struct {
        uint32_t w00;
        uint32_t w04;
        uint32_t w08;
        unsigned int path : 4;
        unsigned int mode : 2;
        unsigned int f6 : 2;
        unsigned int f8 : 4;
        unsigned int f12 : 1;
        unsigned int f13 : 1;
        int16_t h0e;
        int16_t h10;
        uint8_t b12;
        uint8_t start;
        uint8_t b14;
        uint8_t b15;
        uint8_t b16;
        uint8_t b17;
    } SfNgNpc;
    typedef struct {
        uint8_t pad00[0x18];
        int32_t x;
        int32_t y;
        int32_t z;
        uint16_t flags;
        uint8_t pad26[4];
        uint8_t type;
        uint8_t pad2b[0x1F];
        int16_t h4a;
    } SfNgRecord;
    typedef struct { int16_t x; int16_t y; int16_t z; uint16_t flags; } SfNgPath;
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfNgVec;
    extern SfNgRecord *sfNgObjects __asm__("gameObjectsInfo");
    extern SfNgPath *pathInfo;
    extern uint8_t *sfNgPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfNgPlayer2 __asm__("sf_gPlayer2Info");
    extern uint32_t D_8012F630[];
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, SfNgPath **second);
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void EGSFrameUpdateHierarchy(void *frame);
    SfNgNpc *npc;
    SfNgVec pos;
    int32_t start;
    register int32_t st __asm__("$4");
    int16_t flag;
    register int32_t nf __asm__("$2");
    SfNgPath *p;
    register uint16_t fl __asm__("$3");
    uint32_t *pp;
    uint8_t *frame;

    npc = *(SfNgNpc **)(gobj + 0x1C);
    gobj[0x26] = 2;
    npc->w00 = 0;
    npc->w04 = 0;
    npc->f8 = 15;
    npc->b12 = 255;
    npc->b14 = 255;
    npc->b15 = 255;
    npc->f6 = 0;
    npc->h0e = 2400;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &start, &pathInfo);
    if (pathInfo == 0) {
        start = 99;
    } else if (start < 0) {
        start = 2;
    } else if (start >= 99) {
        start = 98;
    }
    npc->mode = 0;
    st = start;
    npc->b16 = 0;
    npc->b17 = 0;
    npc->h10 = -1;
    npc->w08 = 0;
    npc->start = st;
    npc->f12 = 0;
    npc->f13 = 0;
    fl = sfNgObjects[*(int16_t *)(gobj + 2)].flags;
    if (fl & 0x80) {
        npc->w00 |= 1;
    } else if ((fl & 0x3F) == 0x12) {
        nf = (fl & 0xFFC0) | 4;
        sfNgObjects[*(int16_t *)(gobj + 2)].flags = nf;
        npc->mode = 2;
        npc->w04 |= 0x400;
        npc->w00 |= 0x20000;
        npc->w04 |= 0x8000000;
        npc->w04 |= 0x20000;
    }
    flag = 0;
    if (gobj == sfNgPlayer1 || gobj == sfNgPlayer2
        || (sfNgObjects[*(int16_t *)(gobj + 2)].type != 0x41 && (sfNgObjects[*(int16_t *)(gobj + 2)].flags & 0x4000)))
        flag = 1;
    if (flag)
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 6) = 1000;
    NPCUninitSlot((SfNpcSlot *)gobj);
    p = pathInfo;
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x1C) + 0xA) = 0;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    sfNgObjects[*(int16_t *)(gobj + 2)].x = pos.x;
    sfNgObjects[*(int16_t *)(gobj + 2)].y = -pos.y;
    sfNgObjects[*(int16_t *)(gobj + 2)].z = pos.z;
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    pp = (uint32_t *)&pos;
    if (*(int32_t *)(frame + 0x20) == 0) {
        *(int32_t *)(frame + 0x14) = pos.x;
        *(int32_t *)(frame + 0x18) = -pos.y;
        *(int32_t *)(frame + 0x1C) = pos.z;
    } else {
        EGSFrameSetPosition((SfFrame *)frame, 0, pp);
    }
    EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 0xC));
    npc->path = (pathInfo->flags & 0xF0) >> 4;
    *(uint8_t *)(*(uint8_t **)(gobj + 8) + 0xB) &= 0xDF;
    if (sfNgObjects[*(int16_t *)(gobj + 2)].flags >> 15)
        gobj[0x27] |= 2;
    PlayerCASInit(gobj, (D_8012F630[(sfNgObjects[*(int16_t *)(gobj + 2)].flags & 0x3F) * 9] >> 27) & 7);
    if (sfNgObjects[*(int16_t *)(gobj + 2)].type == 2) {
        npc->w04 |= 0x10000;
        npc->mode = 2;
        gobj[0x27] |= 0x10;
    } else {
        npc->w04 &= ~0x10000;
        npc->mode = (sfNgObjects[*(int16_t *)(gobj + 2)].flags >> 12) & 3;
        if (npc->mode >= 3)
            npc->mode = 2;
    }
    if (sfNgObjects[*(int16_t *)(gobj + 2)].h4a == 15) {
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
        npc->w04 |= 0x400000;
    }
    gobj[0] = 0;
    gobj[1] = 0;
    *(int32_t *)(gobj + 4) = 0;
}

void NPCSurrender(uint8_t *npc)
{
    extern void WeaponDrop(uint8_t *, int);
    extern void CASRequestAction(int, int);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    if (*(short *)(*(uint8_t **)(npc + 24) + 8) > 0 && !(*(int *)ai & 0x100000)) {
        CASRequestAction(*(short *)(npc + 2), 86);
        if (*(unsigned short *)(gameObjectsInfo + *(short *)(npc + 2) * 76 + 36) & 0x3f) {
            WeaponDrop(npc, 1);
            CASRequestAction(*(short *)(npc + 2), 38);
            *(int *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 36) &= ~0x1f0000;
        }
        *(int *)ai |= 0x100000;
    }
}

/* NPCSetSurrenderFlag: SYPHON.MAP name (port of SF3's match, SF2 shape without the health check). Sets the NPC's
 * surrender flag (0x100000 in its AI flags; surrendering first when it is active, flag 0x80), or clears it - an active
 * NPC then gets its weapon's CAS class back (gWeaponInfo[weapon & 0x3f] word +12 bits 27..29) and action 87. */
void NPCSetSurrenderFlag(int id, int surrender)
{
    typedef struct { uint16_t pad[18]; uint16_t weapon; uint8_t rest[38]; } NpcObjectInfo76;
    typedef struct { int32_t pad0[3]; uint32_t low : 27; uint32_t casClass : 3; uint32_t high : 2; uint8_t rest[20]; } WeaponInfo36;
    extern WeaponInfo36 gWeaponInfo[];
    extern void NPCSurrender(uint8_t *npc);
    extern void PlayerCASInit(uint8_t *gobj, int casClass);
    extern void CASRequestAction(int id, int action);
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    extern NpcObjectInfo76 *gameObjectsInfo_l[] __asm__("gameObjectsInfo");
    uint8_t *npc = gGobjArray_l[0][id];
    uint32_t *ai = *(uint32_t **)(npc + 28);

    if (surrender) {
        if (ai[0] & 0x80) {
            ai[0] &= ~0x100000;
            NPCSurrender(npc);
        }
        ai[0] |= 0x100000;
    } else if (ai[0] & 0x100000) {
        if (ai[0] & 0x80) {
            PlayerCASInit(npc, gWeaponInfo[gameObjectsInfo_l[0][*(int16_t *)(npc + 2)].weapon & 0x3f].casClass);
            CASRequestAction(*(int16_t *)(npc + 2), 87);
        }
        ai[0] &= ~0x100000;
    }
}

/* NPCPutFireOnNPCShow: SYPHON.MAP name. Sets a gobj on fire: two fire emitters at its 'bone' joints (players and
 * combat-capable NPCs only) with a scream each; a combat-capable NPC is then marked burning and either starts its
 * burn-death action (alive, not the taser target, flag 1 set) or gets a random 20-35 tick burn timer. */
void NPCPutFireOnNPCShow(int id)
{
    typedef struct { int x; int y; int z; } Vec3;
    typedef struct { uint32_t lo : 16; uint32_t b16 : 1; uint32_t b17 : 1; uint32_t mid : 5; uint32_t burning : 1; uint32_t hi : 8; } NpcFlags;
    extern uint8_t bone[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t gTaserGobjID;
    extern int32_t rand(void);
    extern void ParticleNPCFireShow(int16_t id, Vec3 *pos, int size);
    extern void NPCShortScream(int id, int type);
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    uint8_t *m;
    Vec3 pos;
    int i;

    if (id == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2)) ||
        (*(uint32_t *)npc & 0x80)) {
        for (i = 0; i < 2; i++) {
            m = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 24))[bone[i << (id & 1)]];
            pos.x = *(int *)(m + 20);
            pos.y = *(int *)(m + 24);
            pos.z = *(int *)(m + 28);
            pos.y = -pos.y;
            ParticleNPCFireShow(id | (i << 12), &pos, 512);
            NPCShortScream(id, 0);
        }
        if (npc && (*(uint32_t *)npc & 0x80)) {
            *(uint32_t *)npc |= 2;
            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 46) = -1;
            *(*(uint8_t **)(gobj + 8) + 10) |= 1;
            if (id != gTaserGobjID && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (*(uint32_t *)npc & 1)) {
                ((NpcFlags *)npc)->burning = 1;
                ((NpcFlags *)npc)->b17 = 0;
                ((NpcFlags *)npc)->b16 = 0;
                *(int *)(gobj + 4) = 0;
                CASRequestAction_l(id, 80);
            } else {
                *(int *)(gobj + 4) = (rand() & 15) + 20;
            }
        }
    }
}

void NPCPutFireOnNPCHide(int id)
{
    extern void ParticleNPCFireHide(int);
    SfAddress gobj = gGobjArray[id];
    unsigned int *info;
    int i;
    for (i = 0; i < 2; i++)
        ParticleNPCFireHide((short)(id | (i << 12)));
    info = *(unsigned int **)(gobj + 0x1c);
    if (info) {
        info[0] &= ~2;
        *(unsigned char *)(*(char **)(gobj + 8) + 10) &= ~1;
    }
}

/* NPCPutFireOnNPCMove: fresh C from the SF2 disassembly (SF1 NPCPutFireOnNPCMove used only as a
 * reference). The no-NPC loop's bone frame is held in its own block-scoped pointer, which gives
 * retail's register choice; no inline asm or register hints. */
void NPCPutFireOnNPCMove(int32_t id)
{
    typedef struct SfPfFrame { uint8_t pad00[20]; int32_t x; int32_t y; int32_t z; } SfPfFrame;
    typedef struct SfPfAnim { uint8_t pad00[24]; SfPfFrame **frames; } SfPfAnim;
    typedef struct SfPfHealth { uint8_t pad00[8]; int16_t health; int16_t shooter; } SfPfHealth;
    typedef struct SfPfTimer { uint8_t pad00[42]; int16_t timer; } SfPfTimer;
    typedef struct SfPfNpc { uint32_t flags; uint8_t pad04[4]; SfPfTimer *timer; uint8_t pad0c[2]; int16_t heat; } SfPfNpc;
    typedef struct SfPfWeapon { uint8_t pad00[204]; int32_t kind; } SfPfWeapon;
    typedef struct SfPfGobj {
        uint8_t pad00[2]; int16_t id; int32_t burn; SfPfAnim *anim; uint8_t pad0c[12];
        SfPfHealth *health; SfPfNpc *npc; SfPfWeapon *weapon;
    } SfPfGobj;
    typedef struct SfPfPos { int32_t x; int32_t y; int32_t z; } SfPfPos;
    extern SfPfGobj **sfPf_gGobjArray __asm__("gGobjArray");
    extern uint8_t sfPf_bone[] __asm__("bone");
    extern uint8_t sfPf_gPlayerOnFireFlag __asm__("D_8011F68C");
    extern uint8_t sfPf_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int16_t sfPf_gTaserGobjID __asm__("gTaserGobjID");
    extern SfPfGobj *sfPf_gPlayer __asm__("gPlayerInfo");
    extern SfPfGobj *sfPf_gPlayer2 __asm__("sf_gPlayer2Info");
    extern void sfPf_NPCPutFireOnNPCShow(int32_t id) __asm__("NPCPutFireOnNPCShow");
    extern int32_t sfPf_ParticleIsNPCOnFire(int16_t id) __asm__("ParticleIsNPCOnFire");
    extern void sfPf_SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern int32_t sfPf_ParticleNPCFireMove(int16_t id, SfPfPos *pos, int32_t size) __asm__("ParticleNPCFireMove");
    extern void sfPf_ParticleNPCFireFade(int16_t id) __asm__("ParticleNPCFireFade");
    extern void sfPf_ParticleFireSetTime(int16_t id, int32_t a, int32_t b, int32_t c) __asm__("ParticleFireSetTime");
    extern void sfPf_DamageGOBJ(int32_t a, int32_t b, int16_t id, int32_t amount, int32_t type) __asm__("DamageGOBJ");
    SfPfGobj *gobj = sfPf_gGobjArray[id];
    SfPfFrame *frame;
    SfPfPos pos;
    int32_t done;
    int32_t i;
    int32_t shooter;
    int16_t pid;

    if (gobj->npc != 0) {
        if (!(gobj->npc->flags & 0x80)) {
            return;
        }
        if (!(gobj->npc->flags & 2)) {
            sfPf_NPCPutFireOnNPCShow(id);
        }
        if (!sfPf_gPlayerOnFireFlag && sfPf_ParticleIsNPCOnFire(id) && gobj->npc->heat < 128) {
            sfPf_SysPostMessage(12, 4, 666, sfPf_gPlayer->id, 0, 0, 0, 0);
        }
        if (gobj->health->health != -1 && (gobj->npc->flags & 0x80)) {
            gobj->npc->timer->timer = 100;
        }
        for (i = 0; i < 2; i++) {
            frame = gobj->anim->frames[sfPf_bone[i << (id & 1)]];
            pos.x = frame->x;
            pos.y = frame->y;
            pos.z = frame->z;
            pos.y = -pos.y;
            done = sfPf_ParticleNPCFireMove(id | (i << 12), &pos, 0);
            if (gobj->health->health == -1 ||
                ((id == sfPf_gPlayer->id || (sfPf_gMultiPlayerFlag && id == sfPf_gPlayer2->id)) && sfPf_gPlayerOnFireFlag == 2)) {
                sfPf_ParticleNPCFireFade(id | (i << 12));
            }
        }
        if (done) {
            gobj->npc->flags &= ~1;
        }
        if (gobj->burn != 0 && --gobj->burn == 0) {
            if (id == sfPf_gTaserGobjID) {
                sfPf_ParticleFireSetTime(id | 0x4000, 0, 0xFF, 0);
                sfPf_ParticleFireSetTime(id | 0x5000, 0, 0xFF, 0);
            } else {
                shooter = gobj->health->shooter;
                if (!((shooter == sfPf_gPlayer->id || (sfPf_gMultiPlayerFlag && shooter == sfPf_gPlayer2->id)) &&
                      sfPf_gGobjArray[shooter]->weapon->kind == 0x12)) {
                    shooter = -1;
                }
                sfPf_DamageGOBJ(shooter, shooter, id, 0x7FFF, 0x4D);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            SfPfFrame *f2 = gobj->anim->frames[sfPf_bone[i << (id & 1)]];
            pos.x = f2->x;
            pos.y = f2->y;
            pos.z = f2->z;
            pos.y = -pos.y;
            pid = id | (i << 12);
            sfPf_ParticleNPCFireMove(pid, &pos, 0);
            if (sfPf_gPlayerOnFireFlag == 2) {
                sfPf_ParticleNPCFireFade(pid);
            }
        }
    }
}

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

int npcGetThreatFromPC(short *npc)
{
    extern struct { char *gobj; char pad[0x200]; int stealth; } gPlayerInfo[];
    int flags = *(int *)(*(char **)(npc + 10) + 232);
    int threat = 0;
    short *pc;
    if (flags & 0x8000)
        threat = 4096;
    else if (flags & 0x4000)
        threat = 2744;
    else if (gPlayerInfo[0].stealth && (*(unsigned char *)(*(char **)(npc + 4) + 8) & 0x40))
        threat = 1;
    pc = *(short **)(gPlayerInfo[0].gobj + 20);
    if (pc[0] == npc[1]) {
        int t = *(int *)(pc + 116) & 0xffff3fff;
        if (threat < t)
            threat = t;
    }
    return threat;
}

int npcRequestKneel(uint8_t *obj)
{
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    extern uint8_t npcGrenadeLandedCheck;
    extern void CASRequestAction(int, int);
    uint8_t *bits = *(uint8_t **)(obj + 16);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    int result = 0;

    if (!iBitArrayTest(8, (uint32_t *)bits) && npc[22] == 0
        && (*(int *)(*(uint8_t **)(npc + 8) + 36) & 0x1f0000) == 0
        && bits[12] != 2 && npc[19] >= 11 && !npcGrenadeLandedCheck
        && !(*(int *)npc & 0x4000) && **(short **)(obj + 20) >= 0) {
        CASRequestAction(*(short *)(obj + 2), 11);
        result = 1;
        npc[22] = 100;
        *(int *)npc |= 0x4000;
    }
    return result;
}

int npcRequestKneelRelease(short *npc)
{
    extern void CASRequestAction(int, int);
    unsigned char *info = *(unsigned char **)(npc + 14);
    int result = 0;
    if (*(unsigned char *)(*(char **)(npc + 8) + 12) == 2 && info[0x16] == 0
        && !(*(unsigned int *)(*(char **)(info + 8) + 0x24) & 0x1f0000)
        && !(*(unsigned int *)info & 0x4000)) {
        CASRequestAction(npc[1], 12);
        result = 1;
        info[0x16] = 100;
        *(unsigned int *)info |= 0x4000;
    }
    return result;
}

int npcGetGrenadeDestination(unsigned char *npc, int *pos)
{
    extern struct grenade_dest { int x, y, z; int time; } npcGrenadeDestinationPos[];
    struct grenade_dest *dest = &npcGrenadeDestinationPos[npc[0x25]];
    pos[0] = dest->x;
    pos[1] = dest->y;
    pos[2] = dest->z;
    return dest->time;
}

void npcSetGrenadeDestination(unsigned char *npc, int *pos, int time)
{
    extern struct grenade_dest { int x, y, z; int time; } npcGrenadeDestinationPos[];
    struct grenade_dest *dest = &npcGrenadeDestinationPos[npc[0x25]];
    dest->x = pos[0];
    dest->y = pos[1];
    dest->z = pos[2];
    dest->time = time;
}

void NPCGrenadeLanded(uint8_t *grenade, int index)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0"); /* retail reaches gGobjArray with lui here */
    extern unsigned char npcGrenadeLandedCheck;
    extern int npcGetActive(int, int);
    extern void npcRequestKneelRelease(uint8_t *);
    uint8_t *pos;
    uint8_t *gobj;
    int id;
    int dist;
    if (npcGrenadeLandedCheck & (index + 1))
        return;
    pos = *(uint8_t **)(grenade + 12);
    id = npcGetActive(0, 5);
    while (id >= 0) {
        gobj = (uint8_t *)(*gGobjArrayFar)[id];
        if (*(short *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (*(int *)(*(uint8_t **)(gobj + 28) + 12) & 0x30)) {
            EGSGeometry_GetFuzzyDistancePoint2Point(*(const int32_t **)(gobj + 12), (const int32_t *)pos, (int32_t *)&dist);
            if (dist < 2560) {
                **(unsigned int **)(gobj + 28) = (**(unsigned int **)(gobj + 28) | 0x80000) & ~0x10000;
                npcRequestKneelRelease(gobj);
            }
        }
        id = npcGetActive(-1, 5);
    }
    npcGrenadeLandedCheck |= index + 1;
}

void npcChangePathData(int32_t index, uint32_t data)
{
    extern struct SfGameObjectInfo76 {
        uint8_t unknown_00[0x2c];
        uint32_t path_data;
        uint8_t unknown_30[0x1c];
    } *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    extern uint32_t pathInfo;
    pathInfo = data;
    gameObjectsInfoFar[0][index].path_data = data;
}

int npcFindPathPointLink(struct SfNpcPathPoint12 { short unknown_00[3]; unsigned short flags; signed char links[3]; signed char unknown_0b; } *points, int index, unsigned int mask, unsigned int want)
{
    int found = -1;
    int i;
    for (i = 0; i < 3; i++) {
        int link = *(signed char *)((unsigned int)i + (unsigned int)points[index].links);
        if (link >= 0 && ((1 << ((points[link].flags & 0xf00) >> 8)) & mask) == want) {
            found = link;
            break;
        }
    }
    return found;
}

int NPCPickRandomPoint(uint8_t *points, int current, int previous)
{
    struct point { short a, b, c; unsigned short flags; signed char links[3]; char pad; };
    extern int rand(void);
    int result = current;
    int start = rand() & 3;
    int i;
    for (i = 0; i < 3; i++) {
        int k = start + i;
        int next;
        int type;
        if (k >= 3)
            k -= 3;
        next = k[((struct point *)points)[current].links];
        type = (((struct point *)points)[next].flags & 0xf00) >> 8;
        if (next >= 0 && next != current && next != previous && type != 1 && type != 7) {
            result = next;
            break;
        }
    }
    return result;
}

/* ===== NPCPointIQ (SF2 0x8007A240) ===== */
/* NPCPointIQ: SYPHON.MAP name. Picks the NPC's next path point by ranking each linked point, and its
 * own links, against the goal range. */
int32_t NPCPointIQ(uint8_t *obj, uint8_t *path)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfNpqVec;
    typedef struct { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad; } SfNpqPoint;
    typedef struct {
        uint32_t flags;
        uint8_t pad4[4];
        uint8_t *ai;
        uint8_t pad0c[2];
        int16_t dist;
        uint8_t pad10[2];
        uint8_t cur;
        uint8_t name;
        uint8_t pad14;
        uint8_t follow;
    } SfNpqNpc;
    extern SfNpqVec sfNpqPc __asm__("pcPos");
    extern SfNpqVec sfNpqNpc __asm__("npcPos");
    extern uint8_t *gPlayerInfo;
    extern uint8_t npcGrenadeLandedCheck;
    extern uint8_t *D_8012A58C;
    extern uint8_t *gNPCGrenadeGobj;
    extern int32_t sfNpqDist(SfNpqVec *a, SfNpqVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfNpqNormal(SfNpqVec *in, SfNpqVec *out) __asm__("GTEMath_VectorNormal");
    extern int32_t sfNpqInDir(SfNpqVec *pos, SfNpqVec *dir, SfNpqVec *target) __asm__("npcIsPosInThisDirection");
    extern int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous);
#define SF_NPQ_PATH ((SfNpqPoint *)path)
    SfNpqVec pt;
    SfNpqVec mid;
    int32_t da;
    int32_t db;
    int32_t dist;
    int32_t best;
    int32_t d2;
    SfNpqNpc *npc = *(SfNpqNpc **)(obj + 28);
    uint8_t *ai = npc->ai;
    SfNpqVec *goal = (SfNpqVec *)ai;
    int32_t range = 0;
    int32_t skip = -1;
    int32_t next;
    int32_t cur;
    uint32_t kind;
    int32_t i;
    int32_t j;
    int32_t link;
    int32_t link2;
    uint8_t name;
    uint8_t ck;

    if (npc->flags & 0x20000000) {
        if (npc->follow != 0xFF) {
            mid.vx = SF_NPQ_PATH[npc->follow].x;
            mid.vy = SF_NPQ_PATH[npc->follow].y;
            mid.vz = SF_NPQ_PATH[npc->follow].z;
            sfNpqDist(&mid, &sfNpqPc, &da);
            sfNpqDist(&mid, &sfNpqNpc, &db);
            if (npc->dist > 0xA00) {
                goal = &sfNpqPc;
            } else if (da < db || npc->dist < 0x280) {
                goal = &mid;
            } else {
                goal = &sfNpqNpc;
            }
        } else {
            uint8_t *p = *(uint8_t **)(gPlayerInfo + 12);

            mid.vx = sfNpqPc.vx + *(int32_t *)(p + 0x10);
            mid.vy = sfNpqPc.vy;
            mid.vz = sfNpqPc.vz + *(int32_t *)(p + 0x18);
            goal = &mid;
        }
        range = 0xA0;
    } else if (npc->flags & 0x10000000) {
        mid.vx = SF_NPQ_PATH[npc->follow].x;
        mid.vy = SF_NPQ_PATH[npc->follow].y;
        mid.vz = SF_NPQ_PATH[npc->follow].z;
        goal = &mid;
        range = 1;
    } else {
        ck = npcGrenadeLandedCheck;
        if (ck) {
            if (ck & 1) {
                sfNpqDist(*(SfNpqVec **)(D_8012A58C + 12), &sfNpqNpc, &dist);
                if (dist < 0xA00) {
                    goal = *(SfNpqVec **)(D_8012A58C + 12);
                    range = 0x780;
                }
            } else if (ck & 2) {
                sfNpqDist(*(SfNpqVec **)(gNPCGrenadeGobj + 12), &sfNpqNpc, &dist);
                if (dist < 0x500) {
                    goal = *(SfNpqVec **)(gNPCGrenadeGobj + 12);
                    range = 0x3C0;
                }
            }
        }
        mid.vx = (goal->vx + sfNpqPc.vx) >> 1;
        mid.vy = goal->vy;
        mid.vz = (goal->vz + sfNpqPc.vz) >> 1;
        goal = &mid;
    }
    if (range == 0) {
        name = npc->name;
        range = 32000;
        if (name >= 10) {
            range = (100 - name) << 5;
        }
    }
    next = npc->cur;
    pt.vx = SF_NPQ_PATH[next].x;
    pt.vy = SF_NPQ_PATH[next].y;
    pt.vz = SF_NPQ_PATH[next].z;
    sfNpqDist(&pt, goal, &best);
    best = abs(best - range);
    cur = next;
    if (((SF_NPQ_PATH[next].flags & 0xF00) >> 8) == 7 && !(npc->flags & 1)) {
        skip = 7;
    }
    for (i = 0; i < 3; i++) {
        link = *(SF_NPQ_PATH[cur].links + i);
        kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
        if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
            pt.vx = SF_NPQ_PATH[link].x;
            pt.vy = SF_NPQ_PATH[link].y;
            pt.vz = SF_NPQ_PATH[link].z;
            sfNpqDist(&pt, goal, &dist);
            dist = abs(dist - range);
            for (j = 0; j < 3; j++) {
                link2 = *(SF_NPQ_PATH[link].links + j);
                if (link2 >= 0 && link2 != cur && link2 != link && link2 != 1 && link2 != skip) {
                    pt.vx = SF_NPQ_PATH[link2].x;
                    pt.vy = SF_NPQ_PATH[link2].y;
                    pt.vz = SF_NPQ_PATH[link2].z;
                    sfNpqDist(&pt, goal, &d2);
                    d2 = abs(d2 - range);
                    if (d2 < dist) {
                        dist = d2;
                    }
                }
            }
            if (dist < best) {
                next = link;
                best = dist;
                npc->flags &= ~0x1000;
            }
        }
    }
    if (npc->flags & 0x20000000) {
        if (next != cur) {
            pt.vx = SF_NPQ_PATH[next].x - sfNpqNpc.vx;
            pt.vy = SF_NPQ_PATH[next].y - sfNpqNpc.vy;
            pt.vz = SF_NPQ_PATH[next].z - sfNpqNpc.vz;
            sfNpqNormal(&pt, &pt);
            if (sfNpqInDir(&sfNpqNpc, &pt, &sfNpqPc) >= 0) {
                next = cur;
            }
        }
    } else if (next == cur || next == ai[0x3C]) {
        if ((*(uint32_t *)&npc->pad0c & 0x30) == 0x10 || (npc->flags & 1)
            || ((*(int16_t **)(obj + 20))[0] >= 0 && !(**(uint32_t **)(obj + 20) & 0x20000) && ai[0x3B] >= 41)) {
            next = NPCPickRandomPoint(path, cur, -1);
            if (next != cur) {
                npc->flags |= 0x1000;
            }
        } else if ((*(uint32_t *)&npc->pad0c & 0x30) == 0x20 && range <= 0x3C0
                   && !(**(uint32_t **)(obj + 20) & 0x20000)) {
            SfNpqVec away;
            SfNpqVec to;

            away.vx = goal->vx - sfNpqNpc.vx;
            away.vy = goal->vy - sfNpqNpc.vy;
            away.vz = goal->vz - sfNpqNpc.vz;
            for (i = 0; i < 3; i++) {
                link = *(SF_NPQ_PATH[cur].links + i);
                kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
                if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
                    pt.vx = SF_NPQ_PATH[link].x;
                    pt.vy = SF_NPQ_PATH[link].y;
                    pt.vz = SF_NPQ_PATH[link].z;
                    to.vx = goal->vx - pt.vx;
                    to.vy = goal->vy - pt.vy;
                    to.vz = goal->vz - pt.vz;
                    if (to.vx * away.vx + to.vz * away.vz < 0) {
                        next = link;
                        npc->flags |= 0x1000;
                        break;
                    }
                }
            }
        }
    }
    return next;
#undef SF_NPQ_PATH
}
#undef SF_NPQ_PATH

/* NPCPickNextPoint: SYPHON.MAP name (ported from the SF3 main-a match) (528 bytes in both games). Chooses the NPC's next path point
 * after 'cur' (12-byte path points: +6 flags - low nibble type, bits 8-11 kind - and +8 next link): forced links
 * (AI flag 0x08000000) follow the link; plain patrols follow it unless the next point is kind 1 or a kind-7 point
 * after another kind-7; otherwise the point IQ picks, or - for wandering NPCs (0x02000000 without 0x10000000) - a
 * random point, after a type-8 point turning low-threat NPCs (threat below bossSafeThreshold - 409) loose
 * (AI flag 0x20000, movement bits cleared). Records the new point (previous one at state +60) and returns 1 when the
 * point changes. */
int32_t NPCPickNextPoint(uint8_t *npc, uint8_t *path, int32_t cur)
{
    extern int16_t bossSafeThreshold;
    extern int32_t NPCPointIQ(uint8_t *npc, uint8_t *path);
    extern int32_t npcGetThreatFromPC(uint8_t *npc);
    extern int32_t NPCPickRandomPoint(uint8_t *path, int32_t cur, int32_t prev);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    int32_t next = -1;
    int32_t n;
    uint32_t kind;

    if (*(uint32_t *)ai & 0x08000000) {
        next = *(int8_t *)(path + cur * 12 + 8);
    } else if (!(*(uint32_t *)(ai + 12) & 0x30) && !(*(uint32_t *)ai & 0x10000000)) {
        n = *(int8_t *)(path + cur * 12 + 8);
        kind = (*(uint16_t *)(path + n * 12 + 6) & 0xF00) >> 8;
        if (n >= 0 && kind != 1 && !(kind == 7 && ((*(uint16_t *)(path + cur * 12 + 6) & 0xF00) >> 8) == kind))
            next = n;
    } else if ((*(uint32_t *)ai & 0x12000000) != 0x02000000) {
        next = NPCPointIQ(npc, path);
    } else if ((*(uint16_t *)(path + cur * 12 + 6) & 0xF) == 8 && npcGetThreatFromPC(npc) < bossSafeThreshold - 409) {
        **(uint32_t **)(npc + 28) |= 0x20000;
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 36) &= 0xFFE0FFFF;
        next = NPCPickRandomPoint(path, cur, -1);
    } else {
        next = NPCPickRandomPoint(path, cur, *(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 60));
    }
    if (next < 0)
        return 0;
    if (ai[18] == next)
        return 0;
    *(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 60) = ai[18];
    ai[18] = next;
    ai[20] = 255;
    return 1;
}

void NPCRethinkNextPoint(char *npc)
{
    extern int NPCPointIQ(char *);
    unsigned char *info = *(unsigned char **)(npc + 0x1c);
    unsigned int flags = *(unsigned int *)info;
    unsigned char *state = *(unsigned char **)(info + 8);
    unsigned char point;
    if (flags & 0x100)
        return;
    if (!(flags & 0x200)) {
        if (NPCPointIQ(npc) == state[0x3c]) {
            point = info[0x12];
            info[0x12] = state[0x3c];
            state[0x3c] = point;
            info[0x14] = 255;
            *(int *)(state + 0x10) = -*(int *)(state + 0x10);
            *(int *)(state + 0x18) = -*(int *)(state + 0x18);
        }
    } else {
        *(unsigned int *)(state + 0x24) &= ~0x1f00;
    }
}

void NPCRecordPlayerSighting(uint8_t *npc)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern SfOffset4 pcPos;
    uint32_t *ai = *(uint32_t **)(npc + 28);
    int32_t id;

    if (!ai)
        return;
    if (!(ai[0] & 0x80))
        return;
    if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) <= 0)
        return;
    if (ai[1] & 0x1000000)
        return;
    id = **(int16_t **)(npc + 20);
    if (id < 0 || id == *(int16_t *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(int16_t *)(gPlayerInfo[1].gobj + 2))) {
        **(SfOffset4 **)(*(uint8_t **)(npc + 28) + 8) = pcPos;
    } else {
        SfFrame *frame = *(SfFrame **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        int32_t *sighting = *(int32_t **)(*(uint8_t **)(npc + 28) + 8);
        sighting[0] = frame->x_14;
        sighting[1] = frame->y_18;
        sighting[2] = frame->z_1c;
        sighting[1] = -sighting[1];
    }
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 42) = 100;
}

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

void npcSetLevelAlert(void)
{
    extern int npcGetActive(int, int);
    extern void NPCSetAwarenessLevel(SfAddress, int, int);
    extern char *gLevData2;
    int i;
    for (i = npcGetActive(0, 5); i >= 0; i = npcGetActive(-1, 5)) {
        SfAddress gobj = gGobjArray[i];
        char *npc = *(char **)(gobj + 0x1c);
        if (npc && !(*(int *)(npc + 12) & 0x30))
            NPCSetAwarenessLevel(gobj, 2, 4);
    }
    gLevData2[0x2c] = 1;
}

int NPCGetVisibilityDistance(int combat)
{
    extern int ObjectNightVisionGetState(void);
    extern short gSysInfo[];
    extern int npcCluelessVisibilityOverride;
    extern int npcCombatVisibilityOverride;
    extern int npcVisibilityDistance;
    int d, x;
    if (ObjectNightVisionGetState() && gSysInfo[0] != 8) {
        d = 480;
    } else if (!combat) {
        if (npcCluelessVisibilityOverride > 0) {
            d = npcCluelessVisibilityOverride;
        } else {
            x = (((npcVisibilityDistance - 160) * 6) >> 4) + 160;
            d = npcVisibilityDistance - x;
        }
        if (d > 2560)
            d = 2560;
    } else {
        if (npcCombatVisibilityOverride > 0)
            d = npcCombatVisibilityOverride;
        else
            d = npcVisibilityDistance - 160;
    }
    return d;
}

/* NPCViewConeCheck: Checks whether a target is within the NPC visibility distance and view cone, and records player sightings. */
int32_t NPCViewConeCheck(uint8_t *obj, int32_t id)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVcVec;
    typedef struct { int32_t vx, vy, vz, flag; } SfVcLos;
    typedef struct { uint8_t pad_00[4]; uint32_t flags; int32_t *seen; uint32_t w12; } SfVcNpc;
    typedef struct { uint8_t pad_00[12]; int16_t *frame; uint8_t pad_10[8]; int16_t **frames; } SfVcAnim;
    extern int32_t npcVisibilityDistance;
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_l[] __asm__("gPlayer2Info");
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    extern SfVcVec pcPos_l[] __asm__("pcPos");
    extern SfVcVec npcPos_l[] __asm__("npcPos");
    extern SfVcLos mLosOverride_l[] __asm__("mLosOverride");
    extern int32_t NPCGetVisibilityDistance(int32_t awareness);
    extern void GTEMath_VectorNormal_l(SfVcVec *in, SfVcVec *out) __asm__("GTEMath_VectorNormal");
    extern int32_t TargetViewConeCheck_l(int32_t id, SfVcVec *origin, SfVcVec *dir, int32_t range, int32_t cone, SfVcVec *eye) __asm__("TargetViewConeCheck");
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
#define SF_VC_PLAYER(i) ((i) == *(int16_t *)(gPlayerInfo_l[0] + 2) || (gMultiPlayerFlag_l[0] && (i) == *(int16_t *)(gPlayer2Info_l[0] + 2)))
#define SF_VC_TARGET (**(int16_t **)(obj + 20))
#define SF_VC_DIST (*(int16_t *)((uint8_t *)npc + 14))
    int32_t seen = 0;
    SfVcVec *eye = pcPos_l;
    SfVcNpc *npc = *(SfVcNpc **)(obj + 28);
    int32_t aw;
    int32_t range;
    int32_t cone;
    uint32_t p;
    int32_t bit;
    int32_t mask;
    int32_t idx;
    int32_t s;
    int32_t *m;
    int16_t *f;
    int16_t *g;
    SfVcVec dir;
    SfVcVec tpos;

    if (SF_VC_DIST < npcVisibilityDistance - 160 || !SF_VC_PLAYER(id)) {
        aw = npc->w12 >> 4;
        aw &= 3;
        if (id != SF_VC_TARGET)
            aw = 0;
        range = NPCGetVisibilityDistance(aw);
        if (aw == 0) {
            cone = 682;
            if (id >= 0 && SF_VC_PLAYER(id)) {
                p = *(uint32_t *)(obj + 16);
                bit = 1;
                mask = 1;
                if (p & 3) {
                    bit = (p & 3) * 8 + 1;
                    p &= ~3;
                }
                idx = bit >> 5;
                s = bit & 31;
                if ((((int32_t *)p)[idx] & (mask << s)) && SF_VC_DIST < 320)
                    cone = 1934;
            }
            if (id != SF_VC_TARGET) {
                cone >>= 1;
                range >>= 1;
            }
        } else {
            cone = 1934;
        }
        if (aw == 2) {
            if (id >= 0 && !SF_VC_PLAYER(id)) {
            m = *(int32_t **)(*(uint8_t **)(gGobjArray_l[0][id] + 8) + 12);
            tpos.vx = m[5];
            tpos.vy = m[6];
            tpos.vz = m[7];
            eye = &tpos;
            tpos.vy = -tpos.vy;
            dir.vx = tpos.vx - npcPos_l[0].vx;
            dir.vy = tpos.vy - npcPos_l[0].vy;
            dir.vz = tpos.vz - npcPos_l[0].vz;
            GTEMath_VectorNormal_l(&dir, &dir);
            } else if (SF_VC_PLAYER(id) && (npc->flags & 0x1000)) {
            dir.vx = (*(SfVcNpc **)(obj + 28))->seen[0] - npcPos_l[0].vx;
            dir.vy = (*(SfVcNpc **)(obj + 28))->seen[1] - npcPos_l[0].vy;
            dir.vz = (*(SfVcNpc **)(obj + 28))->seen[2] - npcPos_l[0].vz;
            GTEMath_VectorNormal_l(&dir, &dir);
            } else {
                goto neg;
            }
        } else if (npc->flags & 0x80000) {
        neg:
            f = *(*(SfVcAnim **)(obj + 8))->frames;
            dir.vx = f[2];
            dir.vy = f[5];
            dir.vz = f[8];
            dir.vy = -dir.vy;
            dir.vx = -dir.vx;
            dir.vy = -dir.vy;
            dir.vz = -dir.vz;
        } else {
            g = (*(SfVcAnim **)(obj + 8))->frame;
            dir.vx = g[2];
            dir.vy = g[5];
            dir.vz = g[8];
            dir.vy = 0;
        }
        if (SF_VC_PLAYER(id) && mLosOverride_l[0].flag >= 0
            && (*(uint8_t **)(obj + 28) == 0 || (*(uint32_t *)(*(uint8_t **)(obj + 28) + 12) & 0x30) || mLosOverride_l[0].flag > 0)) {
            tpos.vx = mLosOverride_l[0].vx;
            tpos.vy = mLosOverride_l[0].vy;
            tpos.vz = mLosOverride_l[0].vz;
            eye = &tpos;
        }
        seen = TargetViewConeCheck_l(*(int16_t *)(obj + 2), npcPos_l, &dir, range, cone, eye);
    }
    if (seen)
        NPCRecordPlayerSighting(obj);
    return seen;
}

/* NPCDebugGetNoDamageFlag: SYPHON.MAP name (prototype 0x8007a5c4, same 12 bytes; renamed from the generic
 * MainFunction_8007B740). Returns 1 while NPC shooting is disabled (shootFlag clear). */
int32_t NPCDebugGetNoDamageFlag(void)
{
    extern uint32_t shootFlag;
    return shootFlag == 0;
}

/* sf_func_8007B74C: NPC cover/stance decision (descriptive guess): returns and stores in the target record (+0x35) 6 (release kneel when the player is dead and the NPC is close and free), 7 or 8 from the NPC brain flags (+0x00 copy, +0x04, +0x0C state bits 0x30), the path-zone nibble of its node and of the target's node (pathInfo 12-byte records, flags +6 bits 8..11), the distance (+0x0E) against 192/640/800, the courage byte (+0x13), the grenade-landed check and npcIsPosInThisDirection; calls npcRequestKneelRelease on the release paths. Fresh C */
int32_t sf_func_8007B74C(uint8_t *npc)
{
    typedef struct SfKneelB {
        uint32_t flags;
        uint32_t flags2;
        uint8_t *target;
        uint16_t state;
        int16_t dist;
        uint8_t pad10[2];
        uint8_t node;
        uint8_t courage;
    } SfKneelB;
    typedef struct { uint32_t flags, flags2; } SfKneelFlags;
    typedef struct { uint8_t pad[6]; uint16_t flags; uint8_t pad8[4]; } SfKneelPath;
    extern SfKneelPath *pathInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t npcGrenadeLandedCheck;
    extern int32_t npcPos[];
    extern int32_t pcPos[];
    extern void npcRequestKneelRelease(uint8_t *npc);
    SfKneelB *b;
    uint8_t *t;
    SfKneelFlags fl;
    int32_t r;
    uint32_t zone;

    b = *(SfKneelB **)(npc + 0x1c);
    t = b->target;
    fl = *(SfKneelFlags *)b;
    r = -1;
    zone = (pathInfo[b->node].flags & 0xF00) >> 8;
    if (*(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x18) + 8) <= 0 && !(b->flags2 & 0x10000) && b->dist < 640) {
        r = 6;
        npcRequestKneelRelease(npc);
    } else if (fl.flags & 0x40000000) {
        r = 7;
    } else if ((int32_t)fl.flags < 0) {
        r = 8;
    } else if (zone == (pathInfo[t[60]].flags & 0xF00) >> 8) {
        if (!(*(uint32_t *)&b->state & 0x30)) {
            if (zone == 3)
                r = 8;
        } else if (zone == 2) {
            npcRequestKneelRelease(npc);
            r = 7;
        }
    }
    if (r < 0) {
        if (fl.flags & 0x20000000) {
            if (!(fl.flags & 0x200) && (npcIsPosInThisDirection(npcPos, (int32_t *)(t + 16), pcPos) > 0 || b->dist < 192))
                r = 6;
            else if (b->dist < 192)
                r = 7;
            else
                r = 8;
        } else if (!(*(uint32_t *)&b->state & 0x30)) {
            r = 7;
        } else if ((fl.flags & 0x1000) && **(int16_t **)(npc + 0x14) >= 0) {
            r = 7;
        } else if (fl.flags & 1) {
            r = 8;
        } else if ((fl.flags & 0x800000) && (*(uint32_t *)&b->state & 0x30)) {
            r = 8;
        } else if (b->dist < 800 && (fl.flags & 0x800) && b->courage >= 80 && (*(uint16_t *)(npc + 2) & 1) && !npcGrenadeLandedCheck) {
            r = 7;
        } else {
            r = 8;
        }
    }
    t[53] = r;
    return r;
}

int NPCDoNoDamage(int index)
{
    SfAddress gobj = gGobjArray[index];
    int flags = *(int *)(*(SfAddress *)(gobj + 0x1c) + 4) & 0x10;
    return flags ? 1 : 0;
}

/* NPCRadarAdd: SYPHON.MAP name (port of SF3's match; SF2 has no health or kind checks). Puts an NPC on the radar once
 * (AI flag 0x20000): tells the night-vision-strings object about it when that is on, adds its special-string marker on the player interface (gPlayerInfo +216)
 * (or turns its string on), adds the radar blip and posts message 0x29xxxx with the NPC's object id. */
void NPCRadarAdd(int id)
{
    extern int16_t gNPCNightVisionStringsGobjID;
    extern uint8_t gNPCNightVisionStringsOn;
    extern uint8_t gPlayerInfo_b[] __asm__("gPlayerInfo");
    extern int NPCGetSpecialString(int id, int which);
    extern void InterfaceAddMarker(uint32_t iface, uint8_t *gobj, int string, int time);
    extern void ObjectTurnOnString(uint8_t *gobj);
    extern void ObjectRadarAdd(int id);
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    uint8_t *npc = gGobjArray_l[0][id];
    uint32_t *ai = *(uint32_t **)(npc + 28);
    int string;

    if (ai == 0 || (ai[1] & 0x20000))
        return;
    ai[1] |= 0x20000;
    if (gNPCNightVisionStringsGobjID != -1 && gNPCNightVisionStringsOn)
        SysPostMessage(5, 5, id, gNPCNightVisionStringsGobjID, 0, 0, 0, 0);
    string = NPCGetSpecialString(id, 1);
    if (string)
        InterfaceAddMarker(*(uint32_t *)(gPlayerInfo_b + 216), npc, string, 60);
    else if (npc[39] & 0x40)
        ObjectTurnOnString(npc);
    ObjectRadarAdd(id);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(npc + 2) | 0x290000, 0, 0, 0);
}

/* NPCInitSlot: Initialises an NPC slot from its spawn info: position, orientation, path, weapon and state flags. */
void NPCInitSlot(uint8_t *gobj, int32_t slot)
{
    typedef struct SfNpcInitInfo {
        uint32_t flags;
        uint32_t flags2;
        uint8_t *state;
        uint32_t mode;
        uint8_t pad_10[2];
        uint8_t path;
        uint8_t pad_13[2];
        uint8_t path_done;
    } SfNpcInitInfo;
    typedef struct SfNpcInitState {
        int32_t pos[4];
        SfVector3Words12 orientation;
        uint8_t pad_1c[14];
        int16_t h42;
        int16_t h44;
        int16_t h46;
        uint8_t pad_30[8];
        uint8_t b56;
        int8_t b57;
        uint8_t b58;
        uint8_t pad_3b;
        uint8_t b60;
    } SfNpcInitState;
    typedef struct SfNpcInitWeapon {
        uint8_t pad_00[12];
        uint8_t b12;
        uint8_t pad_0d[23];
    } SfNpcInitWeapon;
    typedef struct SfNpcPathPoint {
        int16_t x, y, z;
        uint8_t pad_06[6];
    } SfNpcPathPoint;
    extern uint8_t target[][236] __asm__("D_801333F4");
    extern uint8_t moveInfo[][400] __asm__("D_801340E8");
    extern uint8_t moveCASInfo[][416] __asm__("D_80133894");
    extern uint8_t *sObjectsInfo_l[] __asm__("gameObjectsInfo");
    extern SfNpcInitWeapon gWeaponInfo[];
    extern int32_t pcPos[];
    extern SfNpcPathPoint *pathInfo;
    extern void TargetInitGobj(uint8_t *gobj, uint8_t *target, int32_t mode);
    extern void MovementGobjInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void MovementGobjInitCAS(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f);
    extern void PhysicsGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b);
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern void LevelGetPathInfo(int32_t id, int32_t *count, SfNpcPathPoint **path);
    extern int32_t npcFindPathPointLink(SfNpcPathPoint *path, int32_t point, int32_t a, int32_t b);
    extern void EGSFrameSetOrientation(void *frame, void *relative, int32_t *dir, int32_t mode);
    SfNpcInitInfo *npc = *(SfNpcInitInfo **)(gobj + 28);
    SfNpcInitState *state;

    npc->mode = (npc->mode & ~0xF00) | ((slot & 0xF) << 8);
    state = (SfNpcInitState *)(*(SfNpcInitInfo **)(gobj + 28))->state;
    TargetInitGobj(gobj, target[slot], 2);
    *(uint8_t **)(gobj + 12) = moveInfo[slot];
    MovementGobjInit(gobj, 0, 0, 0, 0);
    *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) = moveCASInfo[slot];
    MovementGobjInitCAS(gobj, 30144, 0x18500, 4096, 819, 819, 0);
    PhysicsGobjBasicInit(gobj, -1, 1);
    CollisionGobjBasicInit(gobj, -32767, 0, 4096, -1, -1);
    *(*(uint8_t **)(gobj + 12) + 258) = 3;
    npcMovementGobjSetPathEndPoints(gobj, npc->path, npc->path, 0);
    if (npc->path == npc->path_done) {
        if (npc->flags & 0x18000000) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (((npc->path << 9) | *(int16_t *)(gobj + 2)) & 0xFFFF) | 0x90000, 0, 0, 0);
            (*(SfNpcInitInfo **)(gobj + 28))->flags = ((*(SfNpcInitInfo **)(gobj + 28))->flags | 0x20000) & ~0x800000;
            npc->flags &= ~0x10000000;
            npc->flags &= ~0x08000000;
        }
        npc->path_done = 255;
    }
    if ((npc->flags & 4) && npc->path == 0) {
        int32_t count;
        int32_t link;

        LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &pathInfo);
        link = npcFindPathPointLink(pathInfo, npc->path, 0, 0);
        if (link > 0) {
            int32_t a[4];
            int32_t dir[4];

            a[0] = pathInfo[0].x;
            a[1] = pathInfo[0].y;
            a[2] = pathInfo[0].z;
            dir[0] = pathInfo[link].x;
            dir[1] = pathInfo[link].y;
            dir[2] = pathInfo[link].z;
            dir[0] = a[0] - dir[0];
            dir[1] = 0;
            dir[2] = a[2] - dir[2];
            EGSFrameSetOrientation(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, dir, 0);
        }
    }
    npc->flags &= ~0x100;
    EGSFrameGetOrientation(*(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), 0, &state->orientation);
    state->h44 = -1;
    state->b57 = -1;
    state->h46 = 0;
    state->h42 = 100;
    if (!((npc->mode & 0xF) - 2 < 2)) {
        state->b56 = 20;
    }
    state->b58 = gWeaponInfo[*(uint16_t *)(sObjectsInfo_l[0] + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F].b12;
    state->b60 = npc->path;
    state->pos[0] = pcPos[0];
    state->pos[1] = pcPos[1];
    state->pos[2] = pcPos[2];
    npc->flags |= 0x200;
}

void NPCUninitSlot(SfNpcSlot *slot)
{
    SfNpcFlags *flags = (SfNpcFlags *)(uintptr_t)slot->flags_owner_1c;
    flags->flags_0c |= 0xf00u;
    slot->word_14 = 0;
    slot->word_0c = 0;
}

void NPCListAdd(short *npc)
{
    extern int npcList[];
    extern char npcActiveIQ[];
    extern void NPCInitSlot(short *, int);
    int slot = -1;
    int i;
    for (i = 0; i < 5; i++) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = npc[1];
    *(char **)(*(char **)(npc + 14) + 8) = npcActiveIQ + slot * 64;
    EGSMiscMemset(*(uint32_t **)(*(char **)(npc + 14) + 8), 0, 64);
    NPCInitSlot(npc, slot);
}

void NPCListDelete(SfNpcSlot *npc)
{
    extern int npcList[];
    char *info = *(char **)((char *)npc + 0x1c);
    npcList[(int)(*(unsigned int *)(info + 12) << 20) >> 28] = -1;
    *(int *)(*(char **)((char *)npc + 0x1c) + 8) = 0;
    NPCUninitSlot(npc);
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

/* NPCDeactivate: Deactivates an NPC: removes it from movement, collision, radar and NPC lists, drops its weapon, stops its XA, frees its grenade and runs the deactivate callback. */
void NPCDeactivate(int32_t id)
{
    typedef struct SfNpcDeactInfo {
    uint32_t flags;
    uint32_t flags2;
} SfNpcDeactInfo;
    typedef struct SfNpcDeactGenerator {
    uint32_t active : 11;
    uint32_t rest : 21;
    uint8_t pad_04[12];
} SfNpcDeactGenerator;

    extern uint8_t **D_sGobjArray[] __asm__("gGobjArray");
    extern uint8_t *D_sObjectsInfo[] __asm__("gameObjectsInfo");
    extern SfNpcDeactGenerator *D_sGenerators[] __asm__("generatorInfo");
    extern uint8_t *D_sPlayer[] __asm__("gPlayerInfo");
    extern int32_t D_8011F6EC[];
    extern int16_t gNPCNightVisionStringsGobjID;
    extern uint8_t gNPCNightVisionStringsOn;
    extern int16_t NPCPopRemoveID;
    extern int16_t D_8011F8D8;
    extern int16_t aimID;
    extern uint8_t NPCNumActive;
    extern uint8_t npcDeathfallScreamFlag;
    extern void (*sDeactCb)(int16_t id) __asm__("mNPCDeactivateCallback");
    extern void NPCRadarRemove(int32_t id);
    extern void CASReset(int32_t id);
    extern int32_t NPCGetGeneratorIndex(int32_t id);
    extern void EGSDisplayHMDCache(uint8_t *model, int32_t mode);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void WeaponDrop(uint8_t *gobj, int32_t mode);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen);
    extern void NPCListDelete(uint8_t *gobj);
    extern void NPCPutFireOnNPCHide(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void TargetAcquire(uint8_t *player, int32_t mode);
    extern void npcFreeGrenade(uint8_t *gobj);
    uint8_t *gobj = D_sGobjArray[0][id];
    SfNpcDeactInfo *npc = *(SfNpcDeactInfo **)(gobj + 28);
    uint32_t flags;

    if (npc == 0 || !(npc->flags & 0x80)) {
        return;
    }
    if (gNPCNightVisionStringsGobjID != -1 && gNPCNightVisionStringsOn) {
        SysPostMessage(4, 5, id, gNPCNightVisionStringsGobjID, 0, 0, 0, 0);
    }
    if (NPCPopRemoveID == id) {
        NPCPopRemoveID = -1;
    }
    NPCRadarRemove(id);
    if ((npc->flags2 & 0x400) && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 388)) {
        SysPostMessage(17, 5, id, D_8011F6EC[0], 0, 0, 0, 0);
        CASReset(id);
    }
    if (npc->flags & 4) {
        *(int32_t *)(D_sObjectsInfo[0] + id * 76 + 44) = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
            D_sGenerators[0][NPCGetGeneratorIndex(id)].active++;
        }
    }
    EGSDisplayHMDCache(*(uint8_t **)(gobj + 8), 0);
    MovementRemoveGobj(gobj);
    WeaponDrop(gobj, 0);
    CobjRemoveBulletCollisionBoxGobj(gobj);
    if (npc->flags & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        npc->flags &= ~0x8000;
    }
    NPCSetLOSFirstSeen(gobj, 0);
    NPCListDelete(gobj);
    flags = npc->flags;
    npc->flags = flags & ~0x80;
    if (flags & 2) {
        NPCPutFireOnNPCHide(id);
    }
    if (!(npc->flags & 4) && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) == -1) {
        gobj[39] |= 2;
    }
    if (D_8011F8D8 == id) {
        D_8011F8D8 = -1;
    }
    if (npc->flags2 & 0x80000000) {
        SysStopGobjXA(id);
        npcDeathfallScreamFlag = 0;
        npc->flags2 &= 0x7FFFFFFF;
    }
    if (sDeactCb) {
        sDeactCb(id);
    }
    if (id == **(int16_t **)(D_sPlayer[0] + 20)) {
        TargetAcquire(D_sPlayer[0], 2);
    }
    npcFreeGrenade(gobj);
    if (id == aimID) {
        aimID = -1;
    }
    NPCNumActive--;
}

void NPCDeactivateImmediate(int index)
{
    extern void EGSDisplayDeleteAnim(uint8_t *, int);
    extern void NPCDeactivate(int);
    EGSDisplayDeleteAnim(gCameraArray, *(int *)(gGobjArray[index] + 8));
    NPCDeactivate(index);
}

/* NPCActivateImmediate: SYPHON.MAP name. Activates an idle NPC that has a path right away: on success clears its
 * hidden flag, adds its animation to the main camera and counts it in NPCNumActive. */
void NPCActivateImmediate(int index)
{
    extern uint8_t NPCNumActive;
    extern void EGSDisplayAddAnim(uint8_t *camera, int anim);
    extern int NPCActivate(int index);
    uint8_t *gobj = (uint8_t *)gGobjArray[index];

    if (**(int **)(gobj + 8) == 0 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) != -1 && NPCActivate(index)) {
        gobj[39] &= ~2;
        EGSDisplayAddAnim(gCameraArray, *(int *)(gobj + 8));
        NPCNumActive++;
    }
}

/* NPCDamagedByPC: SYPHON.MAP name. Empty in the retail build. */
void NPCDamagedByPC(void)
{
}

SfAddress NPCCombatModeCallback(SfAddress callback)
{
    extern SfAddress mNPCCombatModeCallback;
    SfAddress previous = mNPCCombatModeCallback;

    mNPCCombatModeCallback = callback;
    return previous;
}

extern SfAddress mNPCDeactivateCallback;
SfAddress NPCSetDeactivateCallback(SfAddress callback)
{
    SfAddress previous = mNPCDeactivateCallback;

    mNPCDeactivateCallback = callback;
    return previous;
}

void npcTeleportToPoint(char *npc, int point)
{
    extern void npcMovementGobjSetPathEndPoints(char *, int, int, int);
    unsigned char *info = *(unsigned char **)(npc + 0x1c);
    info[0x12] = point;
    if (*(unsigned int *)info & 0x80) {
        npcMovementGobjSetPathEndPoints(npc, point, point, 1);
        if (*(unsigned int *)info & 0x100)
            *(unsigned int *)(info + 4) |= 0x2000;
        *(int *)(*(char **)(*(char **)(npc + 0x1c) + 8) + 0x10) = 0;
        *(int *)(*(char **)(*(char **)(npc + 0x1c) + 8) + 0x18) = 0;
    }
}

void npcForcePath(const uint8_t *gobj, uint8_t path)
{
    uint8_t *npc = (uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 28);
    uint32_t flags = *(uint32_t *)npc | 0x08800000;
    *(uint32_t *)npc = flags & 0xcffcffff;
    if (flags & 0x100)
        *(uint32_t *)(npc + 4) |= 0x2000;
    npc[21] = path;
}

void npcForceAwarenessLevel(char *npc, int level)
{
    extern void NPCSetAwarenessLevel(char *, int, int);
    unsigned int *info = *(unsigned int **)(npc + 0x1c);
    unsigned int flags = info[1] & ~0x4000;
    info[1] = flags;
    if (level != 3) {
        if (info[0] & 0x80) {
            info[1] = flags & ~0x4000;
            NPCSetAwarenessLevel(npc, level, 4);
        } else {
            info[3] = (info[3] & ~0x30) | ((level & 3) << 4);
        }
        info[1] |= 0x4000;
    }
}

void sf3_npc_crouch_request_action(int32_t index, uint32_t action);
void npcCrouchRelease(const uint8_t *input)
{
    uint8_t *state = (uint8_t *)(uintptr_t)
        *(const SfAddress *)(input + 28);

    if (*(uint32_t *)state & 0x80) {
        if (!(*(uint32_t *)(state + 4) & 0x200))
            sf3_npc_crouch_request_action(
                (int32_t)*(const int16_t *)(input + 2), 12);
    } else {
        *(uint32_t *)(state + 4) |= 0x200;
    }

    state[22] = 255;
    *(uint32_t *)(state + 4) &= ~0x100u;
}

/* NPCFlashlightToggle: SYPHON.MAP name. Empty in the retail build. */
void NPCFlashlightToggle(void)
{
}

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

void NPCRadio(uint8_t *npc, int32_t mode)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern void CASRequestAction(int id, int action);
    int32_t id;

    if (npc != gPlayerInfo[0].gobj && npc != gPlayerInfo[1].gobj
        && !(**(uint32_t **)(npc + 28) & 0x80))
        return;
    id = *(int16_t *)(npc + 2);
    switch (mode) {
    case 0:
        CASRequestAction(id, 99);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 0;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) &= ~0x100000;
        break;
    case 1:
        CASRequestAction(id, 146);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 146;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) |= 0x100000;
        break;
    case 2:
        CASRequestAction(id, 145);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 145;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) |= 0x100000;
        break;
    case 3:
        CASRequestAction(id, 93);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 0;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) &= ~0x100000;
        break;
    }
}
