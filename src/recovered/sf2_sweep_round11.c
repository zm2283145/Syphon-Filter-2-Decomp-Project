#include "sf/recovered.h"

/* Bulk sweep round 11: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* LOSGetSortOrder: Finds the nearest line-of-sight hits ahead of and behind the end point and picks the sort order for the gap between them. */
int LOSGetSortOrder(void)
{
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern uint8_t *losHitsSorted[];
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    int32_t behind = -1;
    int32_t ahead = -1;
    int16_t near = 0;
    int16_t far = 0;
    uint32_t i;
    int32_t ref = losEndPointZ - 16;

    for (i = 0; i < losSortedCount; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t z = *(int32_t *)(hit + 4);

        if (ref < z) {
            if (*(int32_t *)(hit + 20) < 500) {
                ahead = z;
                break;
            }
        } else if (z < ref) {
            uint8_t ok = 1;

            if (*(int32_t *)(hit + 8) == 1) {
                uint8_t *o = *(uint8_t **)(gGobjArray_l[0][*(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3FF] + 8);
                int32_t r = (o[10] & 0x20) || (*(int32_t *)(*(uint8_t **)(o + 16) + 40) & 0x8000);
                ok = r;
            }
            if (ok)
                behind = *(int32_t *)(hit + 4);
        }
    }
    if (behind >= 0 && ref - behind < 500)
        near = behind;
    if (ahead >= 0 && ahead - ref < 500)
        far = ahead;
    if (far != 0 && near != 0) {
        int32_t gap = far - near;
        int32_t level;
        int32_t d1, d0, step, r;
        uint8_t closer;

        if (gap < 90)
            return 0;
        level = gap < 150 ? 3 : gap < 500 ? 2 : gap < 800;
        d1 = far - ref;
        d0 = ref - near;
        closer = d0 < d1;
        step = 20 >> level;
        if ((d1 - d0 >= 0 ? d1 - d0 : d0 - d1) < 10)
            return 0;
        if (level == 3 && !closer)
            return -3;
        r = step;
        if (!closer)
            r = -r;
        return r;
    }
    if (near != 0 && ref - near < 125)
        return 20;
    return -20;
}

/* sf_func_80063900: Allocates a weapon animation slot from the 30-entry ring, preferring a free slot, records the owner id and returns the slot's animation. */
uint8_t *sf_func_80063900(int32_t id, int32_t *slot)
{
    extern int32_t D_8011F154;
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    int32_t cur = D_8011F154;
    int32_t i = cur + 1;
    int32_t free = -1;

    if (i >= 30)
        i = 0;
    while (i != D_8011F154) {
        if (mWeaponUsed[i] == -1)
            break;
        if (!(mWeaponUsed[i] & 0x80000000) && free < 0)
            free = i;
        i++;
        if (i >= 30)
            i = 0;
    }
    if (i == D_8011F154 && *(int32_t *)(mWeaponAnimPool[i] + 12)) {
        i++;
        if (free >= 0)
            i = free;
    }
    mWeaponUsed[i] = id;
    D_8011F154 = i;
    if (slot)
        *slot = i;
    return mWeaponAnimPool[i];
}

/* sf_func_80016778: Updates the point light sources for a camera, following their attached objects and the player light. */
void sf_func_80016778(uint8_t *cam)
{
    typedef struct {
        int32_t w0;
        int32_t w4;
        uint8_t *w8;
        int32_t w12;
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t h22;
        int32_t w24;
        int32_t w28;
        int32_t w32;
        int32_t w36;
        uint8_t *obj;
    } PointSource;
    typedef struct { int32_t vx, vy, vz; } Vec;
    extern int32_t gPointSourceCount;
    extern PointSource gPointSourceArray[];
    extern void sf_func_800169C8(uint8_t *cam);
    int32_t i;

    for (i = 0; i < gPointSourceCount; i++) {
        PointSource *ps = &gPointSourceArray[i];
        uint8_t *obj = ps->obj;
        uint8_t *src = ps->w8;
        int32_t v;

        if (i == 1 || obj != 0) {
        int32_t *pos = 0;
        if (i == 1) {
            pos = (int32_t *)(*(int32_t *)(src + 12) + 20);
            *(int32_t *)(src + 40) = 0;
            src[10] |= 2;
            ps->w4 = *(int32_t *)(src + 12);
        } else {
            ps->w4 = *(int32_t *)(obj + 12);
            pos = (int32_t *)(ps->w4 + 20);
            if (obj == *(uint8_t **)(cam + 156)) {
                *(int32_t *)(obj + 40) = 0;
                obj[10] |= 2;
            } else {
                ps->w8 = 0;
            }
        }
        ps->w12 = 0;
        ps->x = pos[0];
        v = pos[1];
        if (i != 1)
            if (i != 0)
                v += 128;
        ps->y = v;
        ps->z = pos[2];
        ps->w24 = 0;
        ps->w36 = 0;
        ps->w32 = 0;
        ps->w28 = 0;
        if (i != 1) {
            v = gCollideXZ;
            ps->h22 = v;
            if (i != 0)
                ps->h22 = v - 140;
        } else
            ps->h22 = gCollideXZ + 64;
        if (obj != 0 && (obj[10] & 0x10)) {
            ps->w12 = *(int32_t *)(*(int32_t *)(obj + 16) + 28);
            if (i != 0) {
                int16_t *p = **(int16_t ***)(obj + 24);
                Vec t;
                t.vx = p[2];
                t.vy = p[5];
                t.vz = p[8];
                t.vy = -t.vy;
                ps->x -= t.vx >> 5;
                ps->z -= t.vz >> 5;
            }
        }
    }
    }
    gPointSourceArray[gPointSourceCount].w4 = 0;
    sf_func_800169C8(cam);
}

/* NPCTryToDeactivate: Picks the lowest-priority active NPC that is out of view (or any when forced) and deactivates it, rate-limited by tick. */
void NPCTryToDeactivate(int32_t force, int32_t id)
{
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerCameraF8_l[] __asm__("gPlayerCameraF8");
    extern uint32_t deactivatedIDTick;
    extern int16_t generatedID;
    extern uint32_t D_8011F898;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    extern uint8_t sf_func_800777FC(int32_t id);
    extern uint8_t EGSDisplayHMDInActiveSector(uint8_t *camera, uint8_t *frame);
    extern void NPCDeactivateImmediate(int32_t id);
    uint32_t tick = gExeTick_l[0];
    int32_t player = **(int16_t **)(gPlayerInfo_l[0] + 20);
    int32_t best = 0;
    uint8_t *bestG;
    int32_t n;
    uint8_t *g;

    bestG = 0;
    if (tick - deactivatedIDTick < 6)
        return;
    if (generatedID >= 0 && tick - D_8011F898 < 21)
        return;
    for (n = npcGetActive(0, 5); n >= 0; n = npcGetActive(-1, 5)) {
        uint32_t *info;
        int32_t score;

        g = ((uint8_t **)gGobjArray_l[0])[n];
        info = *(uint32_t **)(g + 28);
        if (g[39] & 1)
            continue;
        if (sf_func_800777FC(n) && !(*info & 4))
            continue;
        if (!force && !(*info & 4)
            && (*(int16_t *)(*(uint8_t **)(g + 24) + 8) != -1 || g[38] == 17
                || (*(uint8_t **)(g + 8))[8] & 0x40)
            && EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8)))
            continue;
        if (n == player)
            continue;
        score = (int16_t)((int16_t *)info)[7];
        if (*info & 4)
            score += 100;
        if (!EGSDisplayHMDInActiveSector(*(uint8_t **)gPlayerCameraF8_l[0], *(uint8_t **)(g + 8))) {
            score += 1000000;
        } else {
            if (g[38] != 17 && !((*(uint8_t **)(g + 8))[8] & 0x40))
                score += 100000;
            if (*(int16_t *)(*(uint8_t **)(g + 24) + 8) == -1)
                score += 10000;
            if (!(*info & 0x40))
                score += 1000;
        }
        if (best < score) {
            best = score;
            bestG = g;
        }
    }
    if (bestG) {
        uint16_t rid = *(uint16_t *)(bestG + 2);

        NPCPopAddID = id;
        NPCPopRemoveID = rid;
        deactivatedIDTick = gExeTick_l[0];
        NPCDeactivateImmediate((int16_t)rid);
    } else {
        uint8_t *self = ((uint8_t **)gGobjArray_l[0])[id];

        if (!(self[39] & 1) && !sf_func_800777FC(id))
            self[39] |= 2;
    }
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

