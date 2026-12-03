#include "sf/recovered.h"

char *ParticleWood(int *position, int *normal, int color)
{
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitNegativeDirection(int *, int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    int n[4];
    char *particle;
    ParticleInitEmitterPoint(position);
    GTEMath_VectorNormal((void *)normal, (void *)n);
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColorFade(5, color);
    particleInitFlag = 0x8020;
    ParticleInitNegativeDirection(n, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        *(short *)(particle + 36) = 0;
        ParticleInitAngle(1365, 0, 255);
        ParticleInitLifeColorFade(10, color);
        ParticleInitNegativeDirection(n, ((rand() & 3) << 16) | 0xfff, 0);
        particleInitRadius = 10;
        particle = ParticleStart((rand() & 3) + 1, 7, 2);
        if (particle)
            particle[44] = 3;
    }
    return particle;
}
