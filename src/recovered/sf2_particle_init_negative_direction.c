#include "sf/recovered.h"

void ParticleInitNegativeDirection(int *direction, int spread, int shift)
{
    extern int particleInitVel[];
    extern int particleInitVelMask;
    extern int particleInitVelShift;
    int half = spread >> 1;
    particleInitVel[0] = -direction[0] - half;
    particleInitVel[1] = -direction[1] - half;
    particleInitVelMask = spread >> 8;
    particleInitVelShift = shift;
    particleInitVel[2] = -direction[2] - half;
}
