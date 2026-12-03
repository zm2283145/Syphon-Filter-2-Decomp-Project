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
