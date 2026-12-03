#include "sf/recovered.h"

/* DeactivateSector: SYPHON.MAP name and globals; marks the sector's terrain cache blocks inactive/free, flushes its stream requests and deletes its animation (SF2 sector stride 64). Ported from SF1 main-a. gcc-2.7.2-psx. */

void DeactivateSector(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    extern int32_t gTUTime;
    extern int32_t gTerrainCacheInactiveBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    typedef struct TerrainBlock { int32_t opaque_00; uint8_t *sector; int32_t opaque_08; int32_t owner; int32_t time; } TerrainBlock;
    extern int32_t GSDeleteAnim(uint32_t animation);
    uint8_t *sector = *(uint8_t **)(gTerrSector + index * 64);
    int32_t i;
    uint8_t *frame;
    int32_t flags;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        TerrainBlock *block = &((TerrainBlock *)gTerrainCache)[i];
        if (block->sector == sector) {
            if (block->time == 0) {
                block->time = gTUTime;
                gTerrainCacheInactiveBlocks++;
            } else if (block->time < 0) {
                block->sector = 0;
                block->owner = -1;
                block->time = 1;
                gTerrainCacheInactiveBlocks++;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    FlushStreamRequests(index);
    frame = *(uint8_t **)(sector + 16);
    flags = *(int32_t *)(frame + 32);
    if ((flags >> 24) == -128)
        *(int32_t *)(frame + 32) = flags & 0x7fffffff;
    GSDeleteAnim((uint32_t)(uintptr_t)sector);
}
