#include "sf/recovered.h"

void ParticleFireSetTime(short id, int red, int green, int blue)
{
    extern uint8_t *ParticleFindGroup(short id);
    uint8_t *group = ParticleFindGroup(id);
    if (group) {
        *(uint32_t *)(group + 4) = 0x80000000 | ((red & 0xff) << 16) | ((green & 0xff) << 8) | (blue & 0xff);
        if (red == 0 && green != 0)
            group[50] = 2;
    }
}
