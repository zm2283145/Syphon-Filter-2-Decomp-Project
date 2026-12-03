#include "sf/recovered.h"

int32_t CollisionInit(void)
{
    FriendlyInit();
    return 1;
}

int32_t iCollisionGobjUpdateModeDetectorMotion(uint8_t *gobj)
{
    extern void iCollisionGobj2Faces(uint8_t *gobj);
    iCollisionGobj2Faces(gobj);
    return 1;
}

void CollisionGobjBasicUpdate_Floor(uint8_t *gobj)
{
    extern void CollisionGobjBasicUpdate_LOS(uint8_t *gobj);
    extern void iCollisionGobjBasicUpdate_Floor(uint8_t *gobj);
    if (gobj[0x26] == 9) {
        CollisionGobjBasicUpdate_LOS(gobj);
    } else {
        iCollisionGobjBasicUpdate_Floor(gobj);
    }
}

void CollisionGobjReleaseModeGrabCAS(uint32_t index)
{
    extern void MovementGobjDetachFromParent(uint8_t *gobj);
    extern void CollisionGobjSetModeGrab(uint8_t *gobj, uint32_t on);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    MovementGobjDetachFromParent(object);
    *(uint32_t *)(*(uint8_t **)(object + 12) + 0x104) |= 0x200;
    CollisionGobjSetModeGrab(object, 0);
}

int32_t EGSCollideGetTransformedBox(uint8_t *gobj, uint32_t unused, void *box)
{
    extern int32_t EGSCollideGetUntransformedBox(uint8_t *gobj, int32_t *box);
    extern void collideTransformBox(int32_t *box, SfMatrixTranslation32View *matrix, void *out);
    int32_t local[8];
    SfMatrixTranslation32View matrix;
    const SfFrame *frame = *(const SfFrame **)(gobj + 12);
    EGSCollideGetUntransformedBox(gobj, local);
    EGSFrameGetMatrix(frame, 0, &matrix);
    collideTransformBox(local, &matrix, box);
    return 0;
}

void iCollisionGetIntersectSphere2Face(uint8_t *info)
{
    extern void iCollisionGetIntersectSphere2FacePlane(uint8_t *info);
    extern int32_t iCollisionIsIntersectPoint2CoplanarFace(uint8_t *point, SfAddress face, SfAddress normal);
    extern void iCollisionCalculateRelocation(uint8_t *info);
    uint32_t flags;
    iCollisionGetIntersectSphere2FacePlane(info);
    if (*(uint32_t *)(info + 0x38) & 8) {
        flags = (*(uint32_t *)(info + 0x38) & ~8) | ((iCollisionIsIntersectPoint2CoplanarFace(info + 0x44, *(SfAddress *)(info + 0x24), *(SfAddress *)(info + 0x30)) & 1) << 3);
        *(uint32_t *)(info + 0x38) = flags;
        if (flags & 8) {
            iCollisionCalculateRelocation(info);
        }
    }
}

int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t *velocity, int32_t friction, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus(velocity, &modulus);
    if (friction < modulus) {
        force[0] = EGSMathFIXMul(velocity[0], -friction);
        force[1] = EGSMathFIXMul(velocity[1], -friction);
        force[2] = EGSMathFIXMul(velocity[2], -friction);
        force[0] = EGSMathFIXDiv(force[0], modulus);
        force[1] = EGSMathFIXDiv(force[1], modulus);
        force[2] = EGSMathFIXDiv(force[2], modulus);
    } else {
        force[0] = -velocity[0];
        force[1] = -velocity[1];
        force[2] = -velocity[2];
    }
    return 1;
}

int32_t EGSCollideGetUntransformedBox(SfAddress anim, int32_t *box)
{
    int32_t result = EGSAnimGetBox((const SfAnim *)(uintptr_t)anim, 0, (SfBounds *)box);
    int32_t y;
    if (result != 0) {
        return result;
    }
    y = box[1];
    box[1] = -box[5];
    box[5] = -y;
    return 0;
}

uint32_t CollisionGobjGetInfo(SfAddress gobj, uint32_t *info)
{
    SfAddress collision;
    if (gobj == 0) {
        return 0;
    }
    collision = *(SfAddress *)(uintptr_t)(gobj + 0xcu);
    if (collision != 0) {
        *info = *(uint32_t *)(uintptr_t)(collision + 0x160u);
        return 1;
    }
    return 0;
}

uint32_t CollisionGobjBasicInit(SfAddress gobj, int16_t mode, int32_t a, int32_t b, int32_t c, int32_t d)
{
    SfAddress collision;
    if (gobj == 0) {
        return 0;
    }
    collision = *(SfAddress *)(uintptr_t)(gobj + 0xcu);
    if (collision == 0) {
        return 0;
    }
    *(uint8_t *)(uintptr_t)(collision + 0x102u) = 2;
    *(int16_t *)(uintptr_t)(collision + 0x106u) = mode;
    if (a < 0) {
        a = 0;
    }
    if (b < 0) {
        b = 4096;
    }
    if (c < 0) {
        c = 0;
    }
    if (d < 0) {
        d = 4096;
    }
    *(int16_t *)(uintptr_t)(collision + 0x118u) = a;
    *(int16_t *)(uintptr_t)(collision + 0x11au) = b;
    *(int16_t *)(uintptr_t)(collision + 0x11cu) = c;
    *(int16_t *)(uintptr_t)(collision + 0x11eu) = d;
    *(uint32_t *)(uintptr_t)(collision + 0x154u) = 0;
    return 1;
}

int32_t iCollisionINTVectorModulus(int32_t *vector)
{
    extern int32_t SquareRoot0(int32_t value);
    return SquareRoot0(vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2]);
}

int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *face, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus((int32_t *)(face + 0x68), &modulus);
    *force = EGSMathFIXMul(*(int32_t *)(face + 0x84), modulus);
    return 1;
}
