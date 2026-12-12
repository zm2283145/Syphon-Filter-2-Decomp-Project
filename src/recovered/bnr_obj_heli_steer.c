#include "sf/recovered.h"

/* The dispatcher supplies zero for both optional vector addresses.
 * The projection plane is the final 32 bytes of this module, reached via s7. */
uint8_t OBJ_HELI_127C(uint8_t *obj, int32_t mode, int32_t selector,
                      uint32_t tolerance, uint32_t limit, int32_t gain,
                      int32_t damping, int32_t tilt, int32_t turn,
                      int32_t rotationDrag, int32_t biasAddress, int32_t drag,
                      int32_t facingAddress)
{
    extern int32_t OBJ_HELI_0EA4(uint8_t *, int32_t, int32_t, int32_t,
                                 int32_t, int32_t, int32_t, int32_t *);
    extern void PhysicsGobjTriggerRotation(uint8_t *, int32_t *, int32_t *, int32_t);
    extern uint8_t EGSGeometryFIX_PointProjectOnPlaneAlongY(void *, void *, void *);
    extern SfSpPlane OBJ_HELI_D_2010;
#define bias ((int32_t *)(uintptr_t)biasAddress)
#define facing ((int32_t *)(uintptr_t)facingAddress)
    SfSpVec change;
    SfSpVec motion;
    SfSpVec correction;
    SfSpVec right;
    SfSpVec up;
    SfSpVec forward;
    SfSpVec direction;
    SfSpMatrix m;
    int16_t *src;
    uint8_t done;
    register int32_t x __asm__("$2");
    register int32_t z __asm__("$3");
    register int32_t sum __asm__("$4");
    int32_t diff, half, quarter;

    (*(uint8_t **)(obj + 12))[257] = 7;
    motion = *(SfSpVec *)(*(uint8_t **)(obj + 12) + 32);
    if (bias) {
        motion.x -= bias[0];
        motion.y -= bias[1];
        motion.z -= bias[2];
    }
    correction.x = EGSMathFIXMul(motion.x, -drag);
    correction.y = EGSMathFIXMul(motion.y, -drag);
    correction.z = EGSMathFIXMul(motion.z, -drag);
    *(int32_t *)(*(uint8_t **)(obj + 12) + 112) += correction.x;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 116) += correction.y;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 120) += correction.z;

    done = OBJ_HELI_0EA4(obj, mode, selector, tolerance, limit, gain, damping, &change.x);

    /* Convert the frame basis to movement coordinates by reversing Y. */
    src = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
    m.m[0][0] = src[0];
    m.m[0][1] = -src[1];
    m.m[0][2] = src[2];
    m.m[1][0] = -src[3];
    m.m[1][1] = src[4];
    m.m[1][2] = -src[5];
    m.m[2][0] = src[6];
    m.m[2][1] = -src[7];
    m.m[2][2] = src[8];
    right.x = m.m[0][0];
    right.y = m.m[1][0];
    right.z = m.m[2][0];
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    forward.x = m.m[0][2];
    forward.y = m.m[1][2];
    forward.z = m.m[2][2];
    GTEMath_VectorNormal((uint32_t *)&change, (uint32_t *)&direction);
    PhysicsGobjTriggerRotation(obj, &up.x, &direction.x, tilt);

    /* With no explicit heading, turn only above the fuzzy XZ speed threshold. */
    if (!facing) {
        x = motion.x;
        z = motion.z;
        if (x < 0)
            x = -x;
        if (z < 0)
            z = -z;
        __asm__("" : "=r"(x), "=r"(z) : "0"(x), "1"(z));
        sum = x + z;
        diff = x - z;
        half = sum >> 1;
        quarter = sum >> 2;
        if (diff < 0)
            diff = z - x;
        if (diff < half)
            sum -= quarter;
        else if (half + quarter >= diff)
            sum -= sum >> 3;
        if (sum <= 0xccc0)
            goto dampen;
    }
    if (facing) {
        direction = *(SfSpVec *)facing;
    } else {
        SfSpPlane plane;
        int32_t y;
        __builtin_memcpy(&plane, &OBJ_HELI_D_2010, sizeof(plane));
        plane.normal = up;
        EGSGeometryFIX_PointProjectOnPlaneAlongY(&motion, &plane, &y);
        direction.x = motion.x;
        direction.y = y;
        direction.z = motion.z;
    }
    GTEMath_VectorNormal((uint32_t *)&direction, (uint32_t *)&direction);
    PhysicsGobjTriggerRotation(obj, &forward.x, &direction.x, turn);
dampen:
    PhysicsGobjDampenRotation(obj, rotationDrag);
    return done;
#undef bias
#undef facing
}
