#include "sf/recovered.h"

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* iTextAnimateStringColor: Steps each string entry's RGB toward the fade target by one eighth of the remaining difference per call, or by one unit once the difference is below eight. */
void iTextAnimateStringColor(void *f_arg)
{
    typedef struct {
        uint8_t pad[4];
        uint8_t r, g, b;
        uint8_t pad2[9];
    } FadeEntry;
    typedef struct {
        FadeEntry *ents;
        uint8_t p[8];
        uint16_t n;
        uint8_t p2[2];
        uint8_t r, g, b;
    } FadeState;
    FadeState *f = f_arg;

    int32_t i;
    FadeEntry *e;
    int32_t dr, dg, db;

    for (i = 0, e = f->ents; i < f->n; i++, e++) {
        dr = f->r; dr -= e->r; dr /= 8;
        dg = f->g; dg -= e->g; dg /= 8;
        db = f->b; db -= e->b; db /= 8;
        if (dr != 0) e->r += dr;
        else if (e->r < f->r) e->r++;
        else if (e->r > f->r) e->r--;
        if (dg != 0) e->g += dg;
        else if (e->g < f->g) e->g++;
        else if (e->g > f->g) e->g--;
        if (db != 0) e->b += db;
        else if (e->b < f->b) e->b++;
        else if (e->b > f->b) e->b--;
    }
}

/* ObjectBeamLightConsider: Places a beam light 0x1C0 units along the facing of its light carrier, averaging the two
 * linked objects' positions when both are alive, and attaches it to the holder's frame. */
void ObjectBeamLightConsider(void *gobj_arg)
{
    typedef struct SfBlVec { int32_t x, y, z; } SfBlVec;
    typedef struct SfBlFrame { uint8_t pad_0[4]; int16_t sx; uint8_t pad_6[4]; int16_t sy; uint8_t pad_c[4]; int16_t sz; uint8_t pad_12[2]; int32_t x, y, z; } SfBlFrame;
    typedef struct SfBlNode { uint8_t pad_0[12]; SfBlFrame *frame; uint8_t pad_10[16]; void *parent; } SfBlNode;
    typedef struct SfBlHealth { uint8_t pad_0[8]; int16_t health; } SfBlHealth;
    typedef struct SfBlGobj { uint8_t flags; uint8_t pad_1; int16_t id; uint8_t pad_4[4]; SfBlNode *node; uint8_t pad_c[12]; SfBlHealth *healthInfo; } SfBlGobj;
    typedef struct SfBlLight { SfBlGobj *gobj; union { int16_t idx; int32_t flags; } u; } SfBlLight;
    typedef struct SfBlInfo { uint8_t pad_0[36]; SfBlLight *light; uint8_t pad_28[8]; int32_t lightGobj; uint8_t pad_34[20]; int16_t target; uint8_t pad_4a[2]; } SfBlInfo;
    extern SfBlInfo *sfBlInfo __asm__("gameObjectsInfo");
    extern SfBlGobj **sfBlGobjs __asm__("gGobjArray");
    extern int32_t gExploDir[];
    extern void ObjectBeamSetFlashlightParams(SfBlGobj *gobj, int32_t mode);
    extern void EGSFrameRemoveNode(SfBlNode *node);
    extern void sfBlSetPosition(SfBlNode *node, int32_t a, SfBlVec *pos) __asm__("EGSFrameSetPosition");
    extern void EGSFrameSetOrientation(SfBlNode *node, int32_t a, int32_t *rot, int32_t b);
    extern void EGSFrameAddNode(SfBlNode *node, SfBlFrame *parent);
    SfBlGobj *gobj = gobj_arg;

    SfBlLight *light = sfBlInfo[gobj->id].light;
    int16_t idx = light->u.idx;
    int32_t target = sfBlInfo[gobj->id].target;
    uint8_t single;
    SfBlGobj *holder;
    SfBlGobj *other = 0;
    SfBlFrame *f;
    SfBlVec pos;
    SfBlVec at;
    SfBlVec dir;
    SfBlVec step;

    single = 1;
    if (idx != -1)
        holder = sfBlGobjs[idx];
    else
        holder = 0;
    if (target != -1) {
        other = sfBlGobjs[target];
        if (gobj->healthInfo->health > 0) {
            if (other->healthInfo->health > 0)
                single = 0;
        } else if (other->healthInfo->health > 0) {
            gobj = other;
        } else {
            if (holder != 0) {
                holder->flags &= ~2;
                sfBlInfo[holder->id].lightGobj = 0;
            }
            return;
        }
    } else if (gobj->healthInfo->health <= 0) {
        if (holder != 0) {
            holder->flags &= ~2;
            sfBlInfo[holder->id].lightGobj = 0;
        }
        return;
    }
    f = gobj->node->frame;
    pos.x = f->x;
    pos.y = f->y;
    pos.z = f->z;
    pos.y = -pos.y;
    if (single) {
        ObjectBeamSetFlashlightParams(gobj, 1);
    } else {
        ObjectBeamSetFlashlightParams(gobj, 2);
        {
            SfBlFrame *f2 = other->node->frame;
            SfBlVec p2;
            SfBlVec sum;

            p2.x = f2->x;
            p2.y = f2->y;
            p2.z = f2->z;
            p2.y = -p2.y;
            sum.x = pos.x + p2.x;
            sum.y = pos.y + p2.y;
            sum.z = pos.z + p2.z;
            pos.x = sum.x / 2;
            pos.y = sum.y / 2;
            pos.z = sum.z / 2;
        }
    }
    f = sfBlGobjs[sfBlInfo[gobj->id].lightGobj]->node->frame;
    dir.x = f->sx;
    dir.y = f->sy;
    dir.z = f->sz;
    dir.y = -dir.y;
    step.x = EGSMathFIXMul(dir.x, 0x1C0);
    step.y = EGSMathFIXMul(dir.y, 0x1C0);
    step.z = EGSMathFIXMul(dir.z, 0x1C0);
    at.x = pos.x + step.x;
    at.y = pos.y + step.y;
    at.z = pos.z + step.z;
    if (light->gobj->node->parent)
        EGSFrameRemoveNode(light->gobj->node);
    sfBlSetPosition(light->gobj->node, 0, &at);
    EGSFrameSetOrientation(light->gobj->node, 0, gExploDir, 0);
    light->u.flags |= 0x10000;
    if (holder != 0) {
        sfBlInfo[holder->id].lightGobj = (int32_t)light->gobj;
        EGSFrameAddNode(light->gobj->node, holder->node->frame);
    }
}

