#include "sf/recovered.h"

void ObjectExplosion(int object, int size, int damage)
{
    extern void iObjectExplosionFX(int, int, int);
    extern int gExploDir[];
    extern void ParticleExplosion(int, int, int *, int, int);
    extern void DamageExplosion(int, int, int);
    iObjectExplosionFX(object, 16, 5);
    ParticleExplosion(-1, object, gExploDir, size, 0);
    DamageExplosion(damage, object, 0);
}
