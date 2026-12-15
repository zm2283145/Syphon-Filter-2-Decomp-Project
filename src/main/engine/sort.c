#include "sf/recovered.h"

/* SortHMDs (SF2 US 0x8001984C, 3816 bytes; SYPHON.MAP name; SF3 SortHMDs 0x80019C10, SF1 0x800D0058): sort the frame's HMD
 * models - collect the visible ones (up to six) from the list, then fog/light each one and DoSortHMD it into its own ordering
 * table (infrared view: into a per-frame packet image), then hand the non-self models to the point-source lighting.
 * Ported from SF3 matcher main's exact SortHMDs (f8447029) with SF2's offsets; SF2 has no draw-move texture prim and runs the
 * non-bit-0 DoSortHMD on the scratchpad stack (SF_SCRATCHPAD_ASM_CALL4 + SF_LOAD_DELAY, include/sf/psx_inline.h).
 * Struct and field names are local guesses. FORCED MATCH (constructs marked FORCED and listed in forced_match): single-use
 * falloff temporary, dead init of the function-scope image index, fogStart reused as both loop indexes, single-use 'odd'
 * temporary that orders the DoSortHMD bit test before the count increment, a second min-helper shape (SfMinI), and __asm__
 * alias names for four externs recovered.h types differently. */

