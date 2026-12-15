#include "sf/recovered.h"

void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect)
{
    extern int32_t gFaceListPreparedCount;
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void iFaceListCollectGameObjectPolys(SfAddress);
    extern void iFaceListPrepare(SfAddress);
    if (gFaceListPreparedCount++ <= 0) {
        if (collect) {
            iFaceListCollectGameObjectPolys(gPlayerInfo[0]);
            if (gMultiPlayerFlag_far[0] != 0)
                iFaceListCollectGameObjectPolys(gPlayerInfo[0x157]);
        }
        iFaceListPrepare(gPlayerInfo[0]);
        if (gMultiPlayerFlag_far[0] != 0)
            iFaceListPrepare(gPlayerInfo[0x157]);
    }
}

void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    extern int32_t gFaceListPreparedCount;
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void iFaceListRevert(SfAddress);
    if (gFaceListPreparedCount != 0) {
        if (--gFaceListPreparedCount <= 0) {
            iFaceListRevert(gPlayerInfo[0]);
            if (gMultiPlayerFlag_far[0] != 0)
                iFaceListRevert(gPlayerInfo[0x157]);
        }
    }
}

/* EdgeGobjInit: SYPHON.MAP name by position (between FriendlyRevertPlayerAndCameraFaceListsAfterUse and iEdgeListUpdateMovingEdgePositions); copies mEdgeDetectionInfo (SF2 MAP global, same reference) into the gobj's edge block (SF2: work area at gobj->0x20->0x108; port of SF3 main-b). */
void EdgeGobjInit(uint8_t *gobj)
{
    extern SfEdgeDetectionInfo mEdgeDetectionInfo;
    *(SfEdgeDetectionInfo *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 264) + 12532) = mEdgeDetectionInfo;
}

/* iEdgeListUpdateMovingEdgePositions: SYPHON.MAP name (retail 0x800B9AA8, 256 bytes, gcc-2.7.2-psx).
   For every edge owned by a moving game object, re-transforms its two local end points into world
   space, recomputes the direction and the XZ normal (-dz, 0, dx), and normalises it. Edge layout
   partial (authored field names). */
void iEdgeListUpdateMovingEdgePositions(uint8_t *edges)
{
    typedef struct SfMeEdge {
        int32_t p0[4];
        int32_t p1[4];
        int32_t dir[4];
        int32_t normal[4];
        uint8_t pad_40[8];
        int32_t local0[4];
        int32_t local1[4];
        uint8_t *owner_68;
    } SfMeEdge;
    SfMeEdge *edge;
    const SfFrame *frame;
    int32_t i;

    for (i = 0; i < *(int32_t *)(edges + 0x48); i++) {
        edge = ((SfMeEdge **)(edges + 0x4c))[i];
        if (edge->owner_68) {
            frame = *(const SfFrame **)(*(uint8_t **)(edge->owner_68 + 8) + 12);
            EGSFrameTransformPoint((uint32_t *)edge->local0, frame, 0, (uint32_t *)edge->p0);
            EGSFrameTransformPoint((uint32_t *)edge->local1, frame, 0, (uint32_t *)edge->p1);
            edge->normal[1] = 0;
            edge->dir[0] = edge->p1[0] - edge->p0[0];
            edge->dir[1] = edge->p1[1] - edge->p0[1];
            edge->normal[0] = -(edge->dir[2] = edge->p1[2] - edge->p0[2]);
            edge->normal[2] = edge->dir[0];
            GTEMath_VectorNormal((uint32_t *)edge->normal, (uint32_t *)edge->normal);
        }
    }
}

/* iFriendlyGobjGetEdge0 (SYPHON.MAP name by position: SF2 prototype 0x800B408C, same size, after
 * iEdgeListUpdateMovingEdgePositions). Adds an edge to the friendly's candidate edge list (count +0x48, up to 25
 * entries from +0x4C) when its lower end is at most 64 above the friendly's reference height (+0x728) and its upper
 * end is no more than 80 below it (or always when the flag is set); stores the edge's mid height relative to the
 * reference at edge+0x40. Field names are authored. */
void iFriendlyGobjGetEdge0(uint8_t *gobj, uint8_t *friendly, uint8_t *edge, uint8_t flag)
{
    int32_t y0 = *(int32_t *)(edge + 4);
    int32_t y1 = *(int32_t *)(edge + 20);
    int32_t mid = (y0 + y1) / 2 - *(int32_t *)(friendly + 0x728);
    int32_t low;
    int32_t high;

    if (y0 < y1) {
        low = y0 - *(int32_t *)(friendly + 0x728);
        high = y1 - *(int32_t *)(friendly + 0x728);
    } else {
        low = y1 - *(int32_t *)(friendly + 0x728);
        high = y0 - *(int32_t *)(friendly + 0x728);
    }
    if (low < 65 && (high >= -80 || flag) && iFriendlyEdgeListHasRoom(friendly)) {
        ((uint8_t **)(friendly + 0x4C))[(*(int32_t *)(friendly + 0x48))++] = edge;
        *(int16_t *)(edge + 0x40) = mid;
    }
}

/* iFriendlyGetFuzzyDistancePoint2Point: Approximate distance between two points used by friendly AI. */
int32_t iFriendlyGetFuzzyDistancePoint2Point(int32_t *p0, int32_t *p1)
{
    #define FRIENDLY_SWAP(x, y) { \
        uint8_t *pa_ = (uint8_t *)&(x); \
        uint8_t *pb_ = (uint8_t *)&(y); \
        uint32_t n_ = sizeof(x); \
        int32_t unit_; \
        uint32_t al_ = (uint32_t)pa_ | (uint32_t)pb_ | n_; \
        if (al_ & 1) unit_ = 1; \
        else if (al_ & 2) unit_ = 2; \
        else unit_ = 4; \
        n_ /= unit_; \
        while (n_-- != 0) { \
            switch (unit_) { \
            case 4: { uint32_t t_ = *(uint32_t *)pa_; *(uint32_t *)pa_ = *(uint32_t *)pb_; *(uint32_t *)pb_ = t_; } break; \
            case 2: { uint16_t t_ = *(uint16_t *)pa_; *(uint16_t *)pa_ = *(uint16_t *)pb_; *(uint16_t *)pb_ = t_; } break; \
            case 1: { uint8_t t_ = *pa_; *pa_ = *pb_; *pb_ = t_; } break; \
            } \
            pa_ += unit_; \
            pb_ += unit_; \
        } \
    }

    int32_t d[3];
    int32_t a[3];

    d[0] = p0[0] - p1[0];
    d[1] = p0[1] - p1[1];
    a[0] = __builtin_abs(d[0]);
    d[2] = p0[2] - p1[2];
    a[1] = __builtin_abs(d[1]);
    a[2] = __builtin_abs(d[2]);
    if (a[0] < a[1]) FRIENDLY_SWAP(a[0], a[1]);
    if (a[0] < a[2]) FRIENDLY_SWAP(a[0], a[2]);
    return a[0] + ((a[1] + a[2]) >> 2);
}

/* iFriendlyLinkUpEdges: SF3 port (relocation-masked match). Groups the friendly
 * edge list (count at +0x14F0, 116-byte edges at +0x758): two edges of different
 * groups are linked when endpoints are within 8 units or one endpoint lies on the
 * other edge, and their normals agree (dot >= 3974). */
