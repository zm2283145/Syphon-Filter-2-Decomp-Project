#include "sf/recovered.h"

int32_t iEGSGeometryINT_PointProjectOnPlaneAlongY(int32_t *point, int32_t *origin, int32_t *e1, int32_t *e2, int32_t *y)
{
    int32_t v[3];
    int32_t e2x = e2[0];
    int32_t e1z = e1[2];
    int32_t dx = point[0] - origin[0];
    int32_t dz = point[2] - origin[2];
    int32_t e1x = e1[0];
    int32_t e2z = e2[2];

    v[2] = e2x * e1z - e2z * e1x;
    v[0] = dz * e2x - dx * e2z;
    v[1] = dx * e1z - dz * e1x;
    if (v[2] != 0) {
        *y = origin[1] + (v[0] * e1[1] + v[1] * e2[1]) / v[2];
        return 1;
    }
    return 0;
}