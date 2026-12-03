#include "sf/recovered.h"

int EGSFrameSetRotationYXZ(void *frame, int flags, void *rotation_arg)
{
    typedef struct { int16_t m[3][3]; int32_t t[3]; } MATRIX;
    typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    extern int EGSFrameGetRotationMatrix_l(void *frame, int flags, MATRIX *m) __asm__("EGSFrameGetRotationMatrix");
    extern int EGSFrameSetRotationMatrix(void *frame, int flags, MATRIX *m);
    extern void EGSFrameRotationMatrixOrthonormalize(void *frame);
    extern void *memset(void *dst, int c, unsigned int n);
    extern MATRIX *RotMatrixYXZ(SVECTOR *r, MATRIX *m);
    extern MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
    VECTOR *rotation = rotation_arg;
    MATRIX m;
    SVECTOR angles;
    SVECTOR r;

    memset(&r, 0, sizeof(r));
    r.vx = rotation->vx;
    r.vy = rotation->vy;
    r.vz = rotation->vz;
    angles = r;
    {
        MATRIX *pm = &m;

        RotMatrixYXZ(&angles, pm);
        return EGSFrameSetRotationMatrix(frame, flags, pm);
    }
}