void iFriendlyLinkUpEdges(uint8_t *state)
{
    typedef struct SfFleVec { int32_t x, y, z, pad; } SfFleVec;
    typedef struct SfFleEdge {
        SfFleVec p0;
        SfFleVec p1;
        uint8_t pad_20[0x10];
        int32_t nx, ny, nz;
        uint8_t pad_3c[0x30];
        struct SfFleEdge *group_6c;
        struct SfFleEdge *next_70;
    } SfFleEdge;
    extern int32_t iFriendlyGetFuzzyDistancePoint2Point(SfFleVec *p, SfFleVec *q);
    extern void EGSGeometryINT_GetDistancePointToPoint(SfFleVec *p, SfFleVec *q, int32_t *out);
#define CLOSE(p, q) ((uint32_t)((p).x - (q).x + 8) < 17 && (uint32_t)((p).y - (q).y + 8) < 17 && (uint32_t)((p).z - (q).z + 8) < 17)
    int32_t d[4];
    SfFleEdge *edges;
    int32_t n;
    int32_t i;
    int32_t j;
    uint8_t link;

    n = *(int32_t *)(state + 5360);
    edges = (SfFleEdge *)(state + 1880);
    for (i = 0; i < n; i++) {
        edges[i].group_6c = &edges[i];
        edges[i].next_70 = 0;
    }
    for (i = 0; i < n; i++) {
        SfFleEdge *a = &edges[i];

        for (j = i + 1; j < n; j++) {
            SfFleEdge *b = &edges[j];

            if (a->group_6c == b->group_6c)
                continue;
            if (CLOSE(a->p0, b->p0) || CLOSE(a->p0, b->p1) || CLOSE(a->p1, b->p0) || CLOSE(a->p1, b->p1)) {
                link = 1;
            } else {
                d[0] = iFriendlyGetFuzzyDistancePoint2Point(&b->p0, &b->p1);
                d[1] = iFriendlyGetFuzzyDistancePoint2Point(&a->p0, &b->p0);
                d[2] = iFriendlyGetFuzzyDistancePoint2Point(&a->p0, &b->p1);
                link = 0;
                if (d[1] + d[2] <= d[0] + 40) {
                    link = 1;
                } else {
                    d[1] = iFriendlyGetFuzzyDistancePoint2Point(&a->p1, &b->p0);
                    d[2] = iFriendlyGetFuzzyDistancePoint2Point(&a->p1, &b->p1);
                    if (d[1] + d[2] <= d[0] + 40)
                        link = 1;
                }
                if (link) {
                    link = 0;
                    EGSGeometryINT_GetDistancePointToPoint(&b->p0, &b->p1, &d[0]);
                    EGSGeometryINT_GetDistancePointToPoint(&a->p0, &b->p0, &d[1]);
                    EGSGeometryINT_GetDistancePointToPoint(&a->p0, &b->p1, &d[2]);
                    if (d[1] + d[2] <= d[0] + 8) {
                        link = 1;
                    } else {
                        EGSGeometryINT_GetDistancePointToPoint(&a->p1, &b->p0, &d[1]);
                        EGSGeometryINT_GetDistancePointToPoint(&a->p1, &b->p1, &d[2]);
                        if (d[1] + d[2] <= d[0] + 8)
                            link = 1;
                    }
                }
            }
            if (link) {
                d[3] = EGSMathFIXMul(a->nx, b->nx) + EGSMathFIXMul(a->ny, b->ny) + EGSMathFIXMul(a->nz, b->nz);
                link = d[3] >= 3974;
                if (link) {
                    SfFleEdge *g = a->group_6c;
                    SfFleEdge *e;

                    while (g->next_70)
                        g = g->next_70;
                    g->next_70 = b->group_6c;
                    for (e = b->group_6c; e; e = e->next_70)
                        e->group_6c = a->group_6c;
                }
            }
        }
    }
#undef CLOSE
}

/* Claude MAIN matcher round 25: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iFriendlyGobjClassifyEdge: Sorts one friendly-AI edge into the six 25-entry edge lists of the context (+0x48, 296-byte lists) by its screen-space span (edge y +4/+20 relative to ctx +0x728, scroll ctx +0x718) and its two flag bits at +0x45 (tagged bit array) / +0x44 bit 2; each accepted edge stores the span midpoint at +0x40. Bit test and list-room check are file-scope static inline helpers. */
static inline int32_t sfEdgeBitTest(void *ptr, int32_t index) { uint32_t *bits = (uint32_t *)ptr; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1 << (index & 0x1f); return (bits[word] & mask) != 0; } static inline uint8_t sfEdgeListRoom(void *list) { if (*(int32_t *)list < 25) return 1; return 0; } void iFriendlyGobjClassifyEdge(uint8_t *gobj, uint8_t *ctx, uint8_t *edge)
{
    typedef struct { int32_t n; uint8_t *e[73]; } SfEdgeList;
    typedef struct { uint8_t pad[72]; SfEdgeList lists[6]; } SfEdgeCtx;
#define EDGE_ADD(k) \
    if (sfEdgeListRoom(&((SfEdgeCtx *)ctx)->lists[k])) { \
        ((SfEdgeCtx *)ctx)->lists[k].e[((SfEdgeCtx *)ctx)->lists[k].n++] = edge; \
        *(int16_t *)(edge + 64) = mid; \
    }
    int32_t a = *(int32_t *)(edge + 4);
    int32_t b = *(int32_t *)(edge + 20);
    int32_t mid = (a + b) / 2 - *(int32_t *)(ctx + 1832);
    int32_t lo;
    int32_t s;

    if (a < b) {
        lo = a - *(int32_t *)(ctx + 1832);
        a = b - *(int32_t *)(ctx + 1832);
    } else {
        lo = b - *(int32_t *)(ctx + 1832);
        a = a - *(int32_t *)(ctx + 1832);
    }
    s = *(int32_t *)(ctx + 1816);
    if ((s >= 0 && a >= 168 && lo <= s + 251) ||
        (s <= 0 && a >= *(int32_t *)(ctx + 1816) + 168 && lo < 252)) {
        EDGE_ADD(3)
        if (sfEdgeBitTest(edge + 69, 0) && !(*(int32_t *)(edge + 68) & 4))
            EDGE_ADD(4)
    }
    if (a >= -48 && lo < 33) {
        if (sfEdgeBitTest(edge + 69, 1))
            EDGE_ADD(0)
        EDGE_ADD(1)
    }
    if (sfEdgeBitTest(edge + 69, 0) && !(*(int32_t *)(edge + 68) & 4) && a >= 64 && lo < 201)
        EDGE_ADD(2)
    if (!(*(int32_t *)(edge + 68) & 4) && a >= 219 && lo < 417)
        EDGE_ADD(5)
#undef EDGE_ADD
}

/* iEdgeINT_IsIntersectXZLine2Line / iEdgeINT_IsIntersectXZLine2LineSegment: names from the SF2
   prototype SYPHON.MAP (retail 0x800BA67C, 380 bytes, and 0x800BB8BC, 416 bytes). XZ-plane
   intersection of line a with line (or segment) b; optionally returns the Y on b and the
   intersection point. Ported from SF3 main-b. SfEdgeLine, iEdgeXZCross and iEdgeXZFraction live in
   sf/recovered.h (authored names). */
void iEdgeINT_IsIntersectXZLine2Line(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects, int32_t *y, int32_t *point)
{
    int32_t num;
    int32_t den;
    int32_t t;

    iEdgeXZCross(a, b, &num, &den);
    if (den != 0)
        *intersects = 1;
    else
        *intersects = 0;
    if (*intersects) {
        if (y || point)
            iEdgeXZFraction(&t, num, den);
        if (y) {
            *y = EGSMathFIXMul(b->dy, t);
            *y += b->y;
        }
        if (point) {
            point[0] = EGSMathFIXMul(b->dx, t);
            point[1] = b->dy;
            point[2] = EGSMathFIXMul(b->dz, t);
            point[0] += b->x;
            point[2] += b->z;
        }
    }
}