/* WeaponMakeRoundsString: Formats the weapon's clip and reserve round counts into the interface string. */
void WeaponMakeRoundsString(uint8_t *info, int32_t w, char *s)
{


    extern uint8_t gWeaponInfo[];
    uint16_t *slot = (uint16_t *)(*(uint8_t **)(info + 32) + 60);
    int32_t total;
    int32_t clip;
    char *p;

    slot += w * 2;
    total = slot[4];
    clip = slot[5];

    if (gWeaponInfo[w * 36 + 13] == 0) {
        s[0] = 0;
        return;
    }
    if (clip >= 100)
        clip = 99;
    s[0] = clip / 10 + '0';
    s[1] = clip % 10 + '0';
    if (total > 0) {
        s[2] = '/';
        if (total >= 100) {
            p = s + 4;
            s[3] = total / 100 + '0';
            total %= 100;
        } else {
            p = s + 3;
        }
        p[0] = total / 10 + '0';
        p[1] = total % 10 + '0';
        p[2] = 0;
    } else {
        s[2] = 0;
    }
}

/* EGSDisplayDeleteAnim: Removes an animation from the display: stops any of its hit animations, then unlinks it from the display animation list. */
int EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim)
{
    #define NULL ((void *)0)


    unsigned int flags;
    uint8_t *ha;
    if (*(int *)(display + 0x14) == 0) {
        if (anim == NULL)
            return 1;
        flags = *(unsigned int *)(*(uint8_t **)(anim + 0x10) + 0x28);
        if (*(void **)anim != NULL) {
            if (flags & 0x400000) {
                goto check;
                do {
                    EGSDisplayHAStop(anim, *(short *)(ha + 4));
                check:
                    ha = (uint8_t *)(uintptr_t)EGSDisplayGetHA(anim, -1);
                } while (ha != NULL);
            }
            EGSListRemove((SfAddress *)(display + 0x8c), *(SfListNode **)anim);
            *(void **)anim = NULL;
        }
    }
    return 0;
}

