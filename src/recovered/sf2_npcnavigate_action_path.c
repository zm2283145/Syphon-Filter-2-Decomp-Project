#include "sf/recovered.h"

void NPCNavigateActionPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern PathPt *pathInfo;
    extern void GTEMath_VectorNormal_l(int32_t *in, int32_t *out) __asm__("GTEMath_VectorNormal");
    uint8_t *npc = *(uint8_t **)(obj + 28);
    uint8_t *move = *(uint8_t **)(npc + 8);
    int32_t target[4];
    int32_t pos[4];
    int32_t dir[4];
    int32_t vel[4];

    target[0] = pathInfo[npc[20]].x;
    target[1] = pathInfo[npc[20]].y;
    target[2] = pathInfo[npc[20]].z;
    vel[0] = *(int32_t *)(*(uint8_t **)(obj + 12) + 80) / 4096;
    vel[1] = *(int32_t *)(*(uint8_t **)(obj + 12) + 84) / 4096;
    vel[2] = *(int32_t *)(*(uint8_t **)(obj + 12) + 88) / 4096;
    pos[0] = *(int32_t *)(*(uint8_t **)(obj + 12) + 64) + vel[0];
    pos[1] = *(int32_t *)(*(uint8_t **)(obj + 12) + 68) + vel[1];
    pos[2] = *(int32_t *)(*(uint8_t **)(obj + 12) + 72) + vel[2];
    dir[0] = target[0] - pos[0];
    dir[1] = 0;
    dir[2] = target[2] - pos[2];
    GTEMath_VectorNormal_l(dir, dir);
    if (*(int32_t *)(move + 16) * dir[0] + *(int32_t *)(move + 24) * dir[2] <= 0) {
        *(int16_t *)(move + 40) = 0;
    }
}
