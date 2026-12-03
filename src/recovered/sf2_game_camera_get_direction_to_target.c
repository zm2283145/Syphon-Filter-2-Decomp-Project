#include "sf/recovered.h"

void GameCameraGetDirectionToTarget(uint8_t *camera, int32_t *direction)
{
    extern void GameCameraGetTargetPosition(uint8_t *camera, int32_t *position);
    int32_t from[4];
    int32_t to[4];

    *(SfOffset4 *)from = *(SfOffset4 *)(*(uint8_t **)(camera + 156) + 144);
    from[0] += *(int32_t *)(camera + 0x129c);
    from[1] += *(int32_t *)(camera + 0x12a0);
    from[2] += *(int32_t *)(camera + 0x12a4);
    if (!camera[0x129a] && (*(int32_t *)(camera + 308) != 6 || !camera[312])) {
        GameCameraGetTargetPosition(camera, to);
    } else {
        *(SfOffset4 *)to = *(SfOffset4 *)(*(uint8_t **)(camera + 156) + 4);
        to[0] += *(int32_t *)(camera + 0x129c);
        to[1] += *(int32_t *)(camera + 0x12a0);
        to[2] += *(int32_t *)(camera + 0x12a4);
    }
    direction[0] = from[0] - to[0];
    direction[1] = from[1] - to[1];
    direction[2] = from[2] - to[2];
}
