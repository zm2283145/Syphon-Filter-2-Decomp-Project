#include "sf/recovered.h"

extern int16_t sf_level_death_land_selector;

int32_t LevelGetDeathLandDistance(void)
{
    int32_t selector = sf_level_death_land_selector;

    if (selector == 9)
        return 1024;
    if (selector == 17)
        return 2112;
    return 704;
}
