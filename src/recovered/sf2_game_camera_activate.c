#include "sf/recovered.h"

void GameCameraActivate(char *camera, unsigned char on, int target)
{
    extern void GameCameraSetMode(char *, int, int, int, int, int, int, int, int);
    extern void CameraActivate(char *, int);
    if (on) {
        if (!target) {
            if (*(int *)(camera + 0xdc) == 0)
                return;
        } else {
            *(int *)(camera + 0xdc) = target;
        }
        GameCameraSetMode(camera, 0, target, 0, 0, 0, 0, 1, 1);
    }
    CameraActivate(camera, on);
}
