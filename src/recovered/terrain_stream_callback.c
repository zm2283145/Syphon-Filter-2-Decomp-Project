#include "sf/recovered.h"

/* TerrainStreamCallback: SYPHON.MAP name by position (after FlushedStreamCallback) with the same SF2 references
 * (gTerrSector, gSectorsPerBlock, SectorActivated, EGSDisplayGetSectorBox, InitBxv, gGobjArray,
 * ObjectSetSectorLighting, ClearTerrainCachePending); port of SF3 main-b. Relocates the streamed
 * sector's 33 block offsets through its 4 cache-block addresses. */

void TerrainStreamCallback(SfStreamRequestView *request)
{
    extern SfTerrSectorEntry *gTerrSector;
    extern int32_t gSectorsPerBlock;
    extern void SectorActivated(int32_t sector);
    extern void EGSDisplayGetSectorBox(uint32_t *data, uint32_t box);
    extern void InitBxv(uint32_t box);
    extern void ObjectSetSectorLighting(int32_t sector);
    extern void ClearTerrainCachePending(int32_t id);
    int32_t sector = request->context;
    SfTerrSectorEntry *entry = &gTerrSector[sector];
    uint32_t *data = entry->blocks_04[0];
    uint8_t *model = entry->model_00;
    uint32_t block;
    int32_t i;

    for (i = 0; i < 4; i++) {
        data[35 + i] = (uint32_t)entry->blocks_04[i];
    }
    block = gSectorsPerBlock << 11;
    for (i = 0; i < 33; i++) {
        uint32_t offset = data[1 + i];
        uint32_t index = offset / block;
        uint32_t rest = offset % block;

        if (offset != (uint32_t)-1 && offset != 0) {
            data[1 + i] = data[35 + index] + rest;
        }
    }
    SectorActivated(sector);
    EGSDisplayGetSectorBox(data, *(uint32_t *)(model + 16));
    InitBxv(*(uint32_t *)(model + 16));
    if (gGobjArray) {
        ObjectSetSectorLighting(sector);
    }
    ClearTerrainCachePending(sector);
}