#include "sf/recovered.h"

/* Claude overlay matcher round co11: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* INTERACTObjInit: INTERACT object init: creates the GOBJ when the model has a name, sets type 0x12 and the flag bits, then per interact type (11, 12, 0x6B, 0x77, 0x67, default) sets the animation/target state, the target health 0x7FFF or the target info (0x8012C7D8), and for type 0x31 on level 7 calls 0x8015E4E8. */
void INTERACTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t f0[8]; uint8_t f8; uint8_t f9; } *anim; uint8_t pad0c[0xc]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; } *obj, int32_t type, int32_t flags)
{
    struct GOI { int32_t def; uint8_t pad04[0x48]; };
    struct GMI { int32_t f0; uint8_t *name; uint8_t pad08[0xc]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int16_t gSysInfo;
    extern uint8_t D_8012C7D8[];
    extern void func_8015BB50(int16_t id, int32_t a);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);
    extern void func_8015E4E8(struct Gobj *obj, int32_t a);

    if (*gGMI[gGOI[obj->f2].def].name != 0)
        func_8015BB50(obj->f2, 0);
    obj->f26 = 0x12;
    obj->f1 = 0;
    obj->f0 &= 0xC3;
    if (type == 0xB) {
        if (flags & 1) {
            obj->anim->f9 = 0x40;
        } else {
            obj->anim->f8 |= 8;
            obj->target->f8 = 0x7FFF;
            obj->f0 |= 0x10;
        }
        obj->f1 = 0x18;
        TargetInitGobj(obj, D_8012C7D8, 0);
    } else if (type == 0xC) {
        TargetInitGobj(obj, D_8012C7D8, 0);
        obj->f24 |= 0x80;
    } else if (type == 0x6B) {
        obj->f1 = 0x1B;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x77) {
        obj->f1 = 0x19;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x67) {
        obj->f1 = 0x1F;
        obj->target->f8 = 0x7FFF;
    } else {
        if (*gGMI[gGOI[obj->f2].def].name != 0)
            obj->anim->f9 = 0x40;
        obj->target->f8 = 0x7FFF;
        if (type == 0x31 && gSysInfo == 7)
            func_8015E4E8(obj, 0x60);
    }
}

/* LIGHTObjInit: LIGHT object init: creates the GOBJ (type 4), flags the model master and animation, runs PathSetupEX, then per light type makes the maximum box and/or runs the blink setup (InitFunction_07D24) or marks the object, sets the target state, and makes the minimum box. */
void LIGHTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t pad00[8]; uint8_t f8; uint8_t f9; uint8_t fa; uint8_t fb; uint8_t pad0c[4]; struct Master { uint8_t pad00[0x28]; int32_t f28; } *master; uint8_t pad14[4]; int32_t f18; } *anim; uint8_t pad0c[4]; int32_t f10; uint8_t pad14[4]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; } *obj, int32_t type)
{
    extern uint8_t D_8012C7D8[];
    extern void func_8015BB50(int16_t id, int32_t a);
    extern void PathSetupEX(struct Gobj *obj, int32_t a);
    extern void ObjectMakeMaximumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void ObjectMakeMinimumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void InitFunction_07D24(struct Gobj *obj);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);

    func_8015BB50(obj->f2, 0);
    obj->f26 = 4;
    obj->f10 = 0;
    obj->anim->master->f28 |= 0x100000;
    obj->anim->f18 = 0;
    obj->anim->f9 = 0x17;
    obj->anim->fb |= 0x80;
    obj->f0 |= 0x12;
    obj->f0 &= 0x1E;
    obj->f1 &= 0x7F;
    PathSetupEX(obj, 0);
    obj->f24 &= 0x7F;
    if (type == 0x3F || type == 0x62 || type == 0x63 || type == 0x38 || type == 0x36 || type == 0x39) {
        obj->f24 |= 8;
        ObjectMakeMaximumBox(obj, 0x40, 0x40, 0x20);
        if (type == 0x38 || type == 0x39)
            InitFunction_07D24(obj);
    } else if (type == 0x37 || type == 0x80) {
        InitFunction_07D24(obj);
    } else if (type == 0x3B || type == 0x3C || type == 0x35) {
        obj->f24 |= 0x80;
    }
    if (type != 0x63 && type != 0x39 && type != 0x3E) {
        TargetInitGobj(obj, D_8012C7D8, 0);
    } else {
        obj->target->f8 = 0x7FFF;
        if (type == 0x3E) {
            obj->anim->f8 |= 8;
            obj->f0 &= 0xEF;
        }
    }
    ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x20);
}

