#include "sf/recovered.h"

void ParticleHitDirt(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern struct vec4 sf_hit_dirt_direction_8010a840;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    struct vec4 direction = sf_hit_dirt_direction_8010a840;
    char *particle;
    ParticleInitEmitterMask(position, &mask);
    particleInitFlag = 3120;
    ParticleInitDirection(&direction, 16383, 2);
    ParticleInitLifeColorFade(6, color);
    particle = ParticleStart(8, 7, 1);
    if (particle)
        *(short *)(particle + 36) = 0;
}
