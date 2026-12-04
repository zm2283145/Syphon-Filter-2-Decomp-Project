#include "sf/recovered.h"

/* ShadowCalculateProjectionMatrix (SYPHON.MAP name; SF2 prototype 0x800AA240, 1060 bytes, same callees
 * EGSGeometryINT_PointProjectOnPlaneAlongY and EGSMathFIX_VectorScaleToLength). Builds the matrix that projects
 * onto the plane with the given normal along Y: the X and Z unit axes are scaled down, dropped onto the plane (their
 * Y taken from the projection, iShadowProjectAxis in sf/recovered.h) and scaled back up; when both projections
 * succeed the axes (clamped to a length of 32358 when a component would overflow) and the normal become the matrix
 * columns with a zero translation. Returns whether the projection succeeded. The constant initial values are retail
 * .rdata 0x8010B310 and 0x8010B410-0x8010B44F (names are guesses). Ported unchanged from SF3 main-b. Local names are
 * authored. */

uint8_t ShadowCalculateProjectionMatrix(SfSpVec *normal, SfSpMatrix *matrix)
{
    extern void EGSMathFIX_VectorScaleToLength(SfSpVec *vector, int32_t length, SfSpVec *out);
    SfSpVec x = mShadowAxisX;
    SfSpVec y = mShadowAxisY;
    SfSpVec z = mShadowAxisZ;
    SfSpVec t = mShadowZero;
    uint8_t ok;

    ok = iShadowProjectAxis(&x, normal);
    if (ok) {
        ok = iShadowProjectAxis(&z, normal);
        if (ok) {
            y = *normal;
            if (x.x > 32358 || x.x < -32358 || x.y > 32358 || x.y < -32358 || x.z > 32358 || x.z < -32358)
                EGSMathFIX_VectorScaleToLength(&x, 32358, &x);
            if (z.x > 32358 || z.x < -32358 || z.y > 32358 || z.y < -32358 || z.z > 32358 || z.z < -32358)
                EGSMathFIX_VectorScaleToLength(&z, 32358, &z);
            matrix->m[0][0] = x.x;
            matrix->m[1][0] = x.y;
            matrix->m[2][0] = x.z;
            matrix->m[0][1] = y.x;
            matrix->m[1][1] = y.y;
            matrix->m[2][1] = y.z;
            matrix->m[0][2] = z.x;
            matrix->m[1][2] = z.y;
            matrix->m[2][2] = z.z;
            matrix->t[0] = t.x;
            matrix->t[1] = t.y;
            matrix->t[2] = t.z;
        }
    }
    return ok;
}