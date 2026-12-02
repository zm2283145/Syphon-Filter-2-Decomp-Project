#include "sf/recovered.h"

extern uint32_t sf_terrain_fog_word;

void EGSDisplaySetTerrainFog(uint32_t first, uint32_t second)
{
    sf_terrain_fog_word = (second << 16) + (uint32_t)(int32_t)(int16_t)first;
}
