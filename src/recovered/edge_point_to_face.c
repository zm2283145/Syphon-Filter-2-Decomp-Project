#include "sf/recovered.h"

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