typedef struct { int32_t vx, vy; union { int32_t value; uint16_t low; } vz; int32_t pad; } SfEvVec; typedef struct { int16_t vx, vy, vz, pad; } SfEvSVec; typedef struct { int16_t m[3][3]; int32_t t[3]; } SfEvMat; typedef struct { SfEvVec point, dir; } SfEvLine; typedef struct { int32_t count; SfEvVec verts[4]; SfEvVec normal; } SfEvFace; typedef struct { SfEvVec pts[5], a[5], b[5], c[5]; uint8_t valid[16]; } SfEvWork; typedef struct { int32_t pad[3]; SfFrame *frame; } SfEvModel; typedef struct { int32_t pad[2]; SfEvModel *model; } SfEvParent; typedef struct { SfEvVec a, b, dir, normal; int32_t pad[2]; SfEvVec wa, wb; SfEvParent *parent; } SfEvEdge; typedef struct { int32_t flag, pad; SfEvSVec *normal; int16_t pad2[3]; uint16_t bits; int32_t count; SfEvSVec *verts[4]; } SfEvSrcFace; typedef struct SfEvNode { int32_t pad; struct SfEvNode *next; SfEvSrcFace face; } SfEvNode; typedef struct { int32_t pad[10]; uint32_t flags; int32_t lowXZ, highXZ, lowXY, highXY, lowNeg, highNeg; } SfEvEdges; typedef union { SfEvVec v; SfEvSVec s; } SfEvTmp; extern SfEvWork D_8013C7E8; extern SfEvMat D_8013C938; extern SfEvFace D_8013C958; extern SfEvVec D_80116B70, D_80116B80, D_80116B90; extern void iEdgeINT_IsIntersectXZLine2Line(SfEvLine *a, SfEvLine *b, uint8_t *hit, int32_t *y, SfEvVec *point); extern void RotTrans(SfEvSVec *v, SfEvVec *out, int32_t *flag); extern void SetRotMatrix(SfEvMat *m); extern void SetTransMatrix(SfEvMat *m); extern void ApplyRotMatrix(SfEvSVec *v, SfEvVec *out); extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t); extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void); extern uint8_t iEdgeIsIntersectXZPointToFace(SfEvVec *p, int32_t count, SfEvVec *verts, int32_t n); extern uint8_t iEdgeIsIntersectXYPointToFace(SfEvVec *p, int32_t count, SfEvVec *verts, int32_t n); extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfEvVec *p, SfEvFace *face, int32_t *out); extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(SfEvVec *p, SfEvFace *face, int32_t *out); uint8_t iEdgeValidate(SfEvEdge *edge, uint8_t *friendly, SfEvEdges *edges)
{
    /* FORCED: Keep the PS1 register lifetimes and load order for the five
       probes with scoped temporaries, empty constraints and split byte cursors. */
#define W D_8013C7E8
#define SFEV_ADD(o, a, b) { SfEvVec *_o = (o), *_a = (a), *_b = (b); _o->vx = _a->vx + _b->vx; _o->vy = _a->vy + _b->vy; _o->vz.value = _a->vz.value + _b->vz.value; }
    SfEvVec p0;
    SfEvVec p1;
    SfEvLine edgeLine;
    SfEvLine probe;
    SfEvVec side;
    SfEvVec axis = { 0, 4096, { 0 }, 0 };
    SfEvTmp tmp;
    SfEvVec point;
    SfEvMat inv;
    uint8_t hit;
    int32_t y;
    int32_t flag0;
    int32_t flag1;
    int32_t flag2;
    int32_t flag3;
    int32_t projY;
    int32_t flag4;
    int32_t flag5;
    uint8_t result;
    int32_t t;
    int32_t i, k, m, n;
    int32_t first, last;
    uint32_t fl;
    uint8_t useXZ, useXY, useNeg;
    SfEvNode *node;
    uint8_t skip;
    int32_t start, end, inRun;
    register int32_t bestStart __asm__("$8");
    register int32_t bestEnd __asm__("$10");

    probe.point = *(SfEvVec *)(friendly + 1780);
    probe.dir = edge->normal;
    edgeLine.point = edge->a;
    edgeLine.dir = edge->dir;
    iEdgeINT_IsIntersectXZLine2Line(&probe, &edgeLine, &hit, &y, &point);
    point.vy = y;
    tmp.v = edge->normal;
    side.vx = tmp.v.vz.value;
    side.vy = 0;
    side.vz.value = -tmp.v.vx;
    D_8013C938.m[0][0] = side.vx;
    D_8013C938.m[1][0] = side.vy;
    D_8013C938.m[2][0] = side.vz.value;
    D_8013C938.m[0][1] = axis.vx;
    D_8013C938.m[1][1] = axis.vy;
    D_8013C938.m[2][1] = axis.vz.value;
    D_8013C938.m[0][2] = tmp.v.vx;
    D_8013C938.m[1][2] = tmp.v.vy;
    D_8013C938.m[2][2] = tmp.v.vz.value;
    D_8013C938.t[0] = point.vx;
    D_8013C938.t[1] = point.vy;
    D_8013C938.t[2] = point.vz.value;
    EGSMath_MatrixInvert((const SfMatrixTranslation32View *)&D_8013C938, (SfMatrixTranslation32View *)&inv);
    SetRotMatrix(&inv);
    SetTransMatrix(&inv);
    tmp.s.vx = edge->a.vx;
    tmp.s.vy = edge->a.vy;
    tmp.s.vz = edge->a.vz.low;
    RotTrans(&tmp.s, &p0, &flag0);
    tmp.s.vx = edge->b.vx;
    tmp.s.vy = edge->b.vy;
    tmp.s.vz = edge->b.vz.low;
    RotTrans(&tmp.s, &p1, &flag1);
    {
        SfEvVec d;
        SfEvSVec sv;

        side.vx = p1.vx - p0.vx;
        side.vy = p1.vy - p0.vy;
        side.vz.value = 0;
        GTEMath_VectorNormal((const uint32_t *)&side, (uint32_t *)&side);
        tmp.v = (SfEvVec){ 0, 0, { 0 }, 0 };
        sv.vx = tmp.v.vx;
        sv.vy = tmp.v.vy;
        sv.vz = tmp.v.vz.low;
        RotTrans(&sv, &d, &flag2);
        {
            int s, t, product;
            __asm__ volatile("" : : : "memory");
            t = d.vx;
            result = 1;
            __asm__ volatile("" : : : "memory");
            s = t > 0 ? 1 : t >> 31;
            if (p0.vx + 16 > -64) {
                t = d.vx - 16;
                t -= p0.vx;
                {
                    register int q __asm__("$3") = t > 0 ? 1 : t >> 31;
                    s = q;
                }
                product = s * t;
                axis.vx = product % 32;
                if (s < 0) {
                    axis.vx = 32 - axis.vx;
                }
            } else if (p1.vx - 16 < 64) {
                t = d.vx + 16;
                t -= p1.vx;
                {
                    register int q __asm__("$3") = t > 0 ? 1 : t >> 31;
                    s = q;
                }
                product = s * t;
                axis.vx = -(product % 32);
                if (s > 0) {
                    axis.vx -= 32;
                }
            } else {
                product = s * d.vx;
                axis.vx = product % 32;
                if (axis.vx > 16) {
                    axis.vx -= 32;
                }
                axis.vx *= s;
            }
        }
        axis.vy = side.vy * axis.vx / side.vx;
        axis.vz.value = 0;
        first = 0;
        last = 4;
        {
            register SfEvVec *p __asm__("$16");
            SfEvVec *base;
            uintptr_t z;
            int off;
            k = -64;
            i = 0;
            base = W.pts;
            p = base;
            z = (uintptr_t)&base->vz.value;
            off = 0;
            for (; i < 5; k += 32, p++, z += 16, i++, off += 16) {
                p->vx = EGSMathFIXMul(side.vx, k);
                {
                    int val;
                    uintptr_t row;
                    val = EGSMathFIXMul(side.vy, k);
                    row = (uintptr_t)&base->vy;
                    *(int32_t *)(off + row) = val;
                }
                *(int32_t *)z = EGSMathFIXMul(side.vz.value, k);
                p->vx += axis.vx;
                p->vy += axis.vy;
                p->vz.value += axis.vz.value;
                if (*(int32_t *)((uintptr_t)W.pts + off) < p0.vx + 16) {
                    first = i + 1;
                }
                if (p1.vx - 16 < *(int32_t *)((uintptr_t)W.pts + off)) {
                    last = i - 1;
                    break;
                }
            }
        }
        if (last < first) {
            last = 0;
            first = 0;
            W.pts[0].vx = p0.vx + p1.vx;
            W.pts[0].vy = p0.vy + p1.vy;
            W.pts[0].vz.value = p0.vz.value + p1.vz.value;
            W.pts[0].vx /= 2;
            W.pts[0].vy /= 2;
            W.pts[0].vz.value /= 2;
        }
        k = first;
        if (k <= last) {
            SfEvVec *delta0 = &D_80116B70;
            SfEvVec *delta1 = &D_80116B80;
            SfEvVec *delta2 = &D_80116B90;
            SfEvVec *left = W.a;
            register SfEvVec *origin __asm__("$12") = W.pts;

            for (; k <= last; k++) {
                SFEV_ADD(&left[k], &W.pts[k], delta0);
                {
                    int mid;
                    uintptr_t row;
                    mid = k << 4;
                    row = (uintptr_t)origin + 2 * sizeof(W.pts);
                    SFEV_ADD((SfEvVec *)(mid + row), &W.pts[k], delta1);
                }
                SFEV_ADD(&W.c[k], &W.pts[k], delta2);
            }
        }
        fl = edges->flags;
        useXZ = (fl >> 1) & 1;
        useXY = (fl >> 2) & 1;
        useNeg = (fl >> 3) & 1;
        for (m = first; m <= last; m++) {
            W.valid[m] = 1;
        }
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
        node = **(SfEvNode ***)(friendly + 1876);
        while (node != 0) {
            SfEvSrcFace *f = &node->face;
            int32_t count;
            SfEvSVec **verts;
            int32_t j, prev;

            skip = 0;
            count = f->count;
            verts = f->verts;
            if ((int32_t)(((uint32_t)f->bits << 18) >> 22) - 1 >= 0 && f->flag == 0) {
                for (j = 0; j < count; j++) {
                    prev = j != 0 ? j - 1 : count - 1;
                    d.vx = verts[j]->vx - verts[prev]->vx;
                    d.vy = verts[j]->vy - verts[prev]->vy;
                    d.vz.value = verts[j]->vz - verts[prev]->vz;
                    if (d.vx < -1024 || d.vx > 1024 || d.vy < -1024 || d.vy > 1024 || d.vz.value < -1024 || d.vz.value > 1024) {
                        skip = 1;
                        break;
                    }
                }
            }
            if (!skip) {
                int32_t ny;

                for (i = 0; i < count; i++) {
                    RotTrans(verts[i], &D_8013C958.verts[i], &flag3);
                }
                ApplyRotMatrix(f->normal, &D_8013C958.normal);
                D_8013C958.count = count;
                ny = D_8013C958.normal.vy;
                if (ny >= 2048) {
                    if (useXZ) {
                        for (i = first; i <= last; i++) {
                            if (iEdgeIsIntersectXZPointToFace(&W.a[i], D_8013C958.count, D_8013C958.verts, D_8013C958.normal.vy)
                                && EGSGeometryINT_PointProjectOnFacePlaneAlongY(&W.a[i], &D_8013C958, &projY)) {
                                int y0 = W.a[i].vy;
                                t = projY - y0;
                                if (edges->lowXZ < t && t < edges->highXZ) {
                                    W.valid[i] = 0;
                                }
                            }
                        }
                    }
                } else if (ny >= -2048) {
                    if (useXY) {
                        for (i = first; i <= last; i++) {
                            if (iEdgeIsIntersectXYPointToFace(&W.b[i], D_8013C958.count, D_8013C958.verts, D_8013C958.normal.vz.value)
                                && EGSGeometryINT_PointProjectOnFacePlaneAlongZ(&W.b[i], &D_8013C958, &projY)) {
                                int height = projY;
                                if (edges->lowXY < height && height < edges->highXY) {
                                    W.valid[i] = 0;
                                }
                            }
                        }
                    }
                } else {
                    if (useNeg) {
                        for (i = first; i <= last; i++) {
                            if (iEdgeIsIntersectXZPointToFace(&W.c[i], D_8013C958.count, D_8013C958.verts, D_8013C958.normal.vy)
                                && EGSGeometryINT_PointProjectOnFacePlaneAlongY(&W.c[i], &D_8013C958, &projY)) {
                                int y0 = W.c[i].vy;
                                t = projY - y0;
                                if (edges->lowNeg < t && t < edges->highNeg) {
                                    W.valid[i] = 0;
                                }
                            }
                        }
                    }
                }
            }
            node = node->next;
        }
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        start = -1;
        bestStart = -1;
        bestEnd = -1;
        end = -1;
        inRun = 0;
        for (n = first; n <= last; n++) {
            __asm__("" : "=r"(n) : "0"(n));
            if (W.valid[n]) {
                end = n;
                if (!inRun) {
                    start = n;
                    inRun = 1;
                }
            } else if (inRun == 1) {
                inRun = 0;
                if (W.pts[start].vx <= 0 && W.pts[end].vx >= 0) {
                    break;
                }
                if (bestStart != -1) {
                    int32_t a, b, bmin, bmax, cmin, cmax;

                    a = bestStart == first ? __builtin_abs(p0.vx) : __builtin_abs(W.pts[bestStart].vx);
                    b = bestEnd == last ? __builtin_abs(p1.vx) : __builtin_abs(W.pts[bestEnd].vx);
                    {
                        int val;
                        val = a < b ? a : b;
                        bmin = val;
                    }
                    {
                        int val;
                        if (a < b) a = b;
                        val = a;
                        bmax = val;
                    }
                    a = start == first ? __builtin_abs(p0.vx) : __builtin_abs(W.pts[start].vx);
                    b = end == last ? __builtin_abs(p1.vx) : __builtin_abs(W.pts[end].vx);
                    cmin = a < b ? a : b;
                    cmax = a;
                    if (a < b) cmax = b;
                    if (!(cmin < bmin || (cmin == bmin && bmax < cmax))) {
                        continue;
                    }
                }
                bestStart = start;
                bestEnd = end;
            }
        }
        if (start == -1) {
            result = 0;
        } else {
            if (start != first || end != last) {
                SetRotMatrix(&D_8013C938);
                SetTransMatrix(&D_8013C938);
            }
            if (start != first) {
                SfEvVec *pa = &W.pts[start - 1];
                SfEvVec *pb = &W.pts[start];

                d.vx = pa->vx - pb->vx;
                d.vy = pa->vy - pb->vy;
                d.vz.value = pa->vz.value - pb->vz.value;
                d.vx /= 2;
                d.vy /= 2;
                d.vz.value /= 2;
                p0.vx = pb->vx + d.vx;
                p0.vy = pb->vy + d.vy;
                p0.vz.value = pb->vz.value + d.vz.value;
                sv.vx = p0.vx;
                sv.vy = p0.vy;
                sv.vz = p0.vz.value;
                RotTrans(&sv, &edge->a, &flag4);
            }
            if (end != last) {
                SfEvVec *pa = &W.pts[end + 1];
                SfEvVec *pb = &W.pts[end];

                d.vx = pa->vx - pb->vx;
                d.vy = pa->vy - pb->vy;
                d.vz.value = pa->vz.value - pb->vz.value;
                d.vx /= 2;
                d.vy /= 2;
                d.vz.value /= 2;
                p1.vx = pb->vx + d.vx;
                p1.vy = pb->vy + d.vy;
                p1.vz.value = pb->vz.value + d.vz.value;
                sv.vx = p1.vx;
                sv.vy = p1.vy;
                sv.vz = p1.vz.value;
                RotTrans(&sv, &edge->b, &flag5);
            }
            edge->dir.vx = edge->b.vx - edge->a.vx;
            edge->dir.vy = edge->b.vy - edge->a.vy;
            edge->dir.vz.value = edge->b.vz.value - edge->a.vz.value;
            if (edge->parent != 0) {
                SfFrame *frame = edge->parent->model->frame;

                EGSFrameTransformPoint((const uint32_t *)&edge->a, 0, frame, (uint32_t *)&edge->wa);
                EGSFrameTransformPoint((const uint32_t *)&edge->b, 0, frame, (uint32_t *)&edge->wb);
            }
        }
    }
#undef SFEV_ADD
#undef W
    return result;
}

