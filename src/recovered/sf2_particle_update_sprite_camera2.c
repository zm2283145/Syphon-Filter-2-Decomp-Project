#include "sf/recovered.h"

void particleUpdateSpriteCamera2(unsigned char *particle)
{
    struct sprite44 { int w[11]; };
    extern char *camera2Particle;
    int *sprite = (int *)(camera2Particle + particle[0x29] * 96 + 4);
    int saved = sprite[10];
    *(struct sprite44 *)sprite = *(struct sprite44 *)(particle + 0x30);
    sprite[10] = saved;
}
