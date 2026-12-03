#include "sf/recovered.h"

char *ParticleHitSnow(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern struct vec4 sf_hit_dirt_direction_8010a840;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    struct vec4 direction = sf_hit_dirt_direction_8010a840;
    struct vec4 *m;
    char *particle;
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColor(16, color);
    particleInitFlag = 3345;
    ParticleInitDirection(&direction, 8191, 3);
    particle = ParticleStart(8, 7, 1);
    m = &mask;
    if (particle)
        *(short *)(particle + 38) = position[1] - 32;
    ParticleInitEmitterMask(position, m);
    particleInitFlag = 3120;
    ParticleInitLifeColorFade(4, color);
    particle = ParticleStart(8, 7, 1);
    if (particle)
        *(short *)(particle + 36) = 0;
    return particle;
}
