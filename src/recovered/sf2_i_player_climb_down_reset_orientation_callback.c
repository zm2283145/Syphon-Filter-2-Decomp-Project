#include "sf/recovered.h"

void iPlayerClimbDownResetOrientationCallback(uint8_t *movement)
{
    struct vec4 { int x, y, z, w; };
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(struct vec4 *, int *);
    struct vec4 dir;
    struct vec4 angles;
    short *m = *(short **)(*(uint8_t **)(movement + 8) + 12);
    uint8_t *c;
    struct vec4 *p = &dir;
    dir.x = m[2];
    dir.y = m[5];
    dir.z = m[8];
    dir.y = -dir.y;
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    angles.y = ratan2(dir.x, dir.z);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(p, &angles.x);
    angles.z = 0;
    *(struct vec4 *)(*(uint8_t **)(movement + 12) + 192) = angles;
    c = *(uint8_t **)(*(uint8_t **)(movement + 12) + 344);
    if (dir.y) {
        dir.y = 0;
        GTEMath_VectorNormal((void *)p, (void *)p);
    }
    *(struct vec4 *)(c + 24) = dir;
}
