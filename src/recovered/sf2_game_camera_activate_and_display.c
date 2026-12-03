#include "sf/recovered.h"

void GameCameraActivateAndDisplay(void *camera, unsigned char mode)
{
    extern void GameCameraActivate(void *, int);
    GameCameraActivate(camera, mode);
    GameCameraDisplay(camera, mode);
}
