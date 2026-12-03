#include "sf/recovered.h"

void ParticleInitEmitterPoint(void *point)
{
    struct vec16 { int w[4]; };
    extern int emitterType;
    extern struct vec16 emitterPos1;
    emitterType = 0;
    emitterPos1 = *(struct vec16 *)point;
}
