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
