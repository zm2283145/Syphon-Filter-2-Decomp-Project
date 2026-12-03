#include "sf/recovered.h"

void JoystickSetCamtrollerMode(uint8_t *joy, int index, int mode, int a, int b, int c, int d, int e, unsigned char f, unsigned char g)
{
    struct camentry { int a; int mode; int c; };
    extern int iJoystickSetCamtrollerMode(uint8_t *, int, int);
    extern void GameCameraSetMode(uint8_t *, int, int, int, int, int, int, int, int);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(joy + 32) + 220);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 224);
    if (mode == -1)
        mode = (*(struct camentry **)(cam + 468))[index].mode;
    *(int *)(cam + 472) = iJoystickSetCamtrollerMode(cam, index, f);
    GameCameraSetMode(info, mode, a, b, c, d, e, f, g);
}
