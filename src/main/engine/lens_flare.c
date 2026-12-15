#include "sf/recovered.h"

/* EGSLensFlareAddLightSourceToCamera: SYPHON.MAP name; stores the light in the first free slot of the camera flare list (unless already present), sizes it from the square root of its distance (at least 1920) and links it. gcc-2.7.2-psx. */
void EGSLensFlareAddLightSourceToCamera(uint8_t *camera, uint8_t *light_)
{
    typedef struct SfFlareLight {
        int32_t id_00;
        uint16_t distance_04;
        uint16_t pad_06;
        int16_t size_08;
        uint16_t flags_0a;
    } SfFlareLight;
    extern int32_t SquareRoot0(int32_t value);
    SfFlareLight *light = (SfFlareLight *)light_;
    SfFlareLight *found;
    SfFlareLight *p;
    int32_t i;
    int32_t id;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    id = light->id_00;
    if (camera) {
        found = 0;
        if (id) {
            list = (SfAddress *)camera;
            for (i = 0, p = (SfFlareLight *)((uint8_t *)list + 0x934); i < 30; i++, p++) {
                if (p->id_00 == 0) {
                    if (!found)
                        found = p;
                } else if (p->id_00 == id)
                    return;
            }
            if (found) {
                *found = *light;
                if (found->size_08 < 0 || !(*(uint32_t *)&found->size_08 & 0x40000)) {
                    found->size_08 = SquareRoot0((uint16_t)(found->distance_04 / 20)) << 8;
                    {
                        int32_t s = 1920;
                        if (s < found->size_08)
                            s = found->size_08;
                        found->size_08 = s;
                    }
                }
                EGSListAdd(list, (uint32_t)found);
            }
        }
    }
}

/* EGSLensFlareRemoveLightSourceFromCamera: SYPHON.MAP name; ported from SF3 main-b (the camera parameter is reused for the flare list). gcc-2.7.2-psx. */
void EGSLensFlareRemoveLightSourceFromCamera(uint8_t *camera, int32_t light)
{

    int32_t *found;
    int32_t *p;
    int32_t i;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    if (camera) {
        found = 0;
        if (light) {
            list = (SfAddress *)camera;
            for (i = 0, p = (int32_t *)((uint8_t *)list + 0x934); i < 30; i++, p += 3) {
                if (*p == light) {
                    found = p;
                    break;
                }
            }
            if (found) {
                uint8_t *node = EGSListFind((uint8_t *)list, 0, (uint32_t)found);
                *found = 0;
                EGSListRemove(list, (SfListNode *)node);
            }
        }
    }
}

/* ===== iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses (SF2 0x800BE58C) ===== */
/* Walks the camera's light-source list and scores each light: distance and view-cone
 * falloff, optional directional cone and range attenuation, scaled by the light's
 * intensity. Stores the square-root brightness in the light, collects the visible
 * candidates into a list and eases the screen wash-out towards the brightest light.
 * The min/max/sign clamps are inline helpers, as in retail. Fresh C from the SF2
 * disassembly; the manifest row records --expand-div for retail's divide traps. */
