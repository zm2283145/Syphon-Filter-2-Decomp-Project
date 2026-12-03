#include "sf/recovered.h"

void ParticleInitLifeColorMask(int life, int color, int mask)
{
    extern int particleInitLife;
    extern int particleInitColor;
    extern int particleInitColorMask;
    extern int particleInitColorDelta;
    particleInitLife = life;
    if (*(uint16_t *)(gCameraArray + 6) & 0x10)
        particleInitColor = ((int)((((unsigned int)color >> 16) & 0xff) + ((color & 0xff00) >> 8) + (color & 0xff)) >> 2) << 8;
    else
        particleInitColor = color;
    particleInitColorMask = mask;
    particleInitColorDelta = 0;
}
