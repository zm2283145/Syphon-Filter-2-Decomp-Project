#include "sf/recovered.h"

void ParticleTearGasLauncher(int id)
{
    extern short *ParticleGrenadeLauncher(int);
    short *particle = ParticleGrenadeLauncher(id);
    if (particle) {
        particle[0x14] = 0;
        particle[0x0f] = id * 16 + (*(uint32_t *)&gExeTick & 15);
    }
}
