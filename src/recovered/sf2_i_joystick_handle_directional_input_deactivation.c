#include "sf/recovered.h"

void iJoystickHandleDirectionalInputDeactivation(uint8_t *joy)
{
    struct dir { int a, b, x, y, z, c, d; };
    struct dir *dirs = *(struct dir **)(joy + 96);
    int i;
    if (joy[512] == 1) {
        joy[512] = 0;
        for (i = 0; i < 4; i++) {
            if (dirs[i].x || dirs[i].y || dirs[i].z) {
                joy[512] = 1;
                break;
            }
        }
    }
    if ((unsigned char)JoystickIsDirInputDeactivated(*(uint8_t **)(joy + 4))) {
        for (i = 0; i < 4; i++) {
            dirs[i].x = 0;
            dirs[i].y = 0;
            dirs[i].z = 0;
        }
        joy[26] = 0;
    }
    if (*(int *)(joy + 508) > 0)
        *(int *)(joy + 508) -= 1;
}