/* iEdgeIsIntersectXZPointToFace / iEdgeIsIntersectXYPointToFace: SYPHON.MAP names; ported from SF3 main-b. the next vertex address is formed as (uint32_t)(next << 4) + (uint32_t)verts. Compiled with gcc-2.7.2-psx. */
int32_t iEdgeIsIntersectXZPointToFace(int32_t *point, int32_t count, int32_t *verts, int32_t side)
{
    typedef struct { int32_t x, y, z, pad; } SfV;
    int32_t i, next, cross, ax, az;
    SfV *a, *b;
    for (i = 0; i < count; i++) {
        next = i + 1;
        if (next == count)
            next = 0;
        a = &((SfV *)verts)[i];
        b = (SfV *)((uint32_t)(next << 4) + (uint32_t)verts);
        ax = a->x;
        az = a->z;
        cross = (az - b->z) * (point[0] - ax) + (b->x - ax) * (point[2] - az);
        if (side > 0) {
            if (cross > 0)
                return 0;
        } else if (cross < 0)
            return 0;
    }
    return 1;
}

int32_t iEdgeIsIntersectXYPointToFace(int32_t *point, int32_t count, int32_t *verts, int32_t side)
{
    typedef struct { int32_t x, y, z, pad; } SfV;
    int32_t i, next, cross, ay, ax;
    SfV *a, *b;
    for (i = 0; i < count; i++) {
        next = i + 1;
        if (next == count)
            next = 0;
        a = &((SfV *)verts)[i];
        b = (SfV *)((uint32_t)(next << 4) + (uint32_t)verts);
        ay = a->y;
        ax = a->x;
        cross = (ax - b->x) * (point[1] - ay) + (b->y - ay) * (point[0] - ax);
        if (side > 0) {
            if (cross > 0)
                return 0;
        } else if (cross < 0)
            return 0;
    }
    return 1;
}

void iEdgeINT_IsIntersectXZLine2LineSegment(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects, int32_t *y, int32_t *point)
{
    int32_t num;
    int32_t den;
    int32_t t;

    iEdgeXZCross(a, b, &num, &den);
    if (den > 0) {
        *intersects = num >= 0 && num <= den;
    } else if (den < 0) {
        *intersects = num <= 0 && num >= den;
    } else {
        *intersects = 0;
    }
    if (*intersects) {
        if (y || point)
            iEdgeXZFraction(&t, num, den);
        if (y) {
            *y = EGSMathFIXMul(b->dy, t);
            *y += b->y;
        }
        if (point) {
            point[0] = EGSMathFIXMul(b->dx, t);
            point[1] = b->dy;
            point[2] = EGSMathFIXMul(b->dz, t);
            point[0] += b->x;
            point[2] += b->z;
        }
    }
}

int32_t iFriendlySolveForYOn2dLine(int32_t x0, int32_t y0, int32_t dx, int32_t dy, int32_t x)
{
    if (dx != 0) {
        return y0 + dy * (x - x0) / dx;
    }
    return 0;
}