/* SortHMDs: sort the frame's HMD models into their ordering tables */
typedef struct SfHmdPos { uint8_t pad0[4]; int16_t r, g, b; int16_t level; uint8_t pad12[6]; int16_t fade; } SfHmdPos; typedef struct SfHmdInfo { uint8_t pad0[32]; void *hmd; void *hmdNear; uint32_t flags; } SfHmdInfo; typedef struct SfHmdObj { uint8_t pad0[8]; uint8_t flags8, flags9, flags10, flags11; void *matrix; SfHmdInfo *info; uint16_t id; uint8_t pad22[2]; void *p24; SfHmdPos *pos; uint8_t pad32[4]; void *p36; } SfHmdObj; typedef struct SfHmdList { SfHmdObj *obj; uint8_t pad4[4]; struct SfHmdList *next; } SfHmdList; typedef struct SfHmdCamera { uint8_t pad0[6]; uint16_t flags; uint8_t pad8; uint8_t sniper; uint8_t pad10[146]; SfHmdObj *self; } SfHmdCamera; typedef struct SfHmdOT { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } SfHmdOT; typedef struct SfHmdImage { uint8_t pad0[4]; uint32_t start; uint32_t cur; uint32_t base; uint32_t packets[6]; int32_t depth[6]; int32_t count; } SfHmdImage; typedef struct SfHmdPointSource { uint32_t active; uint8_t pad4[28]; SfHmdObj *obj; uint8_t pad36[8]; } SfHmdPointSource; typedef struct SfHmdText { char c[7]; } SfHmdText; typedef struct SfHmdOwner { uint8_t pad0[32]; uint8_t *info; } SfHmdOwner; extern uint32_t gTerrainFog; extern int32_t gFogFlag; /* FORCED: alias names - recovered.h declares these with other types */ extern SfHmdOwner **sh_gGobjArray __asm__("gGobjArray"); extern SfHmdOT sh_gOtbl[] __asm__("gOtbl"); extern void (*sh_mEGSHMDAnimationFinishedCallback)(void) __asm__("mEGSHMDAnimationFinishedCallback"); extern SfHmdList *contactList; extern int16_t bufferIndex; extern uint32_t GsOUT_PACKET_P; extern int32_t gPointSourceCount; extern SfHmdText lastMessage; extern int16_t D_8011EDA4; extern void *gHMDDLA; extern int32_t D_8011ED9C; extern uint8_t D_8011EDA6; extern int32_t gImagePtr; extern int32_t gInfraredMode; extern int32_t D_8011ED84; extern int32_t D_8011ED8C; extern uint32_t gImageSize; extern uint32_t D_8011ED88; extern SfHmdText D_8011EDA8; extern uint8_t gDLA_none[]; extern uint8_t D_8010C214[]; extern uint8_t lightVector[]; extern SfHmdImage gImages[]; extern SfHmdOT hmdOtbl[]; extern SfHmdObj *D_80122C60[]; extern int16_t D_80122C78[]; extern SfHmdObj *D_80122C84[]; extern uint32_t *D_80122E80[]; extern SfHmdPointSource D_801205E0[]; extern void InitImages(void); extern void EGSDisplaySetupGTE(void *matrix); extern int EGSDisplayOnScreen(int range, int limit); extern void InitPointSources(SfHmdCamera *camera); extern void GsClearOt(int offset, int point, SfHmdOT *ot); extern void GsSetFlatLight(int id, void *light); extern void DoSortHMD(void *hmd, int key, uint32_t *ot, SfHmdObj *obj); extern int sf_collision_gobj_clamp_by_mode_word(SfHmdOwner *gobj, int value, int offset); extern void GsSortOt(SfHmdOT *src, SfHmdOT *dst); extern void sf_func_80016778(SfHmdCamera *camera); static inline int SfMin(int a, int b) { if (a > b) a = b; return a; } static inline int SfClamp(int v, int lo, int hi) { if (v < lo) v = lo; return SfMin(v, hi); } /* FORCED: a second min helper shape (if/return) for the fog brightening adds (SF3: SfMin there differs widely) */ static inline int SfMinI(int a, int b) { if (a < b) return a; return b; } static inline int SfPos(int a) { int r = 0; if (r < a) r = a; return r; } extern uint8_t sh_SniperModeHasScope(SfHmdOwner *owner) __asm__("SniperModeHasScope"); void SortHMDs(SfHmdCamera *camera, SfHmdList *list, int otIndex)
{
/* Four-argument variant (SortHMDs' DoSortHMD). */
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_ASM_CALL4(fn, a, b, c, d)                              \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\t"     \
                      "move $7, %3\n\tjal " #fn "\n\t"                     \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (a), "r" (b), "r" (c), "r" (d)               \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_ASM_CALL4(fn, a, b, c, d) fn(a, b, c, d)
#endif
    /* FORCED: see the FORCED comments (falloff, index, fogStart, odd, SfMinI, extern aliases) */
    SfHmdObj *objs[6];
    int16_t depths[6];
    SfHmdObj *self;
    int n;
    int sniper;
    int fogStart;
    int start;
    int far;
    int range;
    int fogOn;
    uint32_t scrim;
    SfHmdOwner *owner;
    uint8_t noScope;
    uint8_t pointSources;
    int ot;
    void *hmd;
    int16_t sortOffset;
    uint8_t isSelf;
    uint16_t flags;
    int16_t r;
    uint8_t infrared;
    int16_t d;
    uint32_t fog;
    int k;
    SfHmdImage *image;
    int index;
    int falloff;
    int odd;

    fog = gTerrainFog;
    n = 0;
    fogStart = fog & 0xFFFF;
    start = fogStart;
    sniper = camera->sniper;
    self = camera->self;
    k = 0;
    if (sniper)
        start = fogStart + (fogStart >> 3);
    /* FORCED: single-use falloff temporary (orders the shift count before the 4096 constant; SF3 inline form: +4 bytes) */
    falloff = ((int)fog >> 16) - 1;
    fogOn = gFogFlag;
    scrim = 0;
    infrared = 0;
    pointSources = 0;
    far = start + ((4096 - start) >> falloff);
    range = far - start;
    owner = sh_gGobjArray[self->id & 0x3FF];
    image = 0;
    /* FORCED: dead init of the function-scope index - keeps 'index = gImagePtr' as a copy (retail 'move a0,v0') */
    index = 0;
    if (!sniper || (camera->flags & 0x200))
        pointSources = 1;
    D_8011EDA4 = 0;
    if (fogOn && range <= 0)
        fogOn = 0;
    noScope = !sh_SniperModeHasScope(owner);
    gHMDDLA = gDLA_none;
    D_8011ED9C = 0;
    if (camera->flags & 0x10)
        infrared = 1;
    if (list && camera->sniper)
        list = contactList;
    if (D_8011EDA6) {
        D_8011EDA6 = 0;
        InitImages();
    }
    if (camera->flags & 0x10) {
        index = gImagePtr++;
        if (gImagePtr == 5)
            gImagePtr = 0;
        image = &gImages[index];
        image->count = 0;
    }
    for (; list; list = list->next) {
        SfHmdObj *obj = list->obj;
        uint32_t oflags = obj->info->flags;
        if ((oflags & 0x400000) && obj->p24 && obj->p36 && !(obj->flags8 & 8) && !(oflags & 0x2000000)) {
            int16_t e;
            EGSDisplaySetupGTE(obj->matrix);
            e = EGSDisplayOnScreen(8000, 240);
            if (e >= 1001 && !sniper)
                e = EGSDisplayOnScreen(8000, 205);
            if (obj == self && (!owner->info[920] || ((camera->flags & 0x10) && gInfraredMode != 3)))
                e = 0;
            else if (e) {
                if (n >= 6)
                    n = 5;
                objs[n++] = obj;
                depths[k++] = e;
            } else
                obj->pos->fade = 100;
            if (obj == self)
                D_8011ED84 = e;
        }
        obj->flags8 &= 0xBF;
        obj->flags9 &= 0xDF;
    }
    if (!sniper && sh_mEGSHMDAnimationFinishedCallback)
        sh_mEGSHMDAnimationFinishedCallback();
    if (pointSources)
        InitPointSources(camera);
    /* FORCED: fogStart reused as the index of both later loops */
    for (fogStart = 0; fogStart < n; fogStart++) {
        SfHmdObj *obj = objs[fogStart];
        SfHmdInfo *info = obj->info;
        SfHmdPos *pos = obj->pos;
        int16_t g, b;
        int16_t level;
        uint32_t *otp;
        ot = fogStart * 4 + (sniper ? 2 : 0) + bufferIndex;
        hmd = info->hmd;
        d = depths[fogStart];
        flags = camera->flags;
        isSelf = obj == self;
        if (obj->flags10 & 1)
            pos->level = SfMin(pos->level + 1, 255);
        level = pos->level << 4;
        r = SfClamp(pos->r - level, 0, 2400);
        g = SfClamp(pos->g - level, 0, 2400);
        b = SfClamp(pos->b - level, 0, 2400);
        sortOffset = EGSDisplayHMDSortOffset((const uint8_t *)camera, (const uint8_t *)obj);
        pos->fade = 0;
        D_8011ED8C = 500;
        if (infrared)
            gte_ldbkdir(0, 3000, 0);
        else {
            if (fogOn && far < d && !sniper && !(obj->flags10 & 0x10)) {
                pos->fade = 100;
                continue;
            }
            if (fogOn && start < d) {
                int t = far - d;
                pos->fade = 100 - t * 100 / range;
                if (d >= 512 && info->hmdNear) {
                    int add;
                    D_8011ED8C = (SfPos(1024 - d) * 125 >> 7) * t / range;
                    add = 500 - D_8011ED8C;
                    if (add > 0) {
                        r = SfMinI(r + add, 4095);
                        g = SfMinI(g + add, 4095);
                        b = SfMinI(b + add, 4095);
                    }
                } else
                    D_8011ED8C = SfPos(1024 - d) * 125 >> 7;
                gte_ldbkdir(r * t / range, g * t / range, b * t / range);
            } else if (d >= 512 && info->hmdNear) {
                int add;
                D_8011ED8C = SfPos(1024 - d) * 125 >> 7;
                add = 500 - D_8011ED8C;
                if (add > 0) {
                    r = SfMinI(r + add, 4095);
                    g = SfMinI(g + add, 4095);
                    b = SfMinI(b + add, 4095);
                }
                gte_ldbkdir(r, g, b);
            } else
                gte_ldbkdir(r, g, b);
        }
        GsClearOt(0, 0, &hmdOtbl[ot]);
        if (info->hmdNear && d >= 1024 && noScope)
            hmd = info->hmdNear;
        if (flags & 0x10) {
            if (infrared) {
                scrim = GsOUT_PACKET_P;
                D_8011ED88 = image->base + gImageSize;
                if (image->count == 0) {
                    image->start = image->base;
                    GsOUT_PACKET_P = image->base;
                } else
                    GsOUT_PACKET_P = image->cur;
                image->packets[image->count] = GsOUT_PACKET_P;
                image->depth[image->count++] = d >> 2;
                if (obj == camera->self)
                    hmd = info->hmd;
                else
                    hmd = (void *)gInfraredModel;
            } else
                flags = (flags & 0xFFEF) | 0x8000;
        }
        if (d < 70) {
            if (isSelf && !(obj->flags11 & 0x20)) {
                if (d < 37) {
                    if (infrared) {
                        GsOUT_PACKET_P = scrim;
                        if (--image->count == 0)
                            image->start = 0;
                    }
                    continue;
                }
                obj->flags9 |= 0x20;
                flags |= 0x8000;
            }
        }
        GsSetFlatLight(1, isSelf ? lightVector : D_8010C214);
        otp = hmdOtbl[ot].org + 128;
        D_80122C60[D_8011EDA4] = obj;
        D_80122E80[D_8011EDA4] = otp;
        D_80122C78[D_8011EDA4] = d;
        /* FORCED: single-use temporary - the bit test load before the count increment (inline test: 3 insns scheduled differently) */
        odd = *(uint32_t *)hmd & 1;
        D_8011EDA4++;
        if (odd)
            DoSortHMD(hmd, (flags << 16) + d, otp, obj);
        else
            SF_SCRATCHPAD_ASM_CALL4(DoSortHMD, hmd, (flags << 16) + d, otp, obj);
        SF_LOAD_DELAY();
#undef SF_SCRATCHPAD_ASM_CALL4
        if (infrared) {
            image->cur = GsOUT_PACKET_P;
            if (image->cur - image->start > gImageSize)
                lastMessage = D_8011EDA8;
            GsOUT_PACKET_P = scrim;
        }
        if (!sniper && !isSelf)
            D_80122C84[D_8011ED9C++] = obj;
        {
            int z = (d >> 2) + sortOffset;
            if (z <= 0)
                z = 1;
            if (isSelf)
                z = sf_collision_gobj_clamp_by_mode_word(owner, z, -1);
            hmdOtbl[ot].point = z;
        }
        GsSortOt(&hmdOtbl[ot], &sh_gOtbl[otIndex]);
    }
    if (pointSources) {
        for (fogStart = 0; fogStart < D_8011ED9C; fogStart++) {
            int c = gPointSourceCount;
            if (c >= 10)
                break;
            D_801205E0[c].active = 0;
            gPointSourceCount = c + 1;
            D_801205E0[c].obj = D_80122C84[fogStart];
        }
        sf_func_80016778(camera);
    }
}

