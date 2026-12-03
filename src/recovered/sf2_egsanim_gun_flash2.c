#include "sf/recovered.h"

void EGSAnimGunFlash2(char *anim, int b, unsigned int color)
{
    extern void EGSAnimGunFlash(char *, int, unsigned int);
    EGSAnimGunFlash(anim, b, color);
    *(unsigned int *)(*(char **)(anim + 0x10) + 0x1c) = color & 0xffffff;
}