/* EGSAnimCreateHMDCache: Builds the HMD frame cache: allocates the cache header and n entries (or uses the animation itself when n is 0, with the player's HMD as fallback model and a new root frame), and for each entry creates one frame per HMD node from the node's transposed rotation and translation, then links every frame to its parent node frame or the root. */
void EGSAnimCreateHMDCache(struct HmdHdr { int32_t f0; int32_t count; int32_t off; int32_t fc; struct HmdCache { int32_t count; struct HmdCacheEntry { int32_t f0; SfFrame **frames; SfAddress f8; uint8_t pad0c[0x30]; } *entries; } *cache; uint8_t pad14[0x10]; int32_t data[1]; } *hdr, struct HmdAnim { uint8_t pad00[0xc]; SfFrame *root; uint8_t pad10[8]; SfFrame **frames; uint8_t pad1c[8]; SfAddress f24; } *anim, int32_t n)
{
    struct HmdNode { int32_t size; uint8_t pad04[0xc]; int16_t r[3][3]; int16_t t[3]; uint8_t pad28[0x10]; int16_t parent; int16_t pad3a; SfFrame *frame; };
    struct PI8 { uint8_t pad[0x10]; struct PI10 { uint8_t pad[0x20]; struct HmdHdr *hdr; } *p10; };
    struct PI { uint8_t pad[8]; struct PI8 *p8; };
    extern struct PI *gPlayerInfoP __asm__("gPlayerInfo");
    extern void EGSFrameCreateWithNode(SfFrame **frame, int32_t a);
    extern int32_t func_801666F4(SfFrame *frame, SfFrame *parent);
    extern void EGSFrameSetMatrixParent(SfFrame *frame, SfSpMatrix *m);
    SfSpMatrix m;
    SfFrame *root;
    struct HmdCache *cache;
    struct HmdCacheEntry *entries;
    struct HmdNode *node;
    SfFrame **frames;
    int32_t i, j;

    cache = (struct HmdCache *)EGSMemMalloc(8);
    entries = (struct HmdCacheEntry *)EGSMemMalloc(n * sizeof(struct HmdCacheEntry));
    root = anim->root;
    if (n != 0) {
        cache->count = n;
        cache->entries = entries;
        hdr->cache = cache;
    }
    if (root == 0) {
        hdr = gPlayerInfoP->p8->p10->hdr;
        EGSFrameCreateWithNode(&root, 0);
    }
    for (i = 0; n != 0 ? i < n : i < 1; i++) {
        frames = (SfFrame **)EGSMemMalloc(hdr->count * 4);
        if (n != 0) {
            struct HmdCacheEntry *e = &entries[i];
            e->f0 = 0;
            e->frames = frames;
            e->f8 = EGSMemMalloc(hdr->count * 8);
        } else {
            anim->frames = frames;
            anim->f24 = EGSMemMalloc(hdr->count * 8);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            m.m[0][0] = node->r[0][0];
            m.m[1][0] = node->r[0][1];
            m.m[2][0] = node->r[0][2];
            m.m[0][1] = node->r[1][0];
            m.m[1][1] = node->r[1][1];
            m.m[2][1] = node->r[1][2];
            m.m[0][2] = node->r[2][0];
            m.m[1][2] = node->r[2][1];
            m.m[2][2] = node->r[2][2];
            m.t[0] = node->t[0];
            m.t[1] = node->t[1];
            m.t[2] = node->t[2];
            EGSFrameCreateWithNode(&frames[j], 0);
            node->frame = frames[j];
            EGSFrameSetMatrixParent(frames[j], &m);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            func_801666F4(frames[j], node->parent >= 0 ? frames[node->parent] : root);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
    }
}

/* iCmnFileStringTable: Common-file string table reader: for the common file reads up to 43 strings into the table at 0x801385D4 and up to 75 into the one at 0x80138554 (by the id read before each string), skipping the rest; otherwise stores the count at 0x8011F674 and keeps only the first string (0x8011F688). */
void iCmnFileStringTable(struct LevFile { int16_t count; int16_t pad; char *cursor; uint8_t common; } *file)
{
    extern char *D_801385D4[];
    extern char *D_80138554[];
    extern int32_t D_8011F674;
    extern char *D_8011F688;
    extern void iLevelDatGetShort(struct LevFile *file, int16_t *out);
    extern int32_t strlen(const char *s);
    auto inline void getstr(struct LevFile *f, char **out)
    {
        *out = f->cursor;
        f->cursor += strlen(f->cursor) + 1;
    }
    int16_t id;
    char *dummy;
    int32_t n, i;

    if (file->common == 0) {
        n = file->count > 43 ? 43 : file->count;
        for (i = 0; i < n; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, &D_801385D4[id]);
        }
        n = file->count > 75 ? 75 : file->count;
        for (; i < n; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, &D_80138554[id]);
        }
        n = file->count;
        for (; i < n; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, &dummy);
        }
    } else {
        D_8011F674 = file->count;
        for (i = 0; i < D_8011F674; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, i == 0 ? &D_8011F688 : &dummy);
        }
    }
}

