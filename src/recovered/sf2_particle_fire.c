#include "sf/recovered.h"

char *ParticleFire(int unused, int *position, int color, int infra, int r, int g, int b)
{
    struct v4 { int v[4]; };
    extern struct v4 sf_particle_fire_direction_8010a820;
    extern void ParticleInitDirection(int *, int, int);
    extern char *ParticleInitEffectTexture(int, int, int);
    extern void ParticleInitEmitterPoint(int *);
    extern int particleInitFlag;
    struct v4 dir = sf_particle_fire_direction_8010a820;
    char *p;

    if (infra < 0) {
        ParticleInitLifeColorNoInfrared(16, 0x808080);
    } else {
        ParticleInitLifeColorNoInfrared(16, infra);
    }
    ParticleInitEmitterPoint(position);
    dir.v[1] = color >> 8;
    ParticleInitDirection(dir.v, 0, 0);
    particleInitFlag = 0;
    p = ParticleInitEffectTexture(5, color, 0);
    if (p) {
        if (r >= 255) {
            r = 254;
        }
        if (g >= 255) {
            g = 254;
        }
        if (b >= 255) {
            b = 254;
        }
        *(uint32_t *)(p + 4) = 0x80000000 | ((r & 0xff) << 16) | ((g & 0xff) << 8) | (b & 0xff);
    }
    return p;
}

