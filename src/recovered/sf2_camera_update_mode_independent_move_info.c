#include "sf/recovered.h"

void cameraUpdateModeIndependentMoveInfo(uint8_t *camera)
{
    struct vec4 { int x, y, z, w; };
    extern void updateBasicMoveInfo(uint8_t *, struct vec4 *, int);
    extern int EGSGeometry_RotationMatrixToAngleYXZ(short *, struct vec4 *);
    struct vec4 v;
    struct vec4 angles;
    struct { short m[9]; int t[3]; } mat;
    int *f = *(int **)(camera + 12);
    unsigned short *s;
    struct vec4 *p;
    v.x = f[5];
    v.y = f[6];
    v.z = f[7];
    v.y = -v.y;
    updateBasicMoveInfo(camera + 16, &v, 1);
    EGSFrameGetLocalZ(*(uint8_t **)(camera + 12), 0, camera + 112);
    s = *(unsigned short **)(camera + 12);
    mat.m[0] = s[0];
    mat.m[1] = -s[1];
    mat.m[2] = s[2];
    mat.m[3] = -s[3];
    mat.m[4] = s[4];
    mat.m[5] = -s[5];
    mat.m[6] = s[6];
    mat.m[7] = -s[7];
    mat.m[8] = s[8];
    p = &angles;
    EGSGeometry_RotationMatrixToAngleYXZ(mat.m, p);
    updateBasicMoveInfo(camera + 64, p, 1);
}
