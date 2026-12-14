#include "sf/recovered.h"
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