SfHeEdge *iEdgeFind(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges)
{
    typedef struct {
        int x, y, z;
        unsigned char pad[4];
    } Vec;
    typedef struct {
        Vec start, dir;
    } Line;
    typedef struct Edge {
        Vec a, b, dir, normal;
        short id, dot;
        uint8_t pad[40];
        struct Edge *head, *next;
    } Edge;
    typedef struct {
        int pad[5], dotMin, dotMax, distMin, distMax;
        uint8_t other[36];
        int count;
        Edge *items[25];
        uint8_t valid;
        Edge result;
    } List;
    typedef struct {
        Line line;
        int dot, pad;
        Vec delta;
        int dist, padding;
        Line probe;
        uint8_t hit;
        uint8_t pad2[7];
        Vec size, a, b;
        int low, high;
    } Work;
    extern void iEdgeINT_IsIntersectXZLine2LineSegment(SfEdgeLine *, SfEdgeLine *, uint8_t *, int *, int *);
    extern int iFriendlySolveForYOn2dLine(int, int, int, int, int);
    Work w;
    int index = 0;
    Edge *best = 0;
    Edge *e;
    Edge *it;
    unsigned pass;
    int d, length;
    int score;
    int minimum;
    int lower;
#define L ((List *)edges)
#define POS (*(Vec *)(friendly + 1780))
#define DIR (*(Vec *)(friendly + 1796))
#define DROP()                                                                                               \
    {                                                                                                        \
        iFriendlySwap(&L->items[index], &L->items[L->count - 1], 4);                                         \
        --L->count;                                                                                          \
    }
#define HIT()                                                                                                \
    iEdgeINT_IsIntersectXZLine2LineSegment((SfEdgeLine *)&w.probe, (SfEdgeLine *)&w.line, &w.hit, 0, 0)
#define CLEAR(m)                                                                                             \
    if (edges->m != -1)                                                                                      \
    gobj->state->edge_modes &= ~(1u << edges->m)

    for (; index < L->count;) {
        e = L->items[index];
        d = DIR.x * e->normal.x + DIR.y * e->normal.y + DIR.z * e->normal.z;
        w.dot = d;
        score = d / 4096;
        minimum = L->dotMin;
        w.dot = score;
        if (w.dot < minimum || w.dot > L->dotMax) {
            DROP();
            continue;
        }
        e->dot = w.dot;
        w.line.start = e->a;
        w.line.dir = e->normal;
        w.delta.x = POS.x - w.line.start.x;
        w.delta.y = POS.y - w.line.start.y;
        w.delta.z = POS.z - w.line.start.z;
        length = EGSMathFIXMul(w.delta.x, w.line.dir.x) + EGSMathFIXMul(w.delta.y, w.line.dir.y) +
                 EGSMathFIXMul(w.delta.z, w.line.dir.z);
        lower = L->distMin;
        w.dist = length;
        if (w.dist < lower || w.dist > L->distMax) {
            DROP();
            continue;
        }
        index++;
    }
    for (pass = 0; !best && pass < 2; pass++) {
        for (index = 0; index < L->count; index++) {
            /* The comparison resets for each candidate, not once per pass. */
            int threshold = 0x7fffffff;
            e = L->items[index];
            w.line.start = e->a;
            w.line.dir = e->dir;
            if (!pass) {
                w.probe.start = POS;
                w.probe.dir = e->normal;
                HIT();
            } else {
                w.delta.x = e->normal.z;
                w.delta.y = 0;
                w.delta.z = -e->normal.x;
                w.delta.x = EGSMathFIXMul(w.delta.x, 40);
                w.delta.y = EGSMathFIXMul(w.delta.y, 40);
                w.delta.z = EGSMathFIXMul(w.delta.z, 40);
                w.probe.start.x = POS.x - w.delta.x;
                w.probe.start.y = POS.y - w.delta.y;
                w.probe.start.z = POS.z - w.delta.z;
                w.probe.dir = e->normal;
                HIT();
                if (!w.hit) {
                    w.probe.start.x = POS.x + w.delta.x;
                    w.probe.start.y = POS.y + w.delta.y;
                    w.probe.start.z = POS.z + w.delta.z;
                    HIT();
                }
            }
            if (w.hit && (!best || e->dot < threshold)) {
                best = e;
                threshold = e->dot;
            }
        }
    }
    CLEAR(mode_any);
    CLEAR(mode_b);
    CLEAR(mode_a);
    if (best) {
        w.size.x = abs(best->dir.x);
        w.size.y = abs(best->dir.y);
        w.size.z = abs(best->dir.z);
        it = best->head;
        w.low = 0x7fffffff;
        w.high = -0x7fffffff;
        for (; it; it = it->next) {
            int a, b;
            if (w.size.x > w.size.z) {
                a = it->a.x;
                b = it->b.x;
            } else {
                a = it->a.z;
                b = it->b.z;
            }
            if (a < w.low)
                w.low = a;
            if (b < w.low)
                w.low = b;
            if (a > w.high)
                w.high = a;
            if (b > w.high)
                w.high = b;
        }
#define SOLVE(u, v, t) iFriendlySolveForYOn2dLine(best->a.u, best->a.v, best->dir.u, best->dir.v, t)
        if (w.size.x > w.size.z) {
            if (best->dir.x < 0)
                iCollisionSwap(&w.low, &w.high, 4);
            w.a.x = w.low;
            w.a.y = SOLVE(x, y, w.low);
            w.a.z = SOLVE(x, z, w.low);
            w.b.x = w.high;
            w.b.y = SOLVE(x, y, w.high);
            w.b.z = SOLVE(x, z, w.high);
        } else {
            if (best->dir.z < 0)
                iCollisionSwap(&w.low, &w.high, 4);
            w.a.x = SOLVE(z, x, w.low);
            w.a.y = SOLVE(z, y, w.low);
            w.a.z = w.low;
            w.b.x = SOLVE(z, x, w.high);
            w.b.y = SOLVE(z, y, w.high);
            w.b.z = w.high;
        }
        /* The endpoint copies include a fourth word not written by the solves. */
        L->valid = 1;
        L->result = *best;
        L->result.a = w.a;
        L->result.b = w.b;
        L->result.dir.x = w.b.x - w.a.x;
        L->result.dir.y = w.b.y - w.a.y;
        L->result.dir.z = w.b.z - w.a.z;
        best = &L->result;
    } else
        L->valid = 0;
    return (SfHeEdge *)best;
#undef SOLVE
#undef CLEAR
#undef HIT
#undef DROP
#undef DIR
#undef POS
#undef L
}

/* Name from the SF2 prototype SYPHON.MAP (same 396-byte size as SF2 iEdgeCheckYRange, after
   iFriendlySolveForYOn2dLine). Intersects the object's facing line with the edge in XZ and checks the
   edge height at that point against the range. */
int32_t iEdgeCheckYRange(uint8_t *edge, int32_t *offset, uint8_t *gobj, SfYrRange *range)
{
    extern void iEdgeINT_IsIntersectXZLine2Line(SfYrLine *a, SfYrLine *b, uint8_t *intersects, int32_t *y, int32_t *point);
    SfYrLine facing;
    SfYrLine line;
    uint8_t hit;
    int32_t y;
    int32_t result = 1;
    int32_t dy;

    facing.point = *(SfYrVec4 *)(gobj + 0x724);
    facing.dir = *(SfYrVec4 *)(edge + 0x30);
    facing.point.x += offset[0];
    facing.point.y += offset[1];
    facing.point.z += offset[2];
    line.point = *(SfYrVec4 *)edge;
    line.dir = *(SfYrVec4 *)(edge + 0x20);
    iEdgeINT_IsIntersectXZLine2Line(&facing, &line, &hit, &y, 0);
    if (hit) {
        int32_t low, high, height;

        dy = y - *(int32_t *)(gobj + 0x728);
        low = range->low_0c;
        high = range->high_10;
        if (!(range->flags_28 & 1)) {
            if (dy < low || high < dy)
                result = 0;
        } else {
            height = *(int32_t *)(gobj + 0x718);
            if (dy < low + height || high < dy) {
                if (dy < low || high + height < dy)
                    result = 0;
            }
        }
    }
    return result;
}

/* iFriendlyGobjHandleEdges: name from the SF2 prototype SYPHON.MAP (prototype 0x800B6CAC, retail 0x800BC7C8, same 564 bytes and
   callees iEdgeListUpdateMovingEdgePositions, iEdgeFind, iEdgeValidate, CollisionGobj2ConstrainingEdge,
   iEdgeCheckYRange). Finds the best edge of one edge class for the game object, constrains the object
   to it and records which edge modes became available. The constrain info is mEdgeDetectionInfo+0x1524
   (prototype addressing). Layouts partial. */
void iFriendlyGobjHandleEdges(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges)
{
    extern uint8_t mEdgeDetectionInfo[];
    extern void iEdgeListUpdateMovingEdgePositions(SfHeEdges *edges);
    extern SfHeEdge *iEdgeFind(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges);
    extern uint8_t iEdgeValidate(SfHeEdge *edge, uint8_t *friendly, SfHeEdges *edges);
    extern void CollisionGobj2ConstrainingEdge(SfHeGobj *gobj, uint8_t *faces, int32_t radius, uint8_t *info, SfHeEdge *edge, uint8_t *edge_line, uint8_t *free_a, uint8_t *free_b, int32_t *box);
    extern uint8_t iEdgeCheckYRange(SfHeEdge *edge, int32_t *box, uint8_t *friendly, SfHeEdges *edges);
    SfHeEdge *edge;
    uint8_t ok;
    int32_t box[4];
    uint8_t free_a;
    uint8_t free_b;

    iEdgeListUpdateMovingEdgePositions(edges);
    edge = iEdgeFind(gobj, friendly, edges);
    if (!edge || !iEdgeValidate(edge, friendly, edges)) {
        return;
    }
    ok = 1;
    CollisionGobj2ConstrainingEdge(gobj, edges->faces, iEdgeBitArrayTest((uint32_t *)gobj->bits, 1) ? 24 : 12,
                                   mEdgeDetectionInfo + 0x1524, edge, (uint8_t *)edge + 32, &free_a, &free_b, box);
    if (gobj->bits[12] != 8) {
        ok = iEdgeCheckYRange(edge, box, friendly, edges);
    }
    if (!ok) {
        return;
    }
    if (free_a) {
        edge->flags &= ~1;
    } else {
        edge->flags |= 1;
        if (edges->mode_a != -1) {
            gobj->state->edge_modes |= 1 << edges->mode_a;
        }
    }
    if (free_b) {
        edge->flags &= ~2;
    } else {
        edge->flags |= 2;
        if (edges->mode_b != -1) {
            gobj->state->edge_modes |= 1 << edges->mode_b;
        }
    }
    if (edges->mode_any != -1) {
        gobj->state->edge_modes |= 1 << edges->mode_any;
    }
}

