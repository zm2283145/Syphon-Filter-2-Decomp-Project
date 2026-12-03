#include "sf/recovered.h"

void EGSDisplaySetFlashTime(int t)
{
    extern int gFlashEffect;
    extern int gFlashIntensity[];
    gFlashEffect = t;
    gFlashIntensity[0] = 120;
}
