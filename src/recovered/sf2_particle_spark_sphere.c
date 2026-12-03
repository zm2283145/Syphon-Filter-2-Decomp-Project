#include "sf/recovered.h"

char *ParticleSparkSphere(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    struct vec4 direction = sf_splash_direction_8010a810;
    char *particle;
    particleInitFlag = 0x8110;
    ParticleInitEmitterPoint(position);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(40, color);
    ParticleInitDirection(&direction, ((rand() & 3) << 15) | 0x7fff, 0);
    particleInitRadius = 8;
    particle = ParticleStart((rand() & 15) + 4, 7, 2);
    if (particle) {
        particle[44] = 3;
        *(short *)(particle + 36) = -5259;
    }
    return particle;
}