/* iDrawCrossbowCursor: Draws the crossbow aiming cursor and its range markers, scaled from the interface size. */
void iDrawCrossbowCursor(uint8_t *iface, int32_t *scr, int32_t unused, int32_t size)
{

    auto inline int32_t sfDcMax(int32_t a, int32_t b);
    inline int32_t sfDcMax(int32_t a, int32_t b)
    {
        return a > b ? a : b;
    }

    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1; } SfDcF;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col0; uint32_t xy0; uint32_t col1; uint32_t xy1; } SfDcG;
    extern int32_t gInfraredMode;
    SfDcF *t = (SfDcF *)(iface + 3272);
    SfDcG *p = (SfDcG *)(iface + 5192);
    int32_t i;
    int32_t d;
    int32_t r;
    int32_t a;
    int32_t x;
    int32_t y;
    uint32_t xy;
    int32_t sz;
    uint8_t b;

    for (i = 11; i >= 4; i--) {
        t[i].xy0 = t[i - 4].xy0;
        t[i].xy1 = t[i - 4].xy1;
        t[i].col = ((t[i - 4].col >> 1) & 0x7F7F7F) | 0x40000000;
        t[i].size = t[i - 4].size + 4;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    for (i = 3; i >= 0; i--) {
        t[i].xy0 = p[i].xy0;
        t[i].xy1 = p[i].xy1;
        t[i].size = p[i].size + 4;
        t[i].col = (p[i].col1 & 0xFFFFFF) | 0x40000000;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    if (scr[2] > 0 && *(int32_t *)(iface + 84) >= 0) {
        d = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 224) + 4);
        if (scr[2] <= d)
            r = 12;
        else if (scr[2] >= d * 2)
            r = 8;
        else {
            r = d * 12 / scr[2];
            r = sfDcMax(r, 8);
        }
        sz = (scr[2] >> 3) + size - 18;
        xy = *(uint16_t *)&scr[0] | (*(uint16_t *)&scr[1] << 16);
        sz = sz < 0 ? 0 : sz;
        for (i = 0; i < 4; i++) {
            a = rand() & 0xFFF;
            x = rcos(a) * r / 16384;
            y = rsin(a) * r / 20480;
            p[i].xy0 = xy;
            p[i].xy1 = (uint16_t)(scr[0] + x) | ((scr[1] + y) << 16);
            a = rand() & 31;
            if (gInfraredMode == 0) {
                p[i].col0 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0xE0) | 0x50000000;
                p[i].col1 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0x80);
            } else {
                b = a + 16;
                p[i].col0 = (b << 16) | (((a + 0xE0) & 0xFF) << 8) | b | 0x50000000;
                p[i].col1 = (b << 16) | (((a + 0x80) & 0xFF) << 8) | b;
            }
            p[i].size = sz;
            ((uint8_t *)&p[i].col0)[3] |= 2;
        }
    } else {
        for (i = 0; i < 4; i++) {
            p[i].xy1 = 0x04000400;
            p[i].xy0 = 0x04000400;
        }
    }
}

