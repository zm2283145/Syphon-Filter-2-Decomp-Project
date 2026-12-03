#include "sf/recovered.h"

void movementExecuteResetFunction_ByXZLookAtGobj(void (*reset)(char *, void *), char *gobj, int *position, uint8_t *target, int speed)
{
    struct vec4 { int x, y, z, w; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 point; int speed; unsigned int xz_only : 8; unsigned int has_position : 1; unsigned int has_point : 1; int pad[4]; } info;
    info.mode = 4;
    if (position)
        info.position = *(struct vec4 *)position;
    if (target) {
        int *frame = *(int **)(*(uint8_t **)(target + 8) + 12);
        info.point.x = frame[5];
        info.point.y = frame[6];
        info.point.z = frame[7];
        info.point.y = -info.point.y;
    }
    info.speed = speed;
    info.has_position = position != 0;
    info.has_point = target != 0;
    info.xz_only = 1;
    reset(gobj, &info);
}
