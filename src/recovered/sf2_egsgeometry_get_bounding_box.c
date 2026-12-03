#include "sf/recovered.h"

int EGSGeometry_GetBoundingBox(int32_t *points, int count, int32_t *box)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    Vec mn;
    Vec mx;
    Vec *p;
    int i;
    int t;

    if (points == 0 || count <= 0 || box == 0) {
        return 1;
    }
    mn = *(Vec *)points;
    mx = *(Vec *)points;
    for (i = 1; i < count; i++) {
        p = (Vec *)points + i;
        t = p->x; if (mn.x < t) t = mn.x; mn.x = t;
        t = p->y; if (mn.y < t) t = mn.y; mn.y = t;
        t = p->z; if (mn.z < t) t = mn.z; mn.z = t;
        t = p->x; if (t < mx.x) t = mx.x; mx.x = t;
        t = p->y; if (t < mx.y) t = mx.y; mx.y = t;
        t = p->z; if (t < mx.z) t = mx.z; mx.z = t;
    }
    ((Vec *)box)[0] = mn;
    ((Vec *)box)[1] = mx;
    return 0;
}
