#include "sf/recovered.h"

void ParticleGroupFree(int *group)
{
    extern int *tracerGroup;
    extern int *shellGroup;
    extern void ParticleFree(int *, int, int);
    if (group == tracerGroup)
        tracerGroup = 0;
    if (group == shellGroup)
        shellGroup = 0;
    while (group[0])
        ParticleFree(group, group[0], 0);
}
