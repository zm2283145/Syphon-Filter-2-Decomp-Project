#include "sf/recovered.h"

int MovementGobjGetPosition(char *gobj, int *position)
{
    struct vec4 { int w[4]; };
    int *movement;
    if (gobj == 0)
        return 0;
    movement = *(int **)(gobj + 12);
    if (movement == 0) {
        int *frame = *(int **)(*(char **)(gobj + 8) + 12);
        position[0] = frame[5];
        position[1] = frame[6];
        position[2] = frame[7];
        position[1] = -position[1];
    } else {
        *(struct vec4 *)position = *(struct vec4 *)movement;
    }
    return 1;
}
