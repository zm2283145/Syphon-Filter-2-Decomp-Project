#include "sf/recovered.h"

/* EGSMath_VectorFuzzyModulus: SYPHON.MAP name. Cheap vector length estimate: sorts the absolute components so the
 * largest comes first (generic alignment-aware swap macro, as in the original engine) and returns
 * max + (other two) / 4 in *out. Returns 1. */
int EGSMath_VectorFuzzyModulus(int32_t *v, int32_t *out)
{
#define EGS_SWAP(x, y) \
    { \
        uint8_t *pa_ = (uint8_t *)&(x); \
        uint8_t *pb_ = (uint8_t *)&(y); \
        uint32_t n_ = sizeof(x); \
        int w_; \
        uint32_t al_ = (uint32_t)pa_ | (uint32_t)pb_ | n_; \
        if (al_ & 1) \
            w_ = 1; \
        else if (al_ & 2) \
            w_ = 2; \
        else \
            w_ = 4; \
        n_ /= w_; \
        while (n_--) { \
            switch (w_) { \
            case 4: { uint32_t t_ = *(uint32_t *)pa_; *(uint32_t *)pa_ = *(uint32_t *)pb_; *(uint32_t *)pb_ = t_; } break; \
            case 2: { uint16_t t_ = *(uint16_t *)pa_; *(uint16_t *)pa_ = *(uint16_t *)pb_; *(uint16_t *)pb_ = t_; } break; \
            case 1: { uint8_t t_ = *pa_; *pa_ = *pb_; *pb_ = t_; } break; \
            } \
            pa_ += w_; \
            pb_ += w_; \
        } \
    }
    int32_t a[3];
    int32_t y;
    int32_t z;

    a[0] = abs(v[0]);
    y = abs(v[1]);
    z = abs(v[2]);
    a[1] = y;
    a[2] = z;
    if (a[0] < a[1])
        EGS_SWAP(a[0], a[1]);
    if (a[0] < a[2])
        EGS_SWAP(a[0], a[2]);
    *out = a[0] + ((a[1] + a[2]) >> 2);
    return 1;
#undef EGS_SWAP
}