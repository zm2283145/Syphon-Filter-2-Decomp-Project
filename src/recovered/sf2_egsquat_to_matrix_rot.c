#include "sf/recovered.h"

void EGSQuatToMatrixRot(int32_t *q, int16_t *m)
{
    int32_t x2 = q[1] * 2;
    int32_t y2 = q[2] * 2;
    int32_t z2 = q[3] * 2;
    int32_t xx = q[1] * x2;
    int32_t xy = q[1] * y2;
    int32_t xz = q[1] * z2;
    int32_t yy = q[2] * y2;
    int32_t yz = q[2] * z2;
    int32_t zz = q[3] * z2;
    int32_t wx = q[0] * x2;
    int32_t wy = q[0] * y2;
    int32_t wz = q[0] * z2;

    m[0] = 4096 - (yy + zz) / 4096;
    m[1] = (xy - wz) / 4096;
    m[2] = (xz + wy) / 4096;
    m[3] = (xy + wz) / 4096;
    m[4] = 4096 - (xx + zz) / 4096;
    m[5] = (yz - wx) / 4096;
    m[6] = (xz - wy) / 4096;
    m[7] = (yz + wx) / 4096;
    m[8] = 4096 - (xx + yy) / 4096;
}