typedef struct { int32_t x, y, z, pad; } SfLfVec; static inline int32_t iLfMin(int32_t a, int32_t b) { int32_t r = b; if (a < b) r = a; return r; } static inline int32_t iLfSign(int32_t x) { return x > 0 ? 1 : x >> 31; } static inline int32_t iLfMax(int32_t a, int32_t b) { int32_t r = a; if (a < b) r = b; return r; } SfAddress iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(uint8_t *camera)
{
    extern int EGSMath_VectorFuzzyModulus(int32_t *v, int32_t *out);
    SfLfVec cpos;
    SfLfVec cdir;
    SfLfVec lpos;
    SfLfVec d;
    SfLfVec n;
    struct { int32_t len; int32_t dot; } r;
    SfLfVec ldir;
    struct { int32_t dot; SfAddress list; } ld;
    uint8_t *cam;
    uint8_t *ctx;
    uint8_t **node;
    int32_t range;
    uint8_t *light;
    uint8_t *frame;
    int32_t near;
    int32_t b;
    int32_t max;
    int32_t t;

    cam = *(uint8_t **)camera;
    ctx = *(uint8_t **)(camera + 0x1d4);
    cpos.x = *(int32_t *)(cam + 0x14);
    cpos.y = *(int32_t *)(cam + 0x18);
    cpos.z = *(int32_t *)(cam + 0x1c);
    cpos.y = -cpos.y;
    cdir.x = *(int16_t *)(cam + 4);
    cdir.y = *(int16_t *)(cam + 0xa);
    cdir.z = *(int16_t *)(cam + 0x10);
    cdir.y = -cdir.y;
    node = *(uint8_t ***)ctx;
    max = 0;
    ld.list = 0;
    for (; node != 0; node = (uint8_t **)node[2]) {
        light = node[0];
        range = *(int16_t *)(light + 8);
        frame = *(uint8_t **)light;
        near = range * 6 / 5;
        lpos.x = *(int32_t *)(frame + 0x14);
        lpos.y = *(int32_t *)(frame + 0x18);
        lpos.z = *(int32_t *)(frame + 0x1c);
        lpos.y = -lpos.y;
        d.x = lpos.x - cpos.x;
        d.y = lpos.y - cpos.y;
        d.z = lpos.z - cpos.z;
        EGSMath_VectorFuzzyModulus((int32_t *)&d, &r.len);
        if (r.len >= near)
            continue;
        r.dot = d.x * cdir.x + d.y * cdir.y + d.z * cdir.z;
        if (r.dot <= 0)
            continue;
        r.len = EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)&d, (SfOffset4 *)&n);
        if (range < r.len)
            continue;
        r.dot = EGSMathFIXMul(n.x, cdir.x) + EGSMathFIXMul(n.y, cdir.y) + EGSMathFIXMul(n.z, cdir.z);
        if (r.dot < 0x800)
            continue;
        b = 0x1000;
        if (r.dot < 0x1000)
            b = ((r.dot - 0x800) << 13) / 4096;
        if (*(uint32_t *)(light + 8) & 0x10000) {
            ldir.x = *(int16_t *)(frame + 4);
            ldir.y = *(int16_t *)(frame + 0xa);
            ldir.z = *(int16_t *)(frame + 0x10);
            ldir.y = -ldir.y;
            ld.dot = EGSMathFIXMul(n.x, ldir.x) + EGSMathFIXMul(n.y, ldir.y) + EGSMathFIXMul(n.z, ldir.z);
            if (!(*(uint32_t *)(light + 8) & 0x80000))
                ld.dot = -ld.dot;
            if (ld.dot >= 0xfc3)
                t = 0x1000;
            else if (ld.dot >= 0x801)
                t = ((ld.dot - 0x800) << 12) / 0x7c2;
            else
                t = 0;
            if (!(*(uint32_t *)(light + 8) & 0x20000)) {
                t = t * t / 4096;
                t = t * t / 4096;
                t = t * t / 4096;
                t = t * t / 4096;
            }
            b = b * t / 4096;
        }
        if (r.len > 0x100) {
            t = 0x100000 / iLfMax(0x100, r.len);
            if (!(*(uint32_t *)(light + 8) & 0x20000)) {
                if (!(*(uint32_t *)(light + 8) & 0x40000))
                    t = t * t / 4096;
                else
                    t = t * (range - r.len) / (range - 0x100);
            } else {
                int32_t lo = range - 0x100;
                if (lo < r.len)
                    t = t * (range - r.len) / (range - lo);
            }
            b = b * t / 4096;
        }
        b = EGSMathFIXMul(b, *(uint16_t *)(light + 4));
        if (b == 0)
            continue;
        b = iLfMin(b, 0x1000);
        *(int16_t *)(light + 6) = SquareRoot12(b);
        max = iLfMax(b, max);
        if (!(*(uint32_t *)(light + 8) & 0x20000))
            EGSListAdd(&ld.list, (uint32_t)light);
    }
    max = max * 255 / 4096;
    {
        int32_t diff = max - ctx[0xa9c];
        int32_t step = diff * 3 / 4;
        if (step == 0)
            step = iLfSign(diff);
        max = ctx[0xa9c] + step;
    }
    EGSDisplaySetScreenWashOutBrightness(camera, max);
    ctx[0xa9c] = max;
    return ld.list;
}

/* Sweep round 38: MAIN routines written fresh from the SF2 disassembly.
 * Each is compiled with gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256; the manifest records any assembler flags. Types and
 * externs sit inside each body so the routines share one translation unit. */

/* ===== iEGSLensFlareCalculatePositionsAndRegisterInDisplay (SF2 0x800BEB28) ===== */
/* Places the lens-flare polygons for each of the four flare elements in the three
 * display buffers: projects the light source to the screen, scales its brightness,
 * then adds or removes each element's polygons depending on whether the source is
 * on screen. SF3 has only the caller (EGSLensFlareUpdateCamera). Fresh C from the
 * SF2 disassembly; data tables and callees bound by address. */