void EGSDisplayRegisterInfraredModel(SfAddress model)
{
    gInfraredModel = model;
}

void EGSDisplayRequestAnimateHMD(SfDisplayHmdRequestView *display)
{
    const SfDisplayHmdRequestStateView *state =
        (const SfDisplayHmdRequestStateView *)(uintptr_t)display->state_10;
    uint32_t flags = state->flags_28;

    if ((flags & 0x00400000u) && display->pointer_18 && display->pointer_24 &&
        !(display->flags_08 & 8u) && !(flags & 0x02000000u)) {
        EGSDisplayAnimateHMD(display);
    }
}

void EGSDisplayAnimateHMD(SfDisplayHmdRequestView *view)
{
    uint8_t *display = (uint8_t *)view;
    extern void EGSDisplayHAnimate(uint8_t *, uint8_t *, int);
    extern SfAddress gHADoneCallback;
    uint8_t *node = *(uint8_t **)(display + 32);
    uint8_t *obj;
    if (*(int *)(display + 24) && *(int *)(display + 36)) {
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int *)(obj + 40) == 0 || *(int *)(obj + 40) == 0x4000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        node = *(uint8_t **)((uint8_t *)view + 32);
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int *)(obj + 40) == 0x8000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        if (gHADoneCallback)
            ((void (*)(uint8_t *))gHADoneCallback)(display);
    }
}

