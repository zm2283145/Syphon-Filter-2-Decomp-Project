#include "sf/recovered.h"

/* CollisionGobj2ConstrainingEdge: SYPHON.MAP name by position (SF2 order CollisionGobjBasicInit, CollisionGobj2ConstrainingEdge, CollisionGobjSetGrabInfo; same size, callees GTEMath_VectorNormal and EGSMathFIXMul x12). Tests the gobj's reference point(s) (body position, or the two hand bones for object type 8, plus an offset) against an edge plane through 'point' along 'edge': sets the two hit flags and the push-out vector (halved when both sides hit). The dot product goes through an addressable local (EDGE_DOT macro) as retail reloads it after each push store. Parameter names are authored. */

void CollisionGobj2ConstrainingEdge(uint8_t *gobj, int32_t radius, int32_t radius_hand, int32_t *offset,
                                    int32_t *point, int32_t *edge, uint8_t *hit_a, uint8_t *hit_b,
                                    int32_t *push)
{
    typedef struct SfEdgeCVec { int32_t x, y, z, w; } SfEdgeCVec;
#define EDGE_DOT(a, b, out) (*(out) = EGSMathFIXMul((a)->x, (b)->x) + EGSMathFIXMul((a)->y, (b)->y) + EGSMathFIXMul((a)->z, (b)->z))
    SfEdgeCVec a;
    SfEdgeCVec b;
    SfEdgeCVec n;
    SfEdgeCVec end;
    SfEdgeCVec d;
    int32_t dot;
    int32_t dist;
    int32_t r;
    uint8_t ha = 0;
    uint8_t hb = 0;
    int32_t *p;

    if (push) {
        push[0] = 0;
        push[1] = 0;
        push[2] = 0;
    }
    if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
        p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
        a.x = p[5];
        a.y = p[6];
        a.z = p[7];
        a.y = -a.y;
        a.x += offset[0];
        a.y += offset[1];
        a.z += offset[2];
        p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 8);
        b.x = p[5];
        b.y = p[6];
        b.z = p[7];
        b.y = -b.y;
        b.x += offset[0];
        b.y += offset[1];
        b.z += offset[2];
        r = radius_hand;
    } else {
        p = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        a.x = p[5];
        a.y = p[6];
        a.z = p[7];
        a.y = -a.y;
        a.x += offset[0];
        a.y += offset[1];
        a.z += offset[2];
        b = a;
        r = radius;
    }
    GTEMath_VectorNormal((uint32_t *)edge, (uint32_t *)&n);
    end.x = point[0] + edge[0];
    end.y = point[1] + edge[1];
    end.z = point[2] + edge[2];
    d.x = point[0] - a.x;
    d.y = point[1] - a.y;
    d.z = point[2] - a.z;
    EDGE_DOT(&d, &n, &dot);
    dist = -dot;
    if (dist < r) {
        ha = 1;
        if (push) {
            push[0] = EGSMathFIXMul(n.x, r - dist);
            push[1] = EGSMathFIXMul(n.y, r + dot);
            push[2] = EGSMathFIXMul(n.z, r + dot);
        }
    }
    d.x = end.x - b.x;
    d.y = end.y - b.y;
    d.z = end.z - b.z;
    EDGE_DOT(&d, &n, &dot);
    if (dot < r) {
        hb = 1;
        if (push) {
            push[0] = EGSMathFIXMul(n.x, -r + dot);
            push[1] = EGSMathFIXMul(n.y, -r + dot);
            push[2] = EGSMathFIXMul(n.z, -r + dot);
        }
    }
    if (push && ha && hb) {
        push[0] /= 2;
        push[1] /= 2;
        push[2] /= 2;
    }
    if (hit_a) {
        *hit_a = ha;
    }
    if (hit_b) {
        *hit_b = hb;
    }
}