/* WeaponGetPreviousID: Returns the previous weapon the player owns, wrapping through the weapon order. */
int WeaponGetPreviousID(uint8_t *gobj, int id)
{
    #ifndef SF3_WEAPON_BIT_TEST_H
    #define SF3_WEAPON_BIT_TEST_H
    #define SF3_WEAPON_BIT_TEST(ptr, idx, aligned, unit) ({ \
            uint32_t *bits_ = (uint32_t *)(ptr); \
            int32_t index_ = (idx); \
            int32_t word_; \
            uint32_t mask_; \
            uint32_t tag_ = (uintptr_t)bits_ & 3; \
            if (tag_) { \
                index_ += tag_ << 3; \
                bits_ = (uint32_t *)((uintptr_t)bits_ & (aligned)); \
            } \
            word_ = index_ >> 5; \
            mask_ = (unit) << (index_ & 0x1f); \
            (bits_[word_] & mask_) != 0; \
        })
    #endif
    #define NULL ((void *)0)
    extern uint8_t mWeaponPrev[];

    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t *available = (uint32_t *)(info + 60);
    int start = id;

    if (available != NULL) {
        int current;
        id = mWeaponPrev[id];
        current = *(int32_t *)(info + 204);
        if (id != current) {
            uint32_t *bits = available;
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (SF3_WEAPON_BIT_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponPrev[id];
            } while (id != stop);
        }
    }
    return id;
}