/* EGSDisplayHAnimate: Advances a hierarchical animation stream: handles loop and end markers, fires the sequence callback, decodes the next frame and stops the animation when it ends. */
void EGSDisplayHAnimate(uint8_t *display, uint8_t *sq) {
    uint8_t *cur;
    uint8_t *def;
    uint8_t *base;
    int32_t tag;
    int32_t flags;
    int32_t (*cb)(uint8_t *, int32_t, int32_t);
    uint8_t *owner;
    /* Register hint: retail keeps the sequence pointer in s2 and the cursor in s1. */
    register uint8_t *seq __asm__("$18") = sq;

    owner = display;
    cur = *(uint8_t **)(seq + 0x10);
    def = *(uint8_t **)(*(uint8_t **)(display + 0x10) + 0x20);
    if ((cur[0] & 0xF0) != 0xF0) {
        return;
    }
    tag = cur[1];
    *(int32_t *)(seq + 0x14) = tag;
    if (tag == 0xFC && (*(int32_t *)(seq + 8) & 0x10000000)) {
        *(uint8_t **)(seq + 0x10) = *(uint8_t **)(seq + 0xC);
        cur = *(uint8_t **)(seq + 0x10);
        tag = cur[1];
        *(int32_t *)(seq + 0x14) = tag;
    }
    flags = *(int32_t *)(seq + 0x20);
    if ((flags & 0x04000000) && (flags & 0xFF) == tag) {
        cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
        if (cb != 0) {
            base = *(uint8_t **)(seq + 0xC);
            cb(display, tag | 0x04000000, *(int32_t *)(seq + 0x24));
            if (*(uint8_t **)(seq + 0xC) != base) {
                return;
            }
        }
    }
    cur += 2;
    cur = (uint8_t *)iEGSDisplayAnimateFromStream(cur + 2, (tag << 16) | *(int32_t *)(def + 4), owner, cur[1] | (cur[0] << 8));
    *(uint8_t **)(seq + 0x10) = cur;
    if (cur[1] != 0xFC) {
        return;
    }
    if ((*(int32_t *)(seq + 8) & 0x10000000) && --*(int32_t *)(seq + 0x2C) != 0) {
        if (*(int32_t *)(seq + 0x20) & 0x10000000) {
            cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
            if (cb != 0) {
                cb(display, 0x10000000, *(int32_t *)(seq + 0x24));
            }
        }
    } else {
        EGSDisplayHAStop(display, *(int16_t *)(seq + 4));
    }
}

