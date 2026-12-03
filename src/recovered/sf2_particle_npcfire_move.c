#include "sf/recovered.h"

int32_t ParticleNPCFireMove(int32_t id, int32_t *pos)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFireVector;
    extern uint8_t *ParticleFindGroup(int16_t id);
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *fireLightGroup;
    extern SfFireVector fireLightPos;
    int32_t result = 0;
    uint8_t *group = ParticleFindGroup(id | 0x4000);

    if (group != 0) {
        uint8_t *gobj = gGobjArrayFar[0][id & 0xfff];
        uint8_t *frame;
        if (group == fireLightGroup)
            fireLightPos = *(SfFireVector *)pos;
        if (*(void **)(gobj + 8) != 0)
            group[46] = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8)) + 15;
        *(uint32_t *)(group + 8) |= 0x4000000;
        frame = *(uint8_t **)(gobj + 12);
        *(int16_t *)(group + 18) = *(int32_t *)(frame + 16) >> 13;
        *(int16_t *)(group + 20) = *(int32_t *)(frame + 20) >> 13;
        *(int16_t *)(group + 22) = *(int32_t *)(frame + 24) >> 13;
        *(int16_t *)(group + 12) = pos[0];
        *(int16_t *)(group + 14) = pos[1];
        *(int16_t *)(group + 16) = pos[2];
        group[43] -= group[43] >> 4;
        *(int16_t *)(group + 26) = group[43] >> 1;
    } else {
        result = 1;
    }
    return result;
}