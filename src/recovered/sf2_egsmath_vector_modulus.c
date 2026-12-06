#include "sf/recovered.h"

/* EGSMath_VectorModulus: SYPHON.MAP name. Length of an integer vector into *out: components beyond 1712317 fall back
 * to the fuzzy distance from the origin (EGSGeometry_GetFuzzyDistancePoint2Point); all below 26755 use the exact
 * integer square root of the sum of squares (SquareRoot0); otherwise the squares are taken in 20.12 fixed point
 * (EGSMathFIXMul, zero components skipped) and SquareRoot12 is used. Returns 0. */
int32_t EGSMath_VectorModulus(int32_t *v, int32_t *out)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfModulusVec;
    extern int32_t SquareRoot0(int32_t v);
    extern int32_t SquareRoot12(int32_t v);
    SfModulusVec sq = { 0, 0, 0, 0 };
    SfModulusVec origin = { 0, 0, 0, 0 };
#define EGS_ABS(a) abs(a)
    if (EGS_ABS(v[0]) > 1712317 || EGS_ABS(v[1]) > 1712317 || EGS_ABS(v[2]) > 1712317) {
        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&origin, v, out);
        return 0;
    }
    if (EGS_ABS(v[0]) >= 26755 || EGS_ABS(v[1]) >= 26755 || EGS_ABS(v[2]) >= 26755) {
        if (v[0] != 0)
            sq.vx = EGSMathFIXMul(v[0], v[0]);
        if (v[1] != 0)
            sq.vy = EGSMathFIXMul(v[1], v[1]);
        if (v[2] != 0)
            sq.vz = EGSMathFIXMul(v[2], v[2]);
        *out = SquareRoot12(sq.vx + sq.vy + sq.vz);
    } else {
        *out = SquareRoot0(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    }
    return 0;
}