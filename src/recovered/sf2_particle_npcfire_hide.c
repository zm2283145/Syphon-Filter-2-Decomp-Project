#include "sf/recovered.h"

void ParticleNPCFireHide(int id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup((short)(id | 0x4000));
    if (group)
        ParticleGroupFree(group);
}
