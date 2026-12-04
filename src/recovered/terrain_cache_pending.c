#include "sf/recovered.h"

/* Names from the SF2 prototype SYPHON.MAP by position (SectorActivated .. FindSectorInNewMap): ClearTerrainCachePending (SF3 drops SF2's EGSDebugAssert), TerrainPartCallback, FlushedStreamCallback; globals gNumTerrainDataBlocks/gTerrainCache/gTerrainCacheFreeBlocks by the same SF2 references. */

void ClearTerrainCachePending(int32_t id)
{
    typedef struct SfTerrainCacheBlock {
        uint8_t pad_00[12];
        int32_t id_0c;
        int32_t pending_10;
    } SfTerrainCacheBlock;

    extern int32_t gNumTerrainDataBlocks;

    extern SfTerrainCacheBlock *gTerrainCache;

    extern int32_t gTerrainCacheFreeBlocks;
    int32_t i;

    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].id_0c == id) {
            if (gTerrainCache[i].pending_10 == 1) {
                gTerrainCacheFreeBlocks--;
            }
            gTerrainCache[i].pending_10 = 0;
        }
    }
}

void TerrainPartCallback(SfStreamRequestView *request)
{
    request->context = 0;
}

void FlushedStreamCallback(SfStreamRequestView *request)
{
    request->context = 0;
}