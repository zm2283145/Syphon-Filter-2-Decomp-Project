#include "sf/recovered.h"

/* GameCameraShakeStop: SYPHON.MAP name. Stops a camera shake by clearing the shake's active word (+4). */
void GameCameraShakeStop(uint8_t *shake)
{
    *(int32_t *)(shake + 4) = 0;
}
