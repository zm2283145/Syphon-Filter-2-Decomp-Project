#include "sf/recovered.h"

int32_t EGSGeometry_VectorReverseRotateYXZ(struct SfRotVector { int32_t vx, vy, vz, pad; } *v, struct SfRotVector *angles, struct SfRotVector *out)
{
    typedef struct SfRotVector SfVector;
    typedef struct { int16_t vx, vy, vz, pad; } SfSVector;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } SfMatrix;
    extern void *memset_l(void *dst, int c, unsigned int n) __asm__("memset");
    extern SfMatrix *RotMatrixYXZ_l(SfSVector *r, SfMatrix *m) __asm__("RotMatrixYXZ");
    extern SfVector *ApplyMatrixLV_l(SfMatrix *m, SfVector *v, SfVector *out) __asm__("ApplyMatrixLV");
    extern SfVector *ApplyTransposeMatrixLV_l(SfMatrix *m, SfVector *v, SfVector *out) __asm__("ApplyTransposeMatrixLV");
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset_l(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ_l(&rot2, mp);
        ApplyTransposeMatrixLV_l(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}