/* AnimateGobjElectrocute: Drives the electrocution effect on an object, saving and jittering its bone rotations each frame and restoring them when done. */
void AnimateGobjElectrocute(uint8_t *gobj)
{
    typedef struct SfLosMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLosMatrix;
    typedef struct SfAgeRot { int16_t x, y, z, pad; } SfAgeRot;
    typedef struct SfAgeVec { int32_t x, y, z; } SfAgeVec;
    typedef struct SfAgeAnim {
    uint8_t pad_00[8];
    uint8_t flags_08;
    uint8_t pad_09[3];
    void *hierarchy_0c;
    uint8_t **info_10;
    uint8_t pad_14[4];
    uint8_t **frames_18;
    uint8_t pad_1c[8];
    SfAgeRot *rot_24;
} SfAgeAnim;
    extern SfLosMatrix mElectrocuteSaved14, mElectrocuteSaved6, mElectrocuteSaved12;
    extern SfLosMatrix mElectrocuteCurrent14, mElectrocuteCurrent6, mElectrocuteCurrent12;
    extern int32_t rand(void);
    extern void EGSFrameUpdateHierarchy(void *hierarchy);
    extern void EGSFrameSetMatrix(uint8_t *frame, int32_t mode, SfLosMatrix *matrix);
    extern void EGSFrameSetRotationParentYXZ(uint8_t *frame, SfAgeVec *rot);
    extern void iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfLosMatrix *saved, SfLosMatrix *current);
    #define ANIM(g) (*(SfAgeAnim **)((g) + 8))

    SfAgeVec v;
    int32_t r[3];
    SfLosMatrix m1;
    SfLosMatrix m2;
    int32_t i;

    if ((uint32_t)(gobj[38] - 1) >= 2)
        return;
    if (!(*(uint32_t *)(*(uint8_t **)((uint8_t *)ANIM(gobj) + 16) + 40) & 0x400000))
        return;
    if (ANIM(gobj)->flags_08 & 0x10)
        return;
    if (*(int32_t *)(gobj + 12) == 0)
        return;
    i = 0;
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[14], &mElectrocuteSaved14, &mElectrocuteCurrent14);
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[6], &mElectrocuteSaved6, &mElectrocuteCurrent6);
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[12], &mElectrocuteSaved12, &mElectrocuteCurrent12);
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    {
        SfLosMatrix *s = (SfLosMatrix *)ANIM(gobj)->frames_18[6];
        m1.m[0][0] = s->m[0][0];
        m1.m[0][1] = -s->m[0][1];
        m1.m[0][2] = s->m[0][2];
        m1.m[1][0] = -s->m[1][0];
        m1.m[1][1] = s->m[1][1];
        m1.m[1][2] = -s->m[1][2];
        m1.m[2][0] = s->m[2][0];
        m1.m[2][1] = -s->m[2][1];
        m1.m[2][2] = s->m[2][2];
        m1.t[0] = s->t[0];
        m1.t[1] = -s->t[1];
        m1.t[2] = s->t[2];
    }
    {
        SfLosMatrix *s = (SfLosMatrix *)ANIM(gobj)->frames_18[12];
        m2.m[0][0] = s->m[0][0];
        m2.m[0][1] = -s->m[0][1];
        m2.m[0][2] = s->m[0][2];
        m2.m[1][0] = -s->m[1][0];
        m2.m[1][1] = s->m[1][1];
        m2.m[1][2] = -s->m[1][2];
        m2.m[2][0] = s->m[2][0];
        m2.m[2][1] = -s->m[2][1];
        m2.m[2][2] = s->m[2][2];
        m2.t[0] = s->t[0];
        m2.t[1] = -s->t[1];
        m2.t[2] = s->t[2];
    }
    for (; i < 15; i++) {
        uint8_t *frame = ANIM(gobj)->frames_18[i];

        r[0] = (rand() & 0xff) - 128;
        r[1] = (rand() & 0xff) - 128;
        r[2] = (rand() & 0xff) - 128;
        if (i == 1 || i == 7 || i == 4 || i == 10 || i == 6 || i == 12)
            continue;
        v.x = -ANIM(gobj)->rot_24[i].x;
        v.y = ANIM(gobj)->rot_24[i].y;
        v.z = -ANIM(gobj)->rot_24[i].z;
        v.x += r[0];
        v.y += r[1];
        v.z += r[2];
        EGSFrameSetRotationParentYXZ(frame, &v);
    }
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    EGSFrameSetMatrix(ANIM(gobj)->frames_18[6], 0, &m1);
    EGSFrameSetMatrix(ANIM(gobj)->frames_18[12], 0, &m2);
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[14], (uint8_t *)&mElectrocuteSaved14);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[6], (uint8_t *)&mElectrocuteSaved6);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[12], (uint8_t *)&mElectrocuteSaved12);
}

