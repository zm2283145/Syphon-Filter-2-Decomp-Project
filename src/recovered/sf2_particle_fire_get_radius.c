#include "sf/recovered.h"

int ParticleFireGetRadius(short id)
{
    extern unsigned char *ParticleFindGroup(int);
    int radius = 0;
    unsigned char *group = ParticleFindGroup(id);
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff || group[0x32] == 2)
            radius = group[0x2b] * 2;
    }
    return radius;
}
