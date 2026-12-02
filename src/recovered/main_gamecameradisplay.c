#include "sf/recovered.h"

void GameCameraDisplay(void *camera, unsigned int flags)
{
    extern void sf_game_camera_display_8002e93c(void *camera, unsigned int flags);
    sf_game_camera_display_8002e93c(camera, flags & 255);
}