/* iGameCameraScriptedCamCreateSplineFromPath: Builds a smoothed scripted-camera spline from a path, inserting midpoints and subdividing each corner curve. */
void iGameCameraScriptedCamCreateSplineFromPath(const SfLgSVec *points,
                                               int32_t count,
                                               SfLgSVec *out,
                                               int32_t *out_count)
{
    extern void iGameCameraScriptedCamSubdividePathCurve(int16_t **ctrl, int16_t *out,
                                                     int32_t *count, int32_t depth);

    SfLgSVec left;
    SfLgSVec middle;
    SfLgSVec right;
    int16_t *ctrl[3];
    int32_t i;

    *out_count = 1;
    out[0] = points[0];
    for (i = 1; i < count - 1; i++) {
        iGameCameraScriptedCamGetMidPoint((const int16_t *)&points[i],
                                         (const int16_t *)&points[i - 1], (int16_t *)&left);
        left.pad = -1;
        middle = points[i];
        iGameCameraScriptedCamGetMidPoint((const int16_t *)&points[i + 1],
                                         (const int16_t *)&points[i], (int16_t *)&right);
        right.pad = -1;
        ctrl[0] = (int16_t *)&left;
        ctrl[1] = (int16_t *)&middle;
        ctrl[2] = (int16_t *)&right;
        out[(*out_count)++] = left;
        iGameCameraScriptedCamSubdividePathCurve(ctrl, (int16_t *)out, out_count, 0);
    }
    if (count >= 3)
        out[(*out_count)++] = right;
    out[(*out_count)++] = points[count - 1];
}

/* InterfaceAnimate: Steps the interface animation for the current mode through its 12-entry handler table, recursing for chained modes. */
uint8_t InterfaceAnimate(uint8_t *iface)
{


    extern uint8_t *gInterface[2];
    extern int32_t (*D_8010A4A0[12])(uint8_t *iface, int32_t current);
    extern uint8_t gMultiPlayerFlag;
    extern void iInterfaceAnimateMP(int32_t score);
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t mode = *(int32_t *)(iface + 96);
    uint8_t busy = 0;
    int32_t i;

    if (iface == 0) {
        int32_t any = 0;
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                any |= InterfaceAnimate(gInterface[i]);
        }
        return any;
    }
    if (*(int32_t *)(iface + 104) != 0) {
        for (i = 1; i < 12; i++) {
            if (i != mode)
                busy |= D_8010A4A0[i](iface, 0);
        }
        if (mode == 10 || mode == 11 || (*(int32_t *)(iface + 80) < 0 && *(int32_t *)(iface + 76) < 0)) {
            if (mode != 0)
                busy |= D_8010A4A0[mode](iface, 1);
        } else {
            busy = 1;
        }
        if (!busy) {
            *(int32_t *)(iface + 104) = 0;
            *(int32_t *)(iface + 100) = mode;
            if (*(SfAddress *)(iface + 108) != 0) {
                EGSDisplayQueueInterrupt(*(SfAddress *)(iface + 108), 1, 0);
                *(SfAddress *)(iface + 108) = 0;
            }
        }
        if (gMultiPlayerFlag) {
            int32_t a = *(int32_t *)(gInterface[0] + 40);
            int32_t b = *(int32_t *)(gInterface[1] + 40);
            if (a < b)
                a = b;
            iInterfaceAnimateMP(a);
        }
    }
    if (*(int32_t *)(iface + 32) != 0)
        iInterfaceUpdateBars(iface);
    return busy;
}