/* iLevelLoadDatFileInit: Level data-file reader init: clears the tick/objective counters, runs PickupInitData, ObjectInitData and NPCInitData, then resets the texture animations, briefings, the objective and subobjective tables (mLevelObjectives), the 26-byte table at 0x8012B094, the init/SOLM/EOLM and ambient-object sound tables and the common string state. */
void iLevelLoadDatFileInit(void)
{
    struct TexAnim { int32_t f0; int32_t count; uint8_t pad08[0x54]; };
    struct Briefing { uint8_t pad00[0xc]; int32_t fc; uint8_t pad10[8]; };
    struct LevelObjectives {
        int32_t count; int32_t f04; int32_t f08; int32_t f0c; int32_t f10; int32_t f14; int32_t f18; int32_t f1c; int32_t f20; int32_t subcount;
        int32_t a[10]; int16_t b[10]; int16_t c[10]; uint8_t d[10]; uint8_t e[10]; uint8_t f[10]; uint8_t pad96[0x2a];
        int16_t x[6]; int16_t y[6]; uint8_t z[6]; uint8_t padde[0x1a];
        int32_t type[2]; int32_t num[2]; int32_t found[2]; int16_t ids[2][4]; uint8_t g[2]; uint8_t h[2];
    };
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern int32_t D_8011F580;
    extern int32_t mNextTickAllowMsgIncompleteObjectives;
    extern int32_t mLastTickAddedObjectives;
    extern struct TexAnim gTextureAnimations[];
    extern struct Briefing D_801282CC[];
    extern struct Briefing *gBriefings;
    extern struct LevelObjectives mLevelObjectives;
    extern struct LevelObjectives *gObjectives;
    extern uint8_t D_8012B094[];
    extern int32_t mLevelInitSounds;
    extern int32_t gLevelSOLMSounds;
    extern int32_t gLevelEOLMSounds;
    extern LevelSoundSet D_8016A3D0;
    extern int32_t InitGlobal_80168AE4;
    extern int32_t D_8011F674;
    extern char *D_8011F688;
    extern void PickupInitData(void);
    extern void ObjectInitData(void);
    extern void NPCInitData(void);
    int32_t i, j;

    gExeTick = 0;
    D_8011F580 = 0;
    mNextTickAllowMsgIncompleteObjectives = 0;
    mLastTickAddedObjectives = 0;
    PickupInitData();
    ObjectInitData();
    NPCInitData();
    for (i = 0; i < 8; i++)
        gTextureAnimations[i].count = 0;
    gBriefings = D_801282CC;
    for (i = 0; i < 2; i++)
        D_801282CC[i].fc = 0;
    gObjectives = &mLevelObjectives;
    for (i = 0; i < 10; i++) {
        mLevelObjectives.a[i] = -1;
        mLevelObjectives.b[i] = -1;
        mLevelObjectives.c[i] = -1;
        mLevelObjectives.d[i] = 0;
        mLevelObjectives.e[i] = 0;
        mLevelObjectives.f[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mLevelObjectives.num[i] = 0;
        mLevelObjectives.found[i] = 0;
        for (j = 0; j < 4; j++)
            mLevelObjectives.ids[i][j] = -1;
        mLevelObjectives.type[i] = -1;
        mLevelObjectives.g[i] = 0;
        mLevelObjectives.h[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        mLevelObjectives.x[i] = -1;
        mLevelObjectives.y[i] = -1;
        mLevelObjectives.z[i] = 0;
    }
    mLevelObjectives.count = 0;
    mLevelObjectives.subcount = 0;
    mLevelObjectives.f18 = 0;
    mLevelObjectives.f04 = 0;
    mLevelObjectives.f08 = 0;
    mLevelObjectives.f0c = 0;
    mLevelObjectives.f10 = 0;
    mLevelObjectives.f14 = -1;
    mLevelObjectives.f1c = 0;
    mLevelObjectives.f20 = 0;
    for (i = 0; i < 26; i++)
        D_8012B094[i] = 23;
    mLevelInitSounds = 0;
    gLevelSOLMSounds = 0;
    gLevelEOLMSounds = 0;
    D_8016A3D0.count = 0;
    for (i = 0; i < 8; i++) {
        D_8016A3D0.info.ids[i] = -1;
        D_8016A3D0.info.ids2[i] = -1;
        D_8016A3D0.info.a[i] = 0;
        D_8016A3D0.info.b[i] = 0;
    }
    InitGlobal_80168AE4 = 0;
    D_8011F674 = 0;
    *D_8011F688 = 0;
}
