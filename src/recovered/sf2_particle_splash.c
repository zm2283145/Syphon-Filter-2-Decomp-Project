#include "sf/recovered.h"

void ParticleSplash(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern void ParticleInitLifeColorFade(int, int);
    extern int particleInitFlag;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 direction = sf_splash_direction_8010a810;
    char *particle;
    ParticleInitLifeColorFade(5, color);
    particleInitFlag = 256;
    direction.w[1] = 6144;
    ParticleInitEmitterPoint(position);
    ParticleInitDirection(&direction, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        ((signed char *)particle)[0x2e] = -10;
        *(short *)(particle + 0x26) = position[1] - 8;
    }
}

