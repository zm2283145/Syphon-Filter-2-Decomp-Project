#include "sf/recovered.h"

int32_t EGSMathFIX_VectorClipToLength(void *v_arg, int32_t max, void *out_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;
    extern void EGSMath_VectorModulus(SfVector *v, int32_t *len);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int abs(int);
    SfVector *v = v_arg;
    SfVector *out = out_arg;
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = EGSMathFIXDiv(v->vx, len);
            out->vy = EGSMathFIXDiv(v->vy, len);
            out->vz = EGSMathFIXDiv(v->vz, len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}
