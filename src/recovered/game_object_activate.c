#include "sf/recovered.h"

void GSActivateGameObject(const uint8_t *object)
{
    SHReq(*(const int16_t *)(object + 2), 1);
}

void GSDeactivateGameObject(const uint8_t *object)
{
    if (!(object[39] & 1)) {
        SHReq(*(const int16_t *)(object + 2), 0);
    }
}

void GSAddAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayAddAnim(void *camera, SfAddress anim);
    EGSDisplayAddAnim(gCameraArray, anim);
}

void GSDeleteAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayDeleteAnim(void *camera, SfAddress anim);
    EGSDisplayDeleteAnim(gCameraArray, anim);
}
