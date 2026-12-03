#include "sf/recovered.h"

int EGSMathFIX_VectorScaleToLength(int *vec, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int v[3];
    int mod;
    int *p = v;
    EGSMath_VectorModulus(vec, &mod);
    if (mod != 0) {
        p[0] = EGSMathFIXDiv(vec[0], mod);
        p[1] = EGSMathFIXDiv(vec[1], mod);
        p[2] = EGSMathFIXDiv(vec[2], mod);
        out[0] = EGSMathFIXMul(v[0], length);
        out[1] = EGSMathFIXMul(v[1], length);
        out[2] = EGSMathFIXMul(v[2], length);
        return 0;
    }
    return 7;
}