/* iFriendlyGobjPutUpFakeEdgePolys: name from the SF2 prototype SYPHON.MAP (prototype 0x800B6EE0, retail 0x800BC9FC, same 580 bytes,
   callees JoystickGobjShouldCollideWithEdges, EGSMathFIXMul, CollisionGobjAddFakeFace). For every edge in
   the list it builds a 192-unit tall quad just in front of the edge (pushed out along the edge normal
   by 8/4096) and adds it as a fake collision face facing back. Layouts partial. */
void iFriendlyGobjPutUpFakeEdgePolys(uint8_t *gobj, SfFpEdgeList *list)
{
    extern uint8_t JoystickGobjShouldCollideWithEdges(uint8_t *gobj);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void CollisionGobjAddFakeFace(uint8_t *gobj, SfFpFace *face, int32_t id, int32_t flags);
    SfFpFace face;
    SfFpVec a;
    SfFpVec b;
    SfFpVec n;
    SfFpVec d;
    SfFpEdge **edges;
    int32_t i;
    int32_t count;

    if (!JoystickGobjShouldCollideWithEdges(gobj)) {
        return;
    }
    i = 0;
    count = list->count;
    face.count = 4;
    edges = list->edges;
    for (; i < count; i++) {
        a = edges[i]->p0;
        b = edges[i]->p1;
        n = edges[i]->normal;
        d.x = EGSMathFIXMul(n.x, 8);
        d.y = EGSMathFIXMul(n.y, 8);
        d.z = EGSMathFIXMul(n.z, 8);
        a.x += d.x;
        a.y += d.y;
        a.z += d.z;
        b.x += d.x;
        b.y += d.y;
        b.z += d.z;
        face.v[0] = b;
        face.v[1] = a;
        face.v[2] = a;
        face.v[3] = b;
        face.v[2].y += 192;
        face.v[3].y += 192;
        face.normal.x = -n.x;
        face.normal.y = -n.y;
        face.normal.z = -n.z;
        CollisionGobjAddFakeFace(gobj, &face, edges[i]->id_68, 0);
    }
}

/* iEdgeGobjFindFloorEdgesAndPutUpFakePolys: SYPHON.MAP name by position (between iFriendlyGobjPutUpFakeEdgePolys and
 * iFriendlyGobjHandleEdges0, same 328-byte size and callees as the SF2 prototype: iFriendlyGobjGetEdge0 for each
 * edge record (116 bytes from +0x758), then iFriendlyGobjPutUpFakeEdgePolys). Model types 4/10/12 and the model's
 * bit flags 12 and 15 select the simple mode. */
void iEdgeGobjFindFloorEdgesAndPutUpFakePolys(uint8_t *gobj, uint8_t *edges)
{
    extern void iFriendlyGobjGetEdge0(uint8_t *gobj, uint8_t *edges, uint8_t *edge, uint8_t simple);
    extern void iFriendlyGobjPutUpFakeEdgePolys(uint8_t *gobj, uint8_t *edges, int32_t simple);
    uint8_t *model = *(uint8_t **)(gobj + 16);
    uint8_t simple = 0;
    int32_t i;

    if (model[12] == 4 || iEdgeBitArrayTest((uint32_t *)model, 12) || model[12] == 10 || iEdgeBitArrayTest((uint32_t *)model, 15) || model[12] == 12) {
        simple = 1;
    }
    *(int32_t *)(edges + 72) = 0;
    for (i = 0; i < *(int32_t *)(edges + 5360); i++) {
        iFriendlyGobjGetEdge0(gobj, edges, edges + 1880 + i * 116, simple);
    }
    iFriendlyGobjPutUpFakeEdgePolys(gobj, edges, simple);
}

/* Name from the SF2 prototype SYPHON.MAP (same 396-byte size as SF2 0x800B726C and single call to
   iFriendlyGobjHandleEdges). Drops edges whose bit 1 (tagged bit array at edge+0x45) is clear by swapping
   them with the last entry, then handles the remaining edges. */
void iFriendlyGobjHandleEdges0(uint8_t *gobj, SfEdgeList *list)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, SfEdgeList *list, SfEdgeList *edges);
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
    int32_t i;

    for (i = 0; i < list->count_48; i++) {
        if (!BIT_ARRAY_TEST(list->edges_4c[i] + 0x45, 1)) {
            iFriendlySwap(&list->edges_4c[i], &list->edges_4c[list->count_48 - 1], 4);
            list->count_48--;
        }
    }
    iFriendlyGobjHandleEdges(gobj, list, list);
}

void iFriendlyGobjHandleEdges0Jump(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x128);
}

void iFriendlyGobjHandleEdges4(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x250);
}

void iFriendlyGobjHandleEdges8(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x378);
}

void iFriendlyGobjHandleEdges8Up(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x4A0);
}

void iFriendlyGobjHandleEdges12(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x5C8);
}

/* SYPHON.MAP EdgeGobjUpdateAfterDisplay: 0x800b7498, after
 * iFriendlyGobjHandleEdges12 and before EdgeGobjUpdateBeforeCollision as in
 * retail (prototype 772 bytes, retail 780). Releases the 18 edge slots' bits in
 * the owner's mask at +0x154, then re-extracts edges from the near faces. */
void EdgeGobjUpdateAfterDisplay(uint8_t *gobj)
{
#define EDGE_RELEASE(base, off) \
    { \
        int32_t id = *(int32_t *)((base) + (off)); \
        if (id != -1) { \
            uint8_t *owner = *(uint8_t **)(gobj + 0xC); \
            *(int32_t *)(owner + 0x154) = *(int32_t *)(owner + 0x154) & ~(1 << id); \
        } \
    }
    uint8_t *work = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0x108);
    int32_t first = *(int32_t *)(work + 0x30F4);
    uint8_t *edges = work + 0x30F4;

    *(int8_t *)(work + 0x37E4) = 0;
    *(int32_t *)(work + 0x45E4) = 0;
    if (first != -1) {
        uint8_t *owner = *(uint8_t **)(gobj + 0xC);
        *(int32_t *)(owner + 0x154) = *(int32_t *)(owner + 0x154) & ~(1 << first);
    }
    EDGE_RELEASE(work, 0x30FC)
    EDGE_RELEASE(work, 0x30F8)
    EDGE_RELEASE(work, 0x321C)
    EDGE_RELEASE(work, 0x3224)
    EDGE_RELEASE(work, 0x3220)
    EDGE_RELEASE(work, 0x3344)
    EDGE_RELEASE(work, 0x334C)
    EDGE_RELEASE(work, 0x3348)
    EDGE_RELEASE(work, 0x346C)
    EDGE_RELEASE(edges, 0x380)
    EDGE_RELEASE(edges, 0x37C)
    EDGE_RELEASE(edges, 0x4A0)
    EDGE_RELEASE(edges, 0x4A8)
    EDGE_RELEASE(edges, 0x4A4)
    EDGE_RELEASE(edges, 0x5C8)
    EDGE_RELEASE(edges, 0x5D0)
    EDGE_RELEASE(edges, 0x5CC)
#undef EDGE_RELEASE
    iEdgeGobjExtractEdgesFromNearFaces(gobj, edges);
}

/* EdgeGobjUpdateBeforeCollision: SYPHON.MAP name. Fills the gobj's edge-detection work area (player record +264,
 * +12532) before collision: on level index 3 picks the grab mode word from the height (y < -96: 0xF09, else 0x800),
 * copies the position, the two hand bone positions (y negated), a reference position with the friendly reference
 * height, the intended climb direction, and the velocity (fixed point / 4096), then finds floor edges and puts up the
 * fake polys. Work-area field names are authored. */
void EdgeGobjUpdateBeforeCollision(uint8_t *gobj)
{
    typedef struct SfEdgeVec { int32_t x, y, z, w; } SfEdgeVec;
    typedef struct SfEdgeWork {
        uint8_t pad_000[1780];
        SfEdgeVec pos_6f4;
        uint8_t dir_704[16];
        int32_t vel_714[4];
        SfEdgeVec ref_724;
        SfEdgeVec hand0_734;
        SfEdgeVec hand1_744;
        uint8_t *anim_754;
    } SfEdgeWork;
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, int32_t mode);
    extern void JoystickGobjGetIntendedClimbDir(uint8_t *gobj, uint8_t *dir, int32_t mode);
    extern void iEdgeGobjFindFloorEdgesAndPutUpFakePolys(uint8_t *gobj, SfEdgeWork *work);
    uint8_t *base = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 264);
    SfEdgeWork *work = (SfEdgeWork *)(base + 12532);
    int32_t *p;

    if (sf2_level_index[0] == 3 && gobj && *(uint8_t **)(gobj + 12)) {
        if (*(int32_t *)(*(uint8_t **)(gobj + 12) + 4) < -96) {
            *(int32_t *)(base + 12552) = 3849;
        } else {
            *(int32_t *)(base + 12552) = 2048;
        }
    }
    work->pos_6f4 = **(SfEdgeVec **)(gobj + 12);
    p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
    work->hand0_734.x = p[5];
    work->hand0_734.y = p[6];
    work->hand0_734.z = p[7];
    work->hand0_734.y = -work->hand0_734.y;
    p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 8);
    work->hand1_744.x = p[5];
    work->hand1_744.y = p[6];
    work->hand1_744.z = p[7];
    work->hand1_744.y = -work->hand1_744.y;
    work->ref_724 = work->pos_6f4;
    work->ref_724.y = FriendlyGobjGetReferenceY(gobj, 0);
    JoystickGobjGetIntendedClimbDir(gobj, work->dir_704, 0);
    work->vel_714[0] = *(int32_t *)(*(uint8_t **)(gobj + 12) + 96) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 112);
    work->vel_714[1] = *(int32_t *)(*(uint8_t **)(gobj + 12) + 100) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 116);
    work->vel_714[2] = *(int32_t *)(*(uint8_t **)(gobj + 12) + 104) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 120);
    work->vel_714[0] /= 4096;
    work->vel_714[1] /= 4096;
    work->vel_714[2] /= 4096;
    work->anim_754 = *(uint8_t **)(gobj + 8) + 40;
    iEdgeGobjFindFloorEdgesAndPutUpFakePolys(gobj, work);
}

/* iEdgeGobjExtractEdgesFromNearFaces: SYPHON.MAP name by position (SF2 order EdgeGobjUpdateBeforeCollision, iEdgeGobjExtractEdgesFromNearFaces, iFriendlyGobjEdgeProcess; same size; callees GTEMath_VectorNormal, EGSFrameTransformPoint, global gGobjArray). Walks the gobj's near-face list and appends each flagged face edge (2 bits per edge in the face's edge mask) to the edge work block (up to 30 x 116-byte edges at +1880, count at +5360): end points ordered by the face normal, direction, horizontal perpendicular, climb flag from the face's flag byte, owning gobj (face info bits 4..13) and the end points in that gobj's frame; edges already present only get the climb flag. Field names are authored. */
void iEdgeGobjExtractEdgesFromNearFaces(uint8_t *gobj, void *work_)
{
    typedef struct SfXeVec { int32_t x, y, z, w; } SfXeVec;

    typedef struct SfXeEdge {
        SfXeVec a;
        SfXeVec b;
        SfXeVec d;
        SfXeVec perp;
        uint8_t pad_40[4];
        uint32_t sides : 2;
        uint32_t climb : 1;
        uint32_t pad_bits : 5;
        uint32_t type : 8;
        uint32_t pad_bits2 : 16;
        SfXeVec a_local;
        SfXeVec b_local;
        uint8_t *gobj;
        uint8_t pad_6c[8];
    } SfXeEdge;

    typedef struct SfXeWork {
        uint8_t pad_000[1880];
        SfXeEdge edges[30];
        int32_t count;
    } SfXeWork;
    SfXeWork *work = (SfXeWork *)work_;

    typedef struct SfXeFace {
        uint8_t pad_00[4];
        uint8_t *flags;
        int16_t *normal;
        uint8_t pad_0c[6];
        uint16_t info;
        int32_t count;
        int16_t *verts[4];
    } SfXeFace;

    typedef struct SfXeNode {
        uint8_t pad_00[4];
        struct SfXeNode *next;
        SfXeFace face;
    } SfXeNode;
    extern uint8_t **sGobjArray __asm__("gGobjArray");
    SfXeNode *node;
    SfXeFace *face;
    SfXeEdge *e;
    int32_t normal[4];
    uint8_t mask;
    uint8_t bit;
    uint8_t *p;
    int16_t **verts;
    int32_t count;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t idx;
    uint8_t *frame;

    for (node = *(SfXeNode **)(*(uint8_t **)(gobj + 8) + 40); node; node = node->next) {
        face = &node->face;
        mask = *face->flags;
        if (mask == 0) {
            continue;
        }
        if (face->count == 4) {
            p = face->flags - 1;
        } else {
            p = face->flags - 12;
        }
        bit = (*p >> 3) & 1;
        count = face->count;
        verts = face->verts;
        normal[0] = face->normal[0];
        normal[1] = face->normal[1];
        normal[2] = face->normal[2];
        for (i = 0; i < count; i++) {
            if (!((mask >> (i * 2)) & 3)) {
                continue;
            }
            if (work->count >= 30) {
                return;
            }
            j = i + 1;
            e = &work->edges[work->count];
            if (j == count) {
                j = 0;
            }
            if (normal[1] >= 2896) {
                e->a.x = verts[i][0];
                e->a.y = verts[i][1];
                e->a.z = verts[i][2];
                e->b.x = verts[j][0];
                e->b.y = verts[j][1];
                e->b.z = verts[j][2];
            } else {
                e->a.x = verts[j][0];
                e->a.y = verts[j][1];
                e->a.z = verts[j][2];
                e->b.x = verts[i][0];
                e->b.y = verts[i][1];
                e->b.z = verts[i][2];
            }
            e->d.x = e->b.x - e->a.x;
            e->d.y = e->b.y - e->a.y;
            e->d.z = e->b.z - e->a.z;
            for (k = 0; k < work->count; k++) {
                if (work->edges[k].a.x == e->a.x && work->edges[k].a.y == e->a.y && work->edges[k].a.z == e->a.z &&
                    work->edges[k].b.x == e->b.x && work->edges[k].b.y == e->b.y && work->edges[k].b.z == e->b.z) {
                    break;
                }
            }
            if (k >= work->count) {
            e->perp.x = -e->d.z;
            e->perp.y = 0;
            e->perp.z = e->d.x;
            GTEMath_VectorNormal((uint32_t *)&e->perp, (uint32_t *)&e->perp);
            e->gobj = 0;
            e->type = (mask >> (i * 2)) & 3;
            e->climb = bit;
            idx = ((uint32_t)face->info << 18 >> 22) - 1;
            if (idx >= 0 && *(uint8_t **)(sGobjArray[idx] + 12)) {
                e->gobj = sGobjArray[idx];
            }
            if (e->gobj) {
                frame = *(uint8_t **)(*(uint8_t **)(e->gobj + 8) + 12);
                EGSFrameTransformPoint((uint32_t *)&e->a, 0, (SfFrame *)frame, (uint32_t *)&e->a_local);
                EGSFrameTransformPoint((uint32_t *)&e->b, 0, (SfFrame *)frame, (uint32_t *)&e->b_local);
            }
                work->count++;
            } else if (bit) {
                work->edges[k].climb = 1;
            }
        }
    }
}

/* iFriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (prototype 0x800BB9A8, retail 0x800BD944,
   904 bytes, followed by FriendlyGobjEdgeProcess). Once per frame it snapshots the game object's position,
   two bone vectors and its velocity into the friendly-edge work area, links up and classifies the
   collected edges, then runs the edge handler selected by the mode (switch, jump table 0x8010B52C).
   Callee names from the same MAP (the first call is JoystickGobjGetIntendedClimbDir).
   The work-area layout is partial (offsets as in retail). */
