#include "sf/recovered.h"

void ParticleInitLifeColorFade(int life, unsigned int color)
{
    extern int particleInitLife;
    extern int particleInitColor;
    extern int particleInitColorMask;
    extern int particleInitColorDelta;
    extern int Lzc(int);
    int c;
    int shift;
    particleInitLife = life;
    if (*(unsigned short *)(gCameraArray + 6) & 0x10)
        c = ((int)(((color >> 16) & 0xff) + ((int)(color & 0xff00) >> 8) + (color & 0xff)) >> 2) << 8;
    else
        c = color;
    particleInitColor = c;
    particleInitColorMask = 0;
    shift = 31 - Lzc(life);
    particleInitColorDelta = ((((c & 0xff0000) - ((c & 0xff0000) >> 2)) >> shift) & 0xff0000)
        | ((((c & 0xff00) - ((c & 0xff00) >> 2)) >> shift) & 0xff00)
        | ((((c & 0xff) - ((c & 0xff) >> 2)) >> shift) & 0xff);
}