/* iMovementGobjLean: Leans the object toward its velocity, clamping the target to +/-0xC16C1. Retail stores the
 * unclamped value twice (delay slot and the in-range else arm), so the else arm repeats the real assignment. */
void iMovementGobjLean(struct LeanGObj *lg) {
    typedef struct { int32_t vx, vy, vz, pad; } LVEC;
    typedef struct { int32_t a, b; } LeanPair;
    typedef struct LeanObj {
        uint8_t _0[0x20];
        LVEC p20;
        uint8_t _30[0x50];
        LVEC p80;
        uint8_t _90[0x10];
        LVEC pA0;
        uint8_t _B0[0x40];
        int32_t fF0;
        int32_t fF4;
        int32_t fF8;
        uint8_t _FC[0x58];
        int32_t f154;
    } LeanObj;
    typedef struct LeanGObj {
        int32_t _0[3];
        LeanObj *LeanObj;
        uint32_t flags;
    } LeanGObj;
    typedef struct LeanInfo { uint8_t _0[0xC]; uint8_t type; } LeanInfo;
    extern LVEC D_8010A7BC;
    extern void EGSMath_VectorModulus(LVEC *, LeanPair *);
    #define OBJ_FLAG(g, n) ({ uint32_t _p = (uint32_t)(g)->flags; int32_t _b = (n); if (_p & 3) { _b = (_p & 3) * 8 + (n); _p &= ~3; } ((uint32_t *)_p)[_b >> 5] & (1 << (_b & 31)); })

    LVEC pos;
    LVEC tgt;
    LVEC p;
    LeanPair ang;
    LVEC vel;
    LeanPair lim;
    LVEC d;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    tgt = D_8010A7BC;
    if (((LeanInfo *)lg->flags)->type != 0x11) {
        pos = lg->LeanObj->p80;
        pos.vx <<= 12;
        pos.vy <<= 12;
        pos.vz <<= 12;
        if (testBit((uint32_t *)lg->flags, 3) && ((LeanInfo *)lg->flags)->type == 1 && !(lg->LeanObj->f154 & 0x80)) {
            p = lg->LeanObj->p20;
            p.vy = 0;
            EGSMath_VectorModulus(&p, &ang);
            if (pos.vz > 0x4FA4F ? ang.a >= 0x3321 : ang.a > 0xB320) {
                vel = lg->LeanObj->pA0;
                lim.a = -vel.vy * 4;
                if (lim.a > 0xC16C1) lim.a = 0xC16C1;
                else if (lim.a < -0xC16C1) lim.a = -0xC16C1;
                else lim.a = -vel.vy * 4;
                tgt.vz = lim.a - pos.vz;
                tgt.vz = tgt.vz / 8;
                goto done;
            }
        }
        tgt.vz = -(pos.vz / 2);
    done:
        vel = lg->LeanObj->pA0;
        tgt.vx = -(pos.vx + vel.vx) / 2;
        d.vx = tgt.vx - vel.vx;
        d.vy = tgt.vy - vel.vy;
        d.vz = tgt.vz - vel.vz;
        d.vy = 0;
        lg->LeanObj->fF0 += d.vx;
        lg->LeanObj->fF4 += d.vy;
        lg->LeanObj->fF8 += d.vz;
    }
}

