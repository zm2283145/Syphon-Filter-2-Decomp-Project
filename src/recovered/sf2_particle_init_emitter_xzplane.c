#include "sf/recovered.h"

void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, int32_t *size)
{
    struct v4 { int32_t v[4]; };
    extern void ParticleInitEmitterMask_l(int32_t *center, int32_t *mask) __asm__("ParticleInitEmitterMask");
    extern int32_t emitterType;
    extern struct v4 emitterPos1;
    extern struct v4 emitterPos2;
    extern int32_t emitterMask[];
    extern int32_t emitterLineSlope;
    int dx = p2[0] - p1[0];
    int dz = p2[2] - p1[2];

    if (dx == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = 0;
        mask[1] = size[1];
        mask[2] = size[2];
        center[0] = p1[0];
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = (p1[2] + p2[2]) >> 1;
        ParticleInitEmitterMask_l(center, mask);
    } else if (dz == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = size[0];
        mask[1] = size[1];
        mask[2] = 0;
        center[0] = (p1[0] + p2[0]) >> 1;
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = p1[2];
        ParticleInitEmitterMask_l(center, mask);
    } else {
        int slope = (dz << 8) / dx;
        emitterType = 3;
        emitterPos1 = *(struct v4 *)p1;
        emitterPos2 = *(struct v4 *)p2;
        emitterMask[0] = 127;
        emitterMask[1] = size[1];
        emitterLineSlope = slope;
    }
}
