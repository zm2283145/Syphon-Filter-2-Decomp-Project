#include "sf/recovered.h"

void ParticleFireHide(short id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup(id);
    if (group)
        ParticleGroupFree(group);
}
