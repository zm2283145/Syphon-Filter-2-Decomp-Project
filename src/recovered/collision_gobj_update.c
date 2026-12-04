#include "sf/recovered.h"

/* CollisionGobjUpdate (SYPHON.MAP; port of SF3 main-b): per-frame collision update - clears the transient flags, runs\n * the mode update (grab / detector motion), the low-ceiling push, the position update and the fall/in-air/rotation\n * updates. */
void CollisionGobjUpdate(uint8_t *gobj)
{
#define COLLISION(g) (*(uint8_t **)((g) + 0x0c))
#define COLLISION_FLAGS(g) (*(uint32_t *)(COLLISION(g) + 0x154))
#define COLLISION_MODE(g) (*(SfCollisionMode **)(COLLISION(g) + 0x160))
    extern void iCollisionGobjUpdateModeGrab(uint8_t *gobj);
    extern void iCollisionGobjUpdateModeDetectorMotion(uint8_t *gobj);
    extern void iCollisionGobjHandleLowCeiling(uint8_t *gobj);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    extern void iCollisionGobjUpdateFallState(uint8_t *gobj);
    extern void iCollisionGobjUpdateInAir(uint8_t *gobj);
    extern void iCollisionGobjUpdateRotation(uint8_t *gobj);
    SfCollisionMode *mode;

    COLLISION_FLAGS(gobj) &= ~0x100000;
    COLLISION_FLAGS(gobj) &= ~0x40000;
    COLLISION_FLAGS(gobj) &= ~0x1000000;
    COLLISION_FLAGS(gobj) &= ~2;
    COLLISION_FLAGS(gobj) &= ~1;
    switch (COLLISION_MODE(gobj)->mode_00) {
    case 1:
        iCollisionGobjUpdateModeGrab(gobj);
        break;
    case 3:
        iCollisionGobjUpdateModeDetectorMotion(gobj);
        break;
    default:
        return;
    }
    mode = COLLISION_MODE(gobj);
    mode->push_08[0] = 0;
    mode->push_08[1] = 0;
    mode->push_08[2] = 0;
    mode->enable_11c[0] = 1;
    mode->enable_11c[1] = 1;
    mode->enable_11c[2] = 1;
    mode->flags_04 |= 4;
    iCollisionGobjHandleLowCeiling(gobj);
    if ((*(uint8_t **)(gobj + 8))[10] & 2 || COLLISION_MODE(gobj)->mode_00 == 1)
        MovementGobjUpdatePosition(gobj, 1, 0);
    EGSFrameUpdateHierarchy(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c));
    iCollisionGobjUpdateFallState(gobj);
    iCollisionGobjUpdateInAir(gobj);
    iCollisionGobjUpdateRotation(gobj);
#undef COLLISION
#undef COLLISION_FLAGS
#undef COLLISION_MODE
}
