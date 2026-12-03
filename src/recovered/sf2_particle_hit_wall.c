#include "sf/recovered.h"

char *ParticleHitWall(int id, int *position, int *normal, int color)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0"); /* retail reaches gGobjArray with lui here */
    extern int particleInitFlag;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitNegativeDirection(int *, int, int);
    extern char *ParticleStart(int, int, int);
    int n[4];
    char *particle;
    GTEMath_VectorNormal((void *)normal, (void *)n);
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColorFade((gSystemTick[0] & 1) | 4, color);
    particleInitFlag = 32;
    ParticleInitNegativeDirection(n, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        if (id >= 0 && ((*(uint8_t **)((uint8_t *)(*gGobjArrayFar)[id] + 8))[11] & 1))
            ((signed char *)particle)[46] = -30;
        *(short *)(particle + 36) = 0;
    }
    return particle;
}
