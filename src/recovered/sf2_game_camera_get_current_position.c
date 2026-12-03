#include "sf/recovered.h"

void GameCameraGetCurrentPosition(char *camera, int *position)
{
    struct vec4 { int w[4]; };
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x514) == 0)
        position[0] = *(int *)(mode + 0x51c);
    else
        *(struct vec4 *)position = *(struct vec4 *)(mode + 0x51c);
}
