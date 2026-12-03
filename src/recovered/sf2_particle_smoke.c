#include "sf/recovered.h"

void ParticleSmoke(int a, int b, int unused, int d)
{
    extern void ParticleFire(int, int, int, int, int, int, int);
    ParticleFire(a, b, d, -1, 0, 0, 8);
}
