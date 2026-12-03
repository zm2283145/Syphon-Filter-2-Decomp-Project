#include "sf/recovered.h"

void FindBadCacheEntries(void)
{
    /* gLevData_far: authored alias of gLevData; the incomplete array keeps absolute LUI addressing. */
    extern uint8_t *gLevData_far[];
    extern uint8_t gPlayerInfo[];
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern uint8_t FindSectorInNewMap(int16_t sector, uint8_t *map, uint32_t ignoreBreaks);
    extern void DeactivateSector(int32_t sector);
    int32_t i = 0;
    int32_t sector;
    uint8_t *map = gLevData_far[0] + (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) * 16 + 0x90);
    uint8_t *block;
    for (; i < gNumTerrainDataBlocks; i++) {
        block = gTerrainCache + i * 0x14;
        sector = *(int32_t *)(block + 12);
        if (*(int32_t *)(block + 16) <= 0 && sector != *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) &&
            !FindSectorInNewMap(sector, map, 1)) {
            DeactivateSector(sector);
        }
    }
}

void StreamVramPage(int32_t page, int32_t row)
{
    /* gTextureCache_near: authored scalar alias of gTextureCache (header declares an array); keeps GP-relative addressing. */
    extern SfAddress gTextureCache_near;
    extern uint8_t gVRAMMap[];
    extern void VramSwap(SfStreamRequestView *request);
    uint8_t *entry = gVRAMMap + row * 0x210 + page * 0x10;
    StreamRequest(gTextureCache_near, CdPosToInt(entry + 4), 16, 0, VramSwap, page + (row << 5));
    SysLoadTextureCacheOverlay(0, 0);
}
