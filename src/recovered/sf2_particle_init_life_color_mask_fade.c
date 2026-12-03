#include "sf/recovered.h"

void ParticleInitLifeColorMaskFade(int a, int b, int mask)
{
    extern void ParticleInitLifeColorFade(int, int);
    extern int particleInitColorMask;
    ParticleInitLifeColorFade(a, b);
    particleInitColorMask = mask;
}
