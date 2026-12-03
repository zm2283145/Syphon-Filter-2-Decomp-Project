#include "sf/recovered.h"

void movementExecuteResetFunction_ByXZLookAtPoint(void (*reset)(char *, void *), char *gobj, int *position, int *point, int speed)
{
    struct vec4 { int w[4]; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 point; int speed; unsigned int xz_only : 8; unsigned int has_position : 1; unsigned int has_point : 1; int pad[4]; } info;
    info.mode = 4;
    if (position)
        info.position = *(struct vec4 *)position;
    if (point)
        info.point = *(struct vec4 *)point;
    info.speed = speed;
    info.has_position = position != 0;
    info.has_point = point != 0;
    info.xz_only = 1;
    reset(gobj, &info);
}
