#include "sf/recovered.h"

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
