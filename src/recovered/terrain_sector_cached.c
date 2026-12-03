#include "sf/recovered.h"

int32_t TerrainSectorIsCached(int32_t sector)
{
    typedef struct { int32_t a; int32_t data; int32_t b; int32_t c; int32_t state; } SfTerrainCache;
    extern uint8_t *gTerrSector;
    extern SfTerrainCache *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    int32_t i;
    sector = ((int32_t *)gTerrSector)[sector * 16];
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].data == sector && (gTerrainCache[i].state == 0 || gTerrainCache[i].state >= 2))
            return 1;
    }
    return 0;
}