void EGSDisplaySetGTEAmbient(int32_t red, int32_t green, int32_t blue)
{
    gte_ldbkdir(red, green, blue);
}

void EGSDisplayFixupMPC(uint8_t *model, uint32_t page, uint32_t palette)
{
    typedef struct {
        uint16_t uv0, clut, uv1, tpage;
        uint32_t trailing[2];
    } ModelPacket;
    register ModelPacket *packet __asm__("$12") = (ModelPacket *)(model + 36);
    register int32_t initialCount __asm__("$13");
    int32_t count;
    register uint32_t clutBits __asm__("$6");
    register uint32_t clut __asm__("$8");
    register uint32_t tpage __asm__("$9");

    initialCount = *(uint32_t *)(model + 8);
    __asm__("" : "=r"(packet), "=r"(initialCount) : "0"(packet), "1"(initialCount));
    clutBits = palette << 6;
    __asm__("" : "=r"(clutBits), "=r"(initialCount) : "0"(clutBits), "1"(initialCount));
    initialCount = (uint32_t)initialCount >> 2;
    __asm__("addi %0,%0,-1" : "=r"(initialCount) : "0"(initialCount));
    count = initialCount;
    goto packetBody;
    do {
        --count;
packetBody:
        clut = packet->clut;
        tpage = packet->tpage;
        __asm__("" : "=r"(clut), "=r"(tpage) : "0"(clut), "1"(tpage));
        clut = (clut & 0x3f) | clutBits;
        __asm__("" : "=r"(clut) : "0"(clut));
        packet->clut = clut;
        packet->tpage = (tpage & 0xffe0) | page;
        packet++;
        __asm__("" : "=r"(packet) : "0"(packet));
    } while (count);
    /* No live counter on exit: GCC may decrement it in the loop branch's delay slot. */
    __asm__("" : : : "$13");
}

