#include "sf/recovered.h"

int EGSMathINT_VectorScaleToLength(int *in, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int modulus;
    int m;

    EGSMath_VectorModulus(in, &modulus);
    m = modulus;
    if (m == 0) {
        return 7;
    }
    out[0] = in[0] * length / m;
    out[1] = in[1] * length / m;
    out[2] = in[2] * length / m;
    return 0;
}