void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(uint8_t *camera, uint8_t *list)
{
    struct vec { int x; int y; int z; int pad; };
    struct ent { short v[16]; };
    struct flare { int count; struct ent pts[4]; };
    struct poly { int tag; int a; int b; uint32_t col; int xy0; int c; int xy1; int d; int xy2; int f; int xy3; int g; };
    extern int mOffsetFractions[4];
    extern int mBrightnesses[4];
    extern struct flare mEGSLensFlareParams[4];
    extern int lensFlareLimitX[4];
    extern int lensFlareLimitY[4];
    extern void PushMatrix(void);
    extern void PopMatrix(void);
    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t *);
    extern void EGSDisplayTransformWorldToScreen(struct vec *, struct vec *);
    extern void SetGeomScreen(int);
    extern int abs(int);
    struct vec in;
    struct vec out;
    struct poly *polys;
    uint8_t *node;
    uint8_t *obj;
    int *src;
    uint8_t *base;
    int h;
    int k;
    int j;
    int m;
    int dist;
    int n;
    int off;
    struct ent *e0;
    int b;
    int col;
    uint8_t vis;

    base = *(uint8_t **)(camera + 0x1d4) + 4;
    h = *(uint16_t *)(camera + 4);
    PushMatrix();
    EGSDisplaySetupTransformWorldToScreen(camera);
    for (k = 0; k < 4; k++) {
        off = mOffsetFractions[k] * h / 4096;
        n = mEGSLensFlareParams[k].count;
        e0 = mEGSLensFlareParams[k].pts;
        dist = h + off;
        if (list != 0) {
            SetGeomScreen(abs(dist));
        }
        for (j = 0, node = list; j < 3; j++) {
            polys = *(struct poly **)(base + j * 0x310 + (k << 2));
            if (node != 0) {
                obj = *(uint8_t **)node;
                src = *(int **)obj;
                in.x = src[5];
                in.y = src[6];
                in.z = src[7];
                in.y = -in.y;
                EGSDisplayTransformWorldToScreen(&in, &out);
                if (dist < 0) {
                    out.x = -out.x;
                    out.y = -out.y;
                    out.z = -out.z;
                }
                b = *(uint16_t *)(obj + 6) * mBrightnesses[k] / 4096;
                b = b * 255 / 4096;
                col = (b << 16) + (b << 8) + b;
                vis = 0;
                if (abs(out.x) < lensFlareLimitX[k]) {
                    if (abs(out.y) < lensFlareLimitY[k]) {
                        vis = b != 0;
                    }
                }
                for (m = 0; m < n; m++) {
                    if (vis) {
                        polys[m].xy0 = ((-out.y + e0[m].v[1]) << 16) + (out.x + e0[m].v[0]);
                        polys[m].xy1 = ((-out.y + e0[m].v[5]) << 16) + (out.x + e0[m].v[4]);
                        polys[m].xy2 = ((-out.y + e0[m].v[9]) << 16) + (out.x + e0[m].v[8]);
                        polys[m].xy3 = ((-out.y + e0[m].v[13]) << 16) + (out.x + e0[m].v[12]);
                        polys[m].col = (polys[m].col & 0xff000000) | col;
                        if (polys[m].tag == 0) {
                            EGSDisplayAddPoly(camera, (uint8_t *)&polys[m]);
                        }
                    } else if (polys[m].tag != 0) {
                        EGSDisplayDeletePoly((SfAddress)camera, (uint8_t *)&polys[m]);
                    }
                }
                node = *(uint8_t **)(node + 8);
            } else {
                for (m = 0; m < 4; m++) {
                    if (polys[m].tag != 0) {
                        EGSDisplayDeletePoly((SfAddress)camera, (uint8_t *)&polys[m]);
                    }
                }
            }
        }
    }
    PopMatrix();
}

void EGSLensFlareUpdateCamera(uint8_t *camera)
{
    extern SfAddress iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(uint8_t *camera);
    extern void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(uint8_t *camera, SfAddress list);
    SfAddress list;
    if (*(int32_t *)(camera + 0x1D4)) {
        list = 0;
        list = iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(camera);
        iEGSLensFlareCalculatePositionsAndRegisterInDisplay(camera, list);
        EGSListFlush(&list);
    }
}

int32_t sf_func_800BEF78(uint8_t *gobj) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int16_t gSysInfo[];
    extern int32_t D_8012A640[];
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    int32_t r = 4;

    if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0]) {
        if (BFT(*(uint8_t **)(gobj + 0x10), 0x1E)) {
            if ((gSysInfo[0] == 10 || gSysInfo[0] == 11) || (*gSysInfo == 12 || *gSysInfo == 13)) {
                r = 2;
            } else if (gSysInfo[0] == 14 || gSysInfo[0] == 15) {
                r = 1;
            } else if (gSysInfo[0] == 1 && !D_8012A640[0]) {
                r = 3;
            } else if (gSysInfo[0] == 0x15 || gSysInfo[0] == 0x16) {
                r = 5;
            } else if ((gSysInfo[0] == 1 && D_8012A640[0]) || gSysInfo[0] == 4) {
                r = 0;
            } else {
                r = 5;
            }
        }
    } else if (BFT(*(uint8_t **)(gobj + 0x10), 0x1E)) {
        r = 5;
    }
    return r;
}
