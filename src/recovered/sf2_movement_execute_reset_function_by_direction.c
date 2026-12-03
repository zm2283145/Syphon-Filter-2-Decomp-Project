#include "sf/recovered.h"

void movementExecuteResetFunction_ByDirection(void (*reset)(char *, void *), char *gobj, int *position, int *direction, int speed)
{
    struct vec4 { int w[4]; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 direction; int speed; unsigned int has_position : 1; unsigned int has_direction : 1; int pad[4]; } info;
    info.mode = 3;
    if (position)
        info.position = *(struct vec4 *)position;
    if (direction)
        info.direction = *(struct vec4 *)direction;
    info.speed = speed;
    info.has_position = position != 0;
    info.has_direction = direction != 0;
    reset(gobj, &info);
}