/* SortDamage: SYPHON.MAP name (port of SF3's match). Sorts every active damage decal of gDamagePolys (60 records of
 * 56 bytes: four SVECTOR corners, active word at +32, four uv words at +40) into the ordering table of display buffer
 * 'buffer', using the current camera's 0x10 flag (+6 of a 480-byte camera) to pick the decal colour. */
void SortDamage(int buffer)
{
    typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
    typedef struct { int16_t v[4][4]; int32_t active; int32_t pad; uint32_t uv[4]; } DamagePoly;
    typedef struct { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[472]; } EGSCamera;
    extern DamagePoly gDamagePolys[60];
    extern GsOT gOtbl_v[] __asm__("gOtbl");
    extern EGSCamera gCameraArray_v[] __asm__("gCameraArray");
    extern uint16_t gCurrentCamera;
    extern void EGSDisplaySortDamage(void *poly, int flag, uint32_t *ot, uint32_t *uv);
    DamagePoly *d;
    int i;

    for (i = 0; i < 60; i++) {
        d = &gDamagePolys[i];
        if (d->active)
            EGSDisplaySortDamage(d, gCameraArray_v[gCurrentCamera].flags & 0x10, gOtbl_v[buffer].org, d->uv);
    }
}

int iFogEnd(int value)
{
    int lo = value & 0xffff;
    int shift = (value >> 16) - 1;
    if (value == 0)
        return 8192;
    return lo + ((4096 - lo) >> shift);
}

/* SortEMDs: save camera lighting, sort the visible sectors, then restore the
 * point sources. FORCED: local typed aliases and the constraints noted below. */
