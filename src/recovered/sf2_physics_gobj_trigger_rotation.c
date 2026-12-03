#include "sf/recovered.h"

void PhysicsGobjTriggerRotation(uint8_t *gobj, int32_t *a, int32_t *b, int32_t scale)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern void OuterProduct12(int32_t *a, int32_t *b, Vec *out);
    extern int32_t SquareRoot12(int32_t value);
    extern int32_t ratan2(int32_t y, int32_t x);
    Vec axis;
    Vec rot;
    struct { int32_t x, y, z, pad[3]; } t;
    int32_t m;
    int32_t one;
    int32_t dot;
    int32_t sq;
    int32_t ang;
    uint8_t *info;

    OuterProduct12(a, b, &axis);
    GTEMath_VectorNormal((uint32_t *)&axis, (uint32_t *)&axis);
    dot = EGSMathFIXMul(a[0], b[0]) + EGSMathFIXMul(a[1], b[1]) + EGSMathFIXMul(a[2], b[2]);
    t.x = dot;
    t.z = dot;
    one = 4096;
    if (dot > one)
        t.z = one;
    else if (dot < -4096)
        t.z = -4096;
    else
        t.z = dot;
    sq = t.z * t.z / 4096;
    m = 4096;
    if (sq < 4096)
        m = sq;
    ang = ratan2(SquareRoot12(4096 - m), t.z);
    rot.x = axis.x * ang;
    rot.y = axis.y * ang;
    rot.z = axis.z * ang;
    rot.x = EGSMathFIXMul(rot.x, scale);
    rot.y = EGSMathFIXMul(rot.y, scale);
    rot.z = EGSMathFIXMul(rot.z, scale);
    info = *(uint8_t **)(gobj + 12);
    *(int32_t *)(info + 240) += rot.x;
    info = *(uint8_t **)(gobj + 12);
    *(int32_t *)(info + 244) += rot.y;
    info = *(uint8_t **)(gobj + 12);
    *(int32_t *)(info + 248) += rot.z;
}