/* ParticleFloorObjDispatch: Message handler for particle floor objects: messages 16/17 set or clear the particle floor
 * override height from the object, 39/40 read and write its flag byte, and init (2) creates the virtual object. */
void ParticleFloorObjDispatch(void *msg_arg)
{
    typedef struct {
        uint16_t type;
        uint16_t pad2;
        int32_t sender;
        int32_t id;
        int32_t data;
        uint8_t *gobj;
    } PfoMsg;
    extern int32_t sf_particle_find_floor_override_8011f7c8;
    extern void VIRTUALObjInit(uint8_t *info, int32_t id, int32_t cls);
    PfoMsg *msg = msg_arg;

    uint8_t *base = gameObjectsInfo;
    int16_t sid = msg->id;
    uint8_t *info = base + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = base[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (!(info[36] & 4)) {
            sf_particle_find_floor_override_8011f7c8 = *(int32_t *)(msg->gobj + 8) - (*(int32_t *)(msg->gobj + 56) >> 1);
            info[36] |= 4;
        }
    } else if (msg->type == 17) {
        if (info[36] & 4) {
            sf_particle_find_floor_override_8011f7c8 = 0x80000001;
            info[36] &= ~4;
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        int32_t v = *(int32_t *)msg->data;

        info[36] = v;
        if (v & 4)
            info[36] = v & ~4;
    } else if (msg->type == 2) {
        VIRTUALObjInit(obj, id, cls);
    }
}

/* iUseSetUseString: Builds the use prompt for an action slot from the use and locked-string tables and posts it as an interface marker for the owning player. */
void iUseSetUseString(int32_t arg0, struct SfUssAct *act, int32_t arg2, int32_t arg3) {
    typedef struct { uint8_t pad0[0x2A]; uint8_t kind; uint8_t pad2B[0x1D]; int16_t link; int16_t sub; } Ent;
    struct SfUssAct { union { int32_t flags; struct { uint8_t fb; uint8_t f1; int16_t ent; } s; } u; uint8_t pad4[0x22]; uint8_t type; };
    typedef struct SfUssAct Act;
    typedef struct { int16_t f0; int16_t id; } Who;
    typedef struct { int32_t n; int32_t slot[(0x55C - 0x2EC) / 4]; } Sub;
    typedef struct { int32_t h; uint8_t pad4[0x2E4]; Sub sub; } Plr;
    #define GOI ((Ent *)gameObjectsInfo)
    extern int32_t D_8011F2EC;
    extern uint8_t gMultiPlayerFlag;
    extern Who *gPlayerInfo;
    extern Who *sf_gPlayer2Info;
    extern Plr D_8012A64C[];
    void *StringSetUseMsg(int32_t a, int32_t b, int32_t c);
    void *iUseCheckLockedStringTable(int32_t k, int32_t s);
    void *iUseCheckUseStringTable(int32_t k, int32_t a, int32_t s);
    int32_t strlen(void *p);
    int32_t InterfaceAddMarker(int32_t h, Act *a, void *p, int32_t m);

    void *res;
    int32_t ent;
    int32_t type;
    int32_t kind;
    int16_t link;
    int32_t side;
    Sub *q;

    ent = act->u.s.ent;
    type = act->type;
    kind = GOI[ent].kind;
    res = 0;
    if (type != 10 || kind == 0x49) {
        if (type != 12 || !((act->u.flags & 0xA) == 0xA)) {
            if (type != 8 || !(act->u.s.fb & 0x10)) {
                res = iUseCheckUseStringTable(kind, arg2, GOI[ent].sub);
            } else {
                res = iUseCheckLockedStringTable(kind, GOI[ent].sub);
            }
        } else {
            res = &D_8011F2EC;
        }
    } else {
        link = GOI[ent].link;
        if (link != -1 && GOI[link].kind == 0x49) {
            res = &D_8011F2EC;
        }
    }
    if (res == 0) {
        res = StringSetUseMsg(arg0, ent, arg2);
    }
    side = 0;
    if (arg0 != gPlayerInfo->id) {
        if (gMultiPlayerFlag != 0) {
            side = -1;
            if (arg0 == sf_gPlayer2Info->id) {
                side = 1;
            }
        } else {
            side = -1;
        }
    }
    q = &D_8012A64C[side].sub;
    q->slot[arg3] = strlen(res) != 0 ? InterfaceAddMarker(D_8012A64C[side].h, act, res, -1) : -1;
}

/* SaveRestoreContinue: Restores the level state saved at the last continue point: weapons, objectives, hotbox and generator state, object flags and fog. */
int32_t SaveRestoreContinue(void)
{
    extern uint8_t mLevelData[];
    extern int32_t srcContinueFlag __asm__("gContinueLevel");
    extern uint8_t *gObjectives;
    extern uint8_t **gPlayerCameraF8;
    extern uint8_t *gLevData;
    extern uint8_t *gLevData2;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *D_8012A64C;
    extern int32_t srcExeTick __asm__("gExeTick");
    extern uint8_t *gbfHotboxOn;
    extern int32_t initAllocLength_8011F24C;
    extern int32_t gLevelGameObjCount;
    extern uint8_t **srcGobjs __asm__("gGobjArray");
    extern int32_t gNPCGeneratorCount;
    extern uint16_t *generatorInfo;
    extern int32_t gTerrainFog;
    extern int32_t sf_save_word_f9cc[1];
    extern uint8_t D_801150E8[];
    extern uint32_t D_8011F2F8;
    extern int32_t WeaponRestoreSaveInfo(int16_t *data);
    extern int32_t SavePlayerRestore(void);
    extern void TerrainFuckWithMyHead(uint8_t *player, uint8_t *a, uint8_t *b, int32_t c);
    extern void JoystickCameraRequestCutToBehind(uint8_t *player);
    extern void InterfaceCountdownReset(uint8_t *marker, int32_t value);
    extern void srcBitCopy(uint8_t *dst, uint8_t *src, int32_t count) __asm__("EGSMiscBitCopy");
    extern void srcPost(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7) __asm__("SysPostMessage");
    extern void ScriptRestore(int32_t *data);
    extern void TerrainReplaceVram(uint8_t *pages);
    auto inline int32_t srcBitTest(uint32_t *bits, int32_t index);
    inline int32_t srcBitTest(uint32_t *bits, int32_t index)
    {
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

    int16_t *sol;
    int16_t *rec;
    uint8_t *gobj;
    int32_t i;

    if (srcContinueFlag == 0)
        return 0;
    WeaponRestoreSaveInfo((int16_t *)(mLevelData + 0xF50));
    SavePlayerRestore();
    if (gObjectives != 0) {
        *(int32_t *)(gObjectives + 0x4) = *(int32_t *)(mLevelData + 0xC);
        *(int32_t *)(gObjectives + 0x8) = *(int32_t *)(mLevelData + 0x10);
        *(int32_t *)(gObjectives + 0xC) = *(int32_t *)(mLevelData + 0x14);
        *(int32_t *)(gObjectives + 0x10) = *(int32_t *)(mLevelData + 0x18);
        *(int32_t *)(gObjectives + 0x14) = *(int32_t *)(mLevelData + 0x1C);
        *(int32_t *)(gObjectives + 0x1C) = *(int32_t *)(mLevelData + 0x20);
        *(int32_t *)(gObjectives + 0x20) = *(int32_t *)(mLevelData + 0x24);
    }
    *(int16_t *)(*gPlayerCameraF8 + 0x1A0) = *(int32_t *)(gLevData + 0x8C) = mLevelData[2];
    TerrainFuckWithMyHead(gPlayerInfo[0], mLevelData + 0x44, mLevelData + 0x34, mLevelData[2]);
    JoystickCameraRequestCutToBehind(gPlayerInfo[0]);
    rec = (int16_t *)(mLevelData + 0x1E0);
    InterfaceCountdownReset(D_8012A64C, *(int32_t *)(mLevelData + 0x28));
    sol = (int16_t *)(mLevelData + 0x5F0);
    srcExeTick = *(int32_t *)(mLevelData + 0x30);
    srcBitCopy(gbfHotboxOn, mLevelData + 0x11C, initAllocLength_8011F24C);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gobj = srcGobjs[i];
        if (gobj != 0) {
            if (!srcBitTest((uint32_t *)(mLevelData + 0x140), i))
                *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = -1;
            if (srcBitTest((uint32_t *)(mLevelData + 0x190), i))
                gobj[0x27] &= ~2;
            else
                gobj[0x27] |= 2;
        }
        if (gobj[0x26] == 2) {
            if (*sol == i) {
                srcPost(0x28, 5, 0xFFFE, i, sol + 2, 0, 0, 0);
                sol += 12;
            } else
                srcPost(0x28, 5, 0xFFFE, i, D_801150E8, 0, 0, 0);
        } else if (*rec == i) {
            srcPost(0x28, 5, 0xFFFE, i, rec + 2, rec + 1, 0, 0);
            rec += 4;
        } else
            srcPost(0x28, 5, 0xFFFE, i, &D_8011F2F8, &D_8011F2F8, 0, 0);
    }
    for (i = 0; i < gNPCGeneratorCount; i++)
        generatorInfo[i * 8] = ((uint16_t *)(mLevelData + 0x54))[i];
    for (i = 0; i < 1; i++)
        sf_save_word_f9cc[i] = ((int32_t *)(mLevelData + 0x1040))[i];
    gLevData2[0x2C] = mLevelData[0x188C];
    ScriptRestore((int32_t *)(mLevelData + 0x1044));
    TerrainReplaceVram(mLevelData + 0x1894);
    gTerrainFog = *(int32_t *)(mLevelData + 0x1890);
    return 1;
}

/* sf_func_80013E9C: Walks the display object table under the world-to-screen transform, skips entries by pass mode
 * and distance, sets up each animated face and draws it; single-player entries failing the view test are culled. */
uint16_t sf_func_80013E9C(uint8_t mode, int32_t arg) {
    extern uint8_t *GsOUT_PACKET_P;
    typedef struct { uint32_t flags; uint8_t p4[3]; uint8_t b7; } DotModel;
    typedef struct { DotModel *m; uint8_t type; uint8_t p5; int16_t dist; uint8_t p8[8]; int32_t arg; uint32_t *p14; int32_t p18; uint32_t flags; } DotObj;
    typedef struct { int32_t a, b, c, d; } DotPair;
    typedef struct { int32_t a, b; int32_t *p; int32_t c, d, e; int32_t rest[4]; } DotOut;
    extern uint32_t D_8011F4D8;
    extern uint32_t D_8011ECC8;
    extern DotObj D_80121340[];
    void PushMatrix(void);
    void PopMatrix(void);
    void EGSDisplaySetupTransformWorldToScreen(int32_t a);
    void iLOSSetupAnimFace(DotPair *in, DotOut *out);
    uint8_t func_80018524(DotOut *out, int32_t a, int32_t b);
    void iegsDisplay_800D59CC(DotObj *o, int32_t a);

    uint8_t *start = GsOUT_PACKET_P;
    DotPair in;
    DotOut out;
    DotObj *o;
    int32_t type;
    uint32_t i;
    int32_t f;

    out.p = &out.c;
    PushMatrix();
    EGSDisplaySetupTransformWorldToScreen(arg);
    for (i = 0; i < D_8011F4D8; i++) {
        o = &D_80121340[i];
        type = o->type;
        if (D_8011ECC8) break;
        if (type != 3 && (mode % 2)) continue;
        if ((mode == 0) & (type == 3)) continue;
        if (o->dist < 200 && !(o->flags & 0x80)) {
            f = 0;
            in.a = (int32_t)o->p14;
            in.b = o->p18;
            iLOSSetupAnimFace(&in, &out);
            if (!(o->m->b7 & 8)) out.e = 3;
            if (*o->p14 & 0x200000) f = 1;
            if (!gMultiPlayerFlag && !func_80018524(&out, arg, f)) {
                o->m->flags &= 0xFFFFFF;
                continue;
            }
        }
        iegsDisplay_800D59CC(o, o->arg);
    }
    PopMatrix();
    return (uint32_t)(GsOUT_PACKET_P - start) / 40;
}
