#include "sf/recovered.h"

/* Sweep round 39: MAIN routines written fresh from the SF2 disassembly.
 * Each is compiled with gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256; the manifest records any assembler flags. Types and
 * helpers sit on each function's definition line so the routines share one
 * translation unit. */

/* ===== iCollisionGobjGrabEdgeInitCallback (SF2 0x80090AEC) ===== */
/* Edge-grab init callback: finds the grab point on the updated grab edge by
 * intersecting the hand position with the edge in XZ, offsets it along the edge
 * normal and its perpendicular, then stores the point and the hand position in
 * the grab record (and in the parent frame's space when one is attached).
 * The XZ intersection helper is the SF3 iEdgeINT_IsIntersectXZLine2Line form,
 * inlined as in retail. Fresh C from the SF2 disassembly. */
typedef struct SfGeVec { int32_t x, y, z, pad; } SfGeVec; static inline int iGeIsZero(int32_t *v) { return v[0] == 0 && v[1] == 0 && v[2] == 0; } static inline void iGeIntersect(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects, int32_t *y, SfGeVec *point) { int32_t num; int32_t den; int32_t t; iEdgeXZCross(a, b, &num, &den); if (den != 0) *intersects = 1; else *intersects = 0; if (*intersects) { if (y || point) iEdgeXZFraction(&t, num, den); if (y) { *y = EGSMathFIXMul(b->dy, t); *y += b->y; } if (point) { ((int32_t *)point)[0] = EGSMathFIXMul(b->dx, t); point->y = b->dy; point->z = EGSMathFIXMul(b->dz, t); point->x += b->x; point->z += b->z; } } } typedef struct SfGeK { int32_t v; } SfGeK; static inline void iGeScale(int32_t *out, SfGeVec *in, SfGeK *k) { out[0] = EGSMathFIXMul(in->x, k->v); out[1] = EGSMathFIXMul(in->y, k->v); out[2] = EGSMathFIXMul(in->z, k->v); } void iCollisionGobjGrabEdgeInitCallback(uint8_t *gobj, uint8_t *grab)
{
    extern SfEdgeLine *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    SfGeVec pos;
    SfEdgeLine line;
    SfGeVec pt;
    uint8_t hit;
    int32_t y;
    SfEdgeLine *edge;
    uint8_t *frame;
    int32_t *p;

    if (grab == 0 || gobj == 0 || *(int32_t *)(gobj + 0xc) == 0)
        return;
    edge = EdgeGobjGetUpdatedGrabEdge(gobj);
    if (!(*(uint32_t *)(grab + 0x7c) & 1))
        return;
    if (*(uint32_t *)(grab + 0x30) & 1)
        return;
    frame = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[*(int8_t *)(grab + 0x31)];
    if (iGeIsZero((int32_t *)(grab + 4)) == 1) {
        pos.x = *(int32_t *)(frame + 0x14);
        pos.y = *(int32_t *)(frame + 0x18);
        pos.z = *(int32_t *)(frame + 0x1c);
        pos.y = -pos.y;
    } else {
        EGSFrameTransformPoint((uint32_t *)(grab + 4), (SfFrame *)frame, 0, (uint32_t *)&pos);
    }
    *(SfGeVec *)&line.x = pos;
    *(SfGeVec *)&line.dx = *(SfGeVec *)((uint8_t *)edge + 0x20);
    iGeIntersect(&line, edge, &hit, &y, &pt);
    pt.y = y;
    if (hit) {
        pt.y += *(int32_t *)(grab + 0x70);
        if (*(int32_t *)(grab + 0x6c) != 0 || *(int32_t *)(grab + 0x74) != 0) {
            SfGeVec v;
            SfGeVec scaled;

            v = *(SfGeVec *)((uint8_t *)edge + 0x10);
            v.y = 0;
            GTEMath_VectorNormal((uint32_t *)&v, (uint32_t *)&v);
            iGeScale((int32_t *)&scaled, &v, (SfGeK *)(grab + 0x6c));

            pt.x += scaled.x;
            pt.y += scaled.y;
            pt.z += scaled.z;
            if (*(int32_t *)(grab + 0x74) != 0) {
                SfGeVec perp;
                SfGeVec scaled2;

                perp.x = -v.z;
                perp.y = 0;
                perp.z = v.x;
                iGeScale((int32_t *)&scaled2, &perp, (SfGeK *)(grab + 0x74));

                pt.x += scaled2.x;
                pt.y += scaled2.y;
                pt.z += scaled2.z;
            }
        }
        *(SfGeVec *)(grab + 0x20) = pt;
        *(uint32_t *)(grab + 0x30) |= 1;
        p = (int32_t *)(grab + 0x34);
        p[0] = *(int32_t *)(frame + 0x14);
        p[1] = *(int32_t *)(frame + 0x18);
        p[2] = *(int32_t *)(frame + 0x1c);
        p[1] = -p[1];
        if (*(int32_t *)(grab + 0x44) != 0) {
            EGSFrameTransformPoint((uint32_t *)(grab + 0x20), 0, *(SfFrame **)(grab + 0x44), (uint32_t *)(grab + 0x4c));
            EGSFrameTransformPoint((uint32_t *)(grab + 0x34), 0, *(SfFrame **)(grab + 0x44), (uint32_t *)(grab + 0x5c));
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
