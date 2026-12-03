#include "sf/recovered.h"

void GameCameraGetCurrentOrientation(uint8_t *camera, int *dir, int *roll)
{
    struct vec4 { int x, y, z, w; };
    extern void GameCameraGetCurrentPosition(uint8_t *, struct vec4 *);
    struct vec4 pos;
    struct vec4 target;
    struct vec4 r;
    uint8_t *mode;
    GameCameraGetCurrentPosition(camera, &pos);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int *)(mode + 976))
        target.x = *(int *)(mode + 984);
    else
        target = *(struct vec4 *)(mode + 984);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int *)(mode + 2272))
        r.x = *(int *)(mode + 2280);
    else
        r = *(struct vec4 *)(mode + 2280);
    dir[0] = target.x - pos.x;
    dir[1] = target.y - pos.y;
    dir[2] = target.z - pos.z;
    *roll = r.z;
}
