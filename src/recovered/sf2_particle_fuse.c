#include "sf/recovered.h"

void ParticleFuse(int *position)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    struct vec4 direction = sf_splash_direction_8010a810;
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    char *particle;
    int c;
    ParticleInitEmitterMask(position, &mask);
    c = (rand() & 0x3f) + 100;
    ParticleInitLifeColorFade(3, ((c << 16) + (c << 8)) | c);
    particleInitFlag = 2096;
    ParticleInitDirection(&direction, 511, 0);
    particleInitRadius = 8;
    particle = ParticleStart(4, 7, 2);
    if (particle) {
        particle[44] = 3;
        *(short *)(particle + 36) = 0;
    }
}