void iFriendlyGobjEdgeProcess(SfFeGobj *gobj, int32_t mode)
{
    extern void JoystickGobjGetIntendedClimbDir(SfFeGobj *gobj, uint8_t *area, int32_t jump);
    extern int32_t FriendlyGobjGetReferenceY(SfFeGobj *gobj, int32_t mode);
    extern void iFriendlyLinkUpEdges(SfFeWork *work);
    extern void iFriendlyGobjClassifyEdge(SfFeGobj *gobj, SfFeWork *work, uint8_t *edge);
    extern void iFriendlyGobjHandleEdges0(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges0Jump(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges4(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges8(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges8Up(SfFeGobj *gobj, SfFeWork *work);
    extern void iFriendlyGobjHandleEdges12(SfFeGobj *gobj, SfFeWork *work);
    uint8_t *base = *(uint8_t **)(gobj->player + 264);
    SfFeWork *work = (SfFeWork *)(base + 12532);
    SfFeBone *bone;
    SfFeMotion *motion;
    int32_t i;

    JoystickGobjGetIntendedClimbDir(gobj, base + 14328, mode == 3 || mode == 5);
    if (!work->processed) {
        work->processed = 1;
        work->pos = *gobj->pos;
        bone = gobj->info->skeleton->bone32;
        work->bone0[0] = bone->x;
        work->bone0[1] = bone->y;
        work->bone0[2] = bone->z;
        work->bone0[1] = -work->bone0[1];
        bone = gobj->info->skeleton->bone8;
        work->bone1[0] = bone->x;
        work->bone1[1] = bone->y;
        work->bone1[2] = bone->z;
        work->bone1[1] = -work->bone1[1];
        work->ref = work->pos;
        work->ref.y = FriendlyGobjGetReferenceY(gobj, 0);
        work->vel[0] = ((SfFeMotion *)gobj->pos)->a[0] + ((SfFeMotion *)gobj->pos)->b[0];
        work->vel[1] = ((SfFeMotion *)gobj->pos)->a[1] + ((SfFeMotion *)gobj->pos)->b[1];
        work->vel[2] = ((SfFeMotion *)gobj->pos)->a[2] + ((SfFeMotion *)gobj->pos)->b[2];
        work->vel[0] /= 4096;
        work->vel[1] /= 4096;
        work->vel[2] /= 4096;
        work->ptr_0754 = (uint8_t *)gobj->info + 40;
        iFriendlyLinkUpEdges(work);
        work->handler[0].done = 0;
        work->handler[1].done = 0;
        work->handler[2].done = 0;
        work->handler[3].done = 0;
        work->handler[4].done = 0;
        work->last_done = 0;
        work->handler[0].count = 0;
        work->handler[1].count = 0;
        work->handler[2].count = 0;
        work->handler[3].count = 0;
        work->handler[4].count = 0;
        work->last_count = 0;
        for (i = 0; i < work->edge_count; i++) {
            iFriendlyGobjClassifyEdge(gobj, work, (uint8_t *)work + 1880 + i * 116);
        }
    }
    switch (mode) {
    case 2:
        if (!work->handler[0].done) {
            work->handler[0].done = 1;
            iFriendlyGobjHandleEdges0(gobj, work);
        }
        break;
    case 3:
        if (!work->handler[1].done) {
            work->handler[1].done = 1;
            iFriendlyGobjHandleEdges0Jump(gobj, work);
        }
        break;
    case 4:
        if (!work->handler[2].done) {
            work->handler[2].done = 1;
            iFriendlyGobjHandleEdges4(gobj, work);
        }
        break;
    case 5:
        if (!work->handler[3].done) {
            work->handler[3].done = 1;
            iFriendlyGobjHandleEdges8(gobj, work);
        }
        break;
    case 21:
        if (!work->handler[4].done) {
            work->handler[4].done = 1;
            iFriendlyGobjHandleEdges8Up(gobj, work);
        }
        break;
    case 6:
        if (!work->last_done) {
            work->last_done = 1;
            iFriendlyGobjHandleEdges12(gobj, work);
        }
        break;
    }
}

/* iFriendlyGobjEdgeObjectIsMoving (retail 0x800BDCCC, 140 bytes): AUTHORED name (as in SF3 main-b).
   The prototype SYPHON.MAP has no symbol for this helper; it lies inside the prototype's
   FriendlyGobjEdgeProcess range, and the real FriendlyGobjEdgeProcess (retail 0x800BDD58) calls it.
   Returns 1 when the gobj's type-7 edge object moves faster than 0x8000. */
int32_t iFriendlyGobjEdgeObjectIsMoving(uint8_t *gobj)
{
    typedef struct { int32_t v[4]; } SfVec4;
    extern void EGSMath_VectorModulus(SfVec4 *, int32_t *);
    uint8_t *edge = *(uint8_t **)(gobj + 0x68);
    uint8_t *p;
    SfVec4 v;
    int32_t len;
    if (edge != 0 && edge[0x26] == 7) {
        p = *(uint8_t **)(edge + 0xC);
        if (p == 0)
            return 0;
        v = *(SfVec4 *)(p + 0x20);
        EGSMath_VectorModulus(&v, &len);
        if (len > 0x8000)
            return 1;
    }
    return 0;
}

/* FriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (prototype 0x800BBD30, retail
   0x800BDD58, 960 bytes; the prototype range also holds the helper iFriendlyGobjEdgeObjectIsMoving,
   authored name, retail 0x800BDCCC). For player 1 or 2 it runs
   iFriendlyGobjEdgeProcess (on the scratchpad stack unless GetSp() says the stack is already there),
   then, when the edge mode is enabled for the object, picks the matching edge record (switch, jump
   table 0x8010B57C) and optionally copies it into the object's grab-edge state (mode 6 also copies it
   into the camera data). Returns 1 when an edge was found. Work-area layout partial. */
int32_t FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t mode, uint8_t copy)
{
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *mFriendlyPlayer2[] __asm__("gPlayerInfo+0x55C");
    extern int32_t GetSp(void);
    extern void iFriendlyGobjEdgeProcess(uint8_t *gobj, int32_t mode);
    extern uint8_t iFriendlyGobjEdgeObjectIsMoving(SfFepEdge *edge);
    SfFepEdge *edge = 0;
    int32_t kind = 0;
    uint8_t *work = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 264) + 12532;
    SfFepState *state;
    SfFepGrab *grab;

    if (gobj != gPlayerInfo[0] && gobj != mFriendlyPlayer2[0]) {
        goto fail;
    }
    if (mode == 14) {
        kind = 1;
        mode = 5;
    } else if (mode == 13) {
        kind = 2;
        mode = 5;
    } else if (mode == 5) {
        kind = 3;
    }
    if (GetSp() > 0) {
        iFriendlyGobjEdgeProcess(gobj, mode);
    } else {
        SF_SCRATCHPAD_ASM_CALL2(iFriendlyGobjEdgeProcess, gobj, mode);
    }
    state = *(SfFepState **)(gobj + 12);
    if (!(state->edge_modes & (1 << mode))) {
        goto fail;
    }
    if (!gobj) {
        goto fail;
    }
    if (!state) {
        goto fail;
    }
    if (!state->grab) {
        goto fail;
    }
    grab = (SfFepGrab *)state->grab;
    switch (mode) {
    case 2:
        if (work[176]) {
            edge = (SfFepEdge *)(work + 180);
        }
        break;
    case 3:
        if (work[472]) {
            edge = (SfFepEdge *)(work + 476);
        }
        break;
    case 4:
        if (work[768]) {
            edge = (SfFepEdge *)(work + 772);
        }
        break;
    case 5:
        if ((kind == 1 && ((*(SfFepState **)(gobj + 12))->edge_modes & 0x4000))
            || (kind == 2 && ((*(SfFepState **)(gobj + 12))->edge_modes & 0x2000))
            || kind == 3) {
            if (work[1064]) {
                edge = (SfFepEdge *)(work + 1068);
            }
        }
        break;
    case 21:
        if (work[1360]) {
            edge = (SfFepEdge *)(work + 1364);
        }
        break;
    case 6:
        if (work[1656]) {
            edge = (SfFepEdge *)(work + 1660);
        }
        break;
    }
    if (!edge) {
        goto fail;
    }
    if ((mode == 4 || mode == 21) && iFriendlyGobjEdgeObjectIsMoving(edge)) {
        goto fail;
    }
    if (!edge) {
        goto fail;
    }
    if (copy) {
        grab->data.p0 = edge->p0;
        grab->data.p1 = edge->p1;
        grab->data.p2 = edge->p2;
        grab->data.a = edge->a;
        grab->data.d[0] = edge->b[0] - edge->a.v[0];
        grab->data.d[1] = edge->b[1] - edge->a.v[1];
        grab->data.d[2] = edge->b[2] - edge->a.v[2];
        grab->data.kind_e8 = edge->kind_68;
        if (mode == 6) {
            *(SfFepGrabData *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 616) = grab->data;
        }
    }
    return 1;
fail:
    return 0;
}

uint8_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj)
{
    uint8_t *edge;
    uint8_t *owner;
    uint8_t *result;
    SfFrame *frame;
    if (gobj != 0) {
        gobj = *(uint8_t **)(gobj + 0xC);
        if (gobj != 0) {
            edge = *(uint8_t **)(gobj + 0x158);
            if (edge != 0) {
                owner = *(uint8_t **)(edge + 0xE8);
                result = edge + 0x98;
                if (owner != 0) {
                    frame = *(SfFrame **)(*(uint8_t **)(owner + 8) + 0xC);
                    EGSFrameTransformPoint((uint32_t *)(edge + 0xC8), frame, 0, (uint32_t *)result);
                    EGSFrameTransformVector((uint32_t *)(edge + 0xD8), frame, 0, (uint32_t *)(edge + 0xA8));
                    *(int32_t *)(edge + 0xBC) = 0;
                    *(int32_t *)(edge + 0xB8) = -*(int32_t *)(edge + 0xB0);
                    *(int32_t *)(edge + 0xC0) = *(int32_t *)(edge + 0xA8);
                    GTEMath_VectorNormal((uint32_t *)(edge + 0xB8), (uint32_t *)(edge + 0xB8));
                }
                return result;
            }
        }
    }
    return 0;
}

void EdgeGobjGetUpdatedJumpUpGrabEdge(uint8_t *gobj)
{
    typedef struct { int32_t w[21]; } SfGrabEdge;
    extern uint8_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    *(SfGrabEdge *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x98) =
        *(SfGrabEdge *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC) + 0x268);
    EdgeGobjGetUpdatedGrabEdge(gobj);
}
