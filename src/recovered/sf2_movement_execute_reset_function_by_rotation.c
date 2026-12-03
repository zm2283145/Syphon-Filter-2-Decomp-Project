#include "sf/recovered.h"

void movementExecuteResetFunction_ByRotation(void (*reset)(char *, void *), char *gobj, int *position, int *rotation)
{
    struct vec4 { int w[4]; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 rotation; unsigned int has_position : 1; unsigned int has_rotation : 1; int pad[4]; } info;
    info.mode = 2;
    if (position)
        info.position = *(struct vec4 *)position;
    if (rotation)
        info.rotation = *(struct vec4 *)rotation;
    info.has_position = position != 0;
    info.has_rotation = rotation != 0;
    reset(gobj, &info);
}