/* iCollisionGobjGetFaceBelow: Finds the collision face below an object by testing nearby faces with the bit-array helpers. */
int32_t iCollisionGobjGetFaceBelow(uint8_t *gobj, uint8_t **faceOut, int32_t *yOut, int32_t *distOut)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfBelowVector;
    typedef struct { int32_t count; SfBelowVector v[5]; } SfBelowPoly;
    auto inline uint8_t iBitArrayTestL(uint32_t *bits, int32_t index)
    {
        typedef struct { int32_t vx, vy, vz, pad; } SfBelowVector;
        typedef struct { int32_t count; SfBelowVector v[5]; } SfBelowPoly;
        extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfBelowVector *point, SfBelowPoly *poly, int32_t *y);
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    auto inline uint8_t iFaceHasVertexBelow(int16_t **verts, int32_t count, int32_t limit)
    {
        uint8_t below = 0;
        if (verts[0][1] <= limit || verts[1][1] <= limit || verts[2][1] <= limit || (count == 4 && verts[3][1] <= limit))
            below = 1;
        return below;
    }
    auto inline uint8_t iPointInPolyXZ(SfBelowVector *p, SfBelowPoly *poly)
    {
        uint32_t result;
        SfBelowVector *v = poly->v;
        int32_t i;
        int32_t next;
        int32_t n = poly->count;
        for (i = 0; i < n; i++) {
            int32_t ax, az;
            next = i + 1;
            if (next == n)
                next = 0;
            ax = v[i].vx;
            az = v[i].vz;
            if ((az - v[next].vz) * (p->vx - ax) + (v[next].vx - ax) * (p->vz - az) > 0) {
                result = 0;
                goto done;
            }
        }
        result = 1;
    done:
    #ifdef SF_PS1_MATCHING
        __asm__("" : "=&r"(result) : "0"(result) : "$2");
    #endif
        return result;
    }
    SfBelowVector pos;
    SfBelowPoly poly;
    int32_t y;
    uint8_t *coll;
    uint8_t *det;
    uint8_t *node;
    int32_t limit;
    int32_t found;
    int32_t i;
    int32_t d;
    SfBelowVector *pv;

    coll = *(uint8_t **)(gobj + 0xC);
    det = *(uint8_t **)(*(uint8_t **)(coll + 0x160) + 0x128);
    pos = *(SfBelowVector *)coll;
    pos.vx += *(int32_t *)(det + 0x30);
    pos.vy += *(int32_t *)(det + 0x34);
    found = 0;
    pos.vz += *(int32_t *)(det + 0x38);
    pos.vy -= *(int16_t *)(det + 0x14);
    *faceOut = 0;
    *distOut = 0x7FFFFFFF;
    *yOut = -32767;
    node = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x28);
    limit = pos.vy + 83;
    while (node) {
        uint8_t *face = node + 8;
        int32_t count = *(int32_t *)(node + 0x1C);
        int16_t **verts = (int16_t **)(node + 0x20);

        pv = poly.v;
        if (!(iBitArrayTestL((uint32_t *)(node + 0x1A), 0) && (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2)) &&
            (*(int16_t **)(node + 0x10))[1] >= 2048 && iFaceHasVertexBelow(verts, count, limit)) {
            poly.count = count;
            for (i = 0; i < poly.count; i++) {
                pv[i].vx = verts[i][0];
                pv[i].vy = verts[i][1];
                pv[i].vz = verts[i][2];
            }
            if (iPointInPolyXZ(&pos, &poly)) {
                uint8_t ok = EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, &poly, &y);

                d = pos.vy - y;
                if (ok && d >= -83 && d < *distOut) {
                    *faceOut = face;
                    found = 1;
                    *yOut = y;
                    *distOut = d;
                }
            }
        }
        node = *(uint8_t **)(node + 4);
    }
    *(int16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106) = *yOut;
    return found;
}
