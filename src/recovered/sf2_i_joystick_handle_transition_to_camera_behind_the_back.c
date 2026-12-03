#include "sf/recovered.h"

void iJoystickHandleTransitionToCameraBehindTheBack(uint8_t *joy)
{
    struct vec4 { int x, y, z, w; } v;
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(joy + 32) + 220);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 224);
    if (*(int *)(cam + 588) != 5) {
        *(int *)(cam + 24) &= ~4;
        return;
    }
    if (*(int *)(cam + 584) == 1 && cam[529] != 1 && *(unsigned int *)(cam + 492) < 2 && !info[4762]) {
        *(int *)(cam + 24) |= 4;
        v = *(struct vec4 *)(*(uint8_t **)(joy + 12) + 128);
        *(short *)(cam + 732) = v.y;
    }
}
