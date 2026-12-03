#include "sf/recovered.h"

unsigned int EGSDisplayGetFuzzyFoggedOutDistance(void)
{
    extern unsigned int gTerrainFog;
    unsigned int fog = gTerrainFog;
    unsigned int near = fog & 0xffff;
    unsigned int shift = (fog >> 16) - 1;
    unsigned int dist = near + ((4096 - near) >> shift);
    if (near >= 4096)
        return 15000;
    return dist + (dist >> 2);
}
