#include "sf/recovered.h"

int EGSGeometry_RotationMatrixToAngleYXZ(short *m, int *angles)
{
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(int *, int *);
    extern void EGSGeometry_VectorReverseRotateYXZ(int *, int *, int *);
    int x[4];
    int y[4];
    int z[4];
    int r[4];
    x[0] = m[0];
    x[1] = m[3];
    x[2] = m[6];
    y[0] = m[1];
    y[1] = m[4];
    y[2] = m[7];
    z[0] = m[2];
    z[1] = m[5];
    z[2] = m[8];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(z, angles);
    if (!z[0] && !z[2])
        angles[1] = 0;
    else
        angles[1] = ratan2(z[0], z[2]);
    r[0] = angles[0];
    r[1] = angles[1];
    r[2] = 0;
    EGSGeometry_VectorReverseRotateYXZ(x, r, x);
    angles[2] = ratan2(x[1], x[0]);
    return 0;
}
