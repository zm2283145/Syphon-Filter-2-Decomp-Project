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