typedef struct SeMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SeMat; typedef struct SeFrame { SeMat matrix; } SeFrame; typedef struct SeSect { int16_t h0; int16_t id; } SeSect; typedef struct SeModel { uint8_t pad00[32]; SeSect *sect; SeSect *sectAlt; uint32_t flags; } SeModel; typedef struct SeCam SeCam; typedef struct SeAnim { uint8_t pad00[8]; uint8_t flags8; uint8_t pad09; uint8_t flags10; uint8_t flags11; SeFrame *frame; SeModel *model; uint8_t pad14[4]; SeCam *camera; } SeAnim; typedef struct SeMon { int32_t active; } SeMon; struct SeCam { SeFrame *frame; uint16_t projection; uint16_t flags; uint8_t pad08; uint8_t index; uint8_t pad0a[146]; SeMon *monitor; uint8_t pada0[157]; uint8_t visible[103]; SeAnim *gabe; }; typedef struct SeNode { void *data; void *prev; struct SeNode *next; } SeNode; typedef struct SeFl { uint8_t pad00[4]; uint32_t flags; uint8_t pad08[56]; uint8_t bits[4]; } SeFl; typedef struct SeOT { int32_t length; uint32_t *org; uint8_t pad08[12]; } SeOT; typedef struct SeVec { int32_t x, y, z, pad; } SeVec; typedef struct SeScratch { uint8_t pad000[1020]; int32_t cameraKey; } SeScratch; extern SeOT seOtbl[] __asm__("gOtbl"); extern int32_t gObjectFog, gTerrainFog, gFogFlag, D_8011EC7C, gFlashEffect, gPointSourceCount, gTerrSectorCount, D_8011EDB4; extern uint8_t *D_8011ECBC; extern uint8_t gGabeInCamera, D_8011EDB1; extern int16_t seSysInfo __asm__("gSysInfo"); extern SeNode *gFlashlightList; extern SeFrame gEGSIdentityMatrix; extern SeFrame *D_801205DC, *D_80120608; typedef struct SePos { uint16_t x, y, z; } SePos; extern SePos D_801205E8, D_80120614; extern int32_t iFogEnd(int32_t fog); extern SeAnim *seGetPointSector(SeCam *camera, SeVec *point) __asm__("EGSDisplayGetPointSector"); extern void EGSDisplaySetupGTE(SeFrame *frame); extern void SortDamage(int32_t sortBuffer); extern void seSetup(SeFrame *frame) __asm__("iegsDisplay_8001D98C"); extern int32_t EGSDisplayOnScreen(int32_t a, int32_t b); extern void seGetPosition(SeFrame *frame, SeFrame *relative, SeVec *pos) __asm__("EGSFrameGetPosition"); extern uint8_t EGSDisplaySectorOnScreen(SeModel *model); extern void seSortSector(SeSect *sect, uint32_t flags, uint32_t *ot, SeAnim *anim) __asm__("func_8001DA48"); extern void EGSDisplayRunAnimatedLights(uint32_t light); static inline int32_t SeBitTest(uint32_t *bits, int32_t index) { uint32_t tag = (uint32_t)bits & 3; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = index >> 5; uint32_t mask = 1u << (index & 0x1f); return bits[word] & mask; } }  void SortEMDs(SeCam *camera, SeNode *anims, int32_t sortBuffer)
{
    uint32_t lights[31];
    SeVec pt;
    SeVec pos;
    uint8_t first;
    int32_t objFog, objFogEnd, terrFogEnd, nLights;
    uint32_t *org;
    int32_t camSec, gabeSec, lod;
    uint16_t px, py, pz, qx, qy, qz;
    int32_t nSrc, maxDist;
    int32_t proj;
    SeFrame *frame;
    SeAnim *anim;
    SeNode *node;
    SeModel *model;
    SeAnim *sec;
    SeSect *sect;
    int32_t id;
    uint32_t flags;
    int32_t tilt, i;
    uint8_t ident, fogSet, onScreen;

    first = 1;
    objFogEnd = 0;
    nLights = 0;
    objFog = gObjectFog;
    frame = camera->frame;
    org = seOtbl[sortBuffer].org;
    if (camera->gabe)
        gabeSec = camera->gabe->model->flags & 0x20000;
    else
        gabeSec = 0;
    px = D_801205E8.x;
    maxDist = 2400;
    /* FORCED: keep the projection load between the distance spill and py. */
    proj = camera->projection;
    __asm__("" : "=r"(proj) : "0"(proj));
    py = D_801205E8.y;
    pz = D_801205E8.z;
    qx = D_80120614.x;
    qy = D_80120614.y;
    qz = D_80120614.z;
    nSrc = gPointSourceCount;
    if (proj > 42u)
        maxDist = 1600;
    for (tilt = 0; tilt < gTerrSectorCount; tilt++)
        camera->visible[tilt] = 0;
    D_8011ECBC = camera->visible;
    terrFogEnd = iFogEnd(gTerrainFog);
    terrFogEnd = (terrFogEnd >> 2) + terrFogEnd;
    D_8011EC7C = terrFogEnd;
    if (objFog)
        objFogEnd = iFogEnd(objFog);
    ((SeScratch *)0x1F800000)->cameraKey = (uint32_t)frame->matrix.t[0] + ((uint32_t)frame->matrix.t[2] << 16);
    {
        SeFrame *f = camera->frame;

        pt.x = f->matrix.t[0];
        pt.y = f->matrix.t[1];
        pt.z = f->matrix.t[2];
        pt.y = -pt.y;
    }
    sec = seGetPointSector(camera, &pt);
    if (sec)
        camSec = sec->model->flags & 0x20000;
    else
        camSec = 666;
    if (camera->index || (camera->monitor && !camera->monitor->active) || (camera->flags & 0x10))
        gGabeInCamera = 0;
    else
        gGabeInCamera = 1;
    {
        SeFrame *f = camera->frame;

        pt.x = f->matrix.m[0][2];
        pt.y = f->matrix.m[1][2];
        pt.z = f->matrix.m[2][2];
        pt.y = -pt.y;
    }
    tilt = abs(pt.y);
    if (seSysInfo == 0) {
        if (tilt < 1101) {
            if (tilt > 900)
                lod = 700;
            else
                lod = 384;
        } else
            lod = 1024;
    } else {
        if (tilt < 1401) {
            if (tilt < 1101) {
                if (tilt > 900)
                    lod = 384;
                else
                    lod = 256;
            } else
                lod = 512;
        } else
            lod = 1024;
    }
    if (camera->index == 0) {
        D_8011EDB4++;
        if (gFlashEffect > 0)
            gFlashEffect--;
    }
    for (; anims != 0; anims = anims->next) {
        /* FORCED: the duplicate cursor input keeps the list traversal in its retail register. */
        __asm__("" : : "r"(anims), "r"(anims));
        anim = anims->data;
        model = anim->model;
        fogSet = 0;
        if (!(model->flags & 0x1000000) || (anim->flags8 & 8))
            continue;
        flags = lod;
        D_8011EDB1 = 0;
        ident = anim->frame == &gEGSIdentityMatrix;
        if (!ident || gFlashlightList || first || gFlashEffect > 0) {
            if (first) {
                EGSDisplaySetupGTE(&gEGSIdentityMatrix);
                SortDamage(sortBuffer);
                first = 0;
            }
            seSetup(anim->frame);
            if (gFlashlightList)
                flags |= 0x80000000;
            if (gFlashEffect > 0)
                flags |= 0x40000000;
        }
        if (camera->flags & 0x10)
            flags = 0x200000C8;
        if (model->flags & 0x200000) {
            fogSet = 1;
            gFogFlag = 16383;
            D_8011EC7C = 8192;
        }
        if (!ident) {
            flags = (flags & 0xFFFF0000) | ((flags & 0xFFFF) << 1);
            if (model->flags & 0x40000) {
                seOtbl[sortBuffer].org = org + 64;
                D_8011EDB1 = 64;
            }
            if (objFog) {
                fogSet = 1;
                gFogFlag = objFog;
                D_8011EC7C = objFogEnd;
            }
            if (!(anim->flags10 & 0x20) && !EGSDisplayOnScreen(8000, 200))
                continue;
            if (anim->flags10 & 0x40) {
                seOtbl[sortBuffer].org = org + 18;
                D_8011EDB1 = 18;
            }
            if (anim->flags11 & 0x40) {
                seGetPosition(D_801205DC, anim->frame, &pos);
                D_801205E8.x = pos.x;
                D_801205E8.y = -pos.y;
                D_801205E8.z = pos.z;
                seGetPosition(D_80120608, anim->frame, &pos);
                gPointSourceCount = 2;
                D_80120614.x = pos.x;
                D_80120614.y = -pos.y;
                D_80120614.z = pos.z;
            }
        } else if ((model->flags & 0x40000) || (camSec == gabeSec && camSec != 666 && camSec != (model->flags & 0x20000))) {
            seOtbl[sortBuffer].org = org + 18;
            D_8011EDB1 = 18;
        }
        seSetup(anim->frame);
        if (nLights < 31)
            lights[nLights++] = (uint32_t)model->sect;
        onScreen = EGSDisplaySectorOnScreen(model);
        if (anim->flags10 & 4)
            sect = model->sectAlt;
        else
            sect = model->sect;
        id = model->sect->id;
        if (ident && gFlashlightList) {
            SeNode *n;

            for (n = gFlashlightList; n != 0; n = n->next) {
                SeFl *fl = n->data;

                fl->flags &= ~4;
                if ((fl->flags & 2) && !SeBitTest((uint32_t *)fl->bits, id))
                    fl->flags |= 4;
            }
        }
        if (!(sect->id == 240 && anim->camera != camera) && (ident || onScreen))
            seSortSector(sect, flags, (onScreen || maxDist < tilt) ? seOtbl[sortBuffer].org : 0, anim);
        seOtbl[sortBuffer].org = org;
        if (fogSet) {
            D_8011EC7C = terrFogEnd;
            gFogFlag = gTerrainFog;
        }
        if (!ident) {
            seSetup(&gEGSIdentityMatrix);
            if (anim->flags11 & 0x40) {
                D_801205E8.x = px;
                D_801205E8.y = py;
                D_801205E8.z = pz;
                D_80120614.x = qx;
                D_80120614.y = qy;
                D_80120614.z = qz;
                gPointSourceCount = nSrc;
            }
        }
    }
    if (camera->index == 0 && (D_8011EDB4 & 1)) {
        for (i = 0; i < nLights; i++)
            EGSDisplayRunAnimatedLights(lights[i]);
    }
    /* FORCED: retain the original temporary-register allocation. */
    __asm__ volatile("" : : : "$13", "$14", "$15");
}
