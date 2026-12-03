#include "sf/recovered.h"

/* ActivateSector: name from the SF2 prototype SYPHON.MAP (ported from SF3 main-b; callees AllocateFromTerrainCache, CdPosToInt, StreamRequest, TerrainPartCallback, TerrainStreamCallback and globals gTerrSector, gSectorMap, gSectorsPerBlock from the same MAP refs). Allocates terrain cache blocks for a sector, merges contiguous blocks and queues stream requests; the memory-stream flag is the SF2 MAP's gUsePCFiles. The block-count array is filled through a struct copy of a 4-halfword initialiser (retail lwl/lwr copy). */

void ActivateSector(int32_t index, uint8_t kind, uint8_t mode)
{
    extern SfAsTerr *gTerrSector;
    extern SfAsMap *gSectorMap;
    extern int32_t gSectorsPerBlock;
    extern uint8_t gUsePCFiles;
    extern int32_t AllocateFromTerrainCache(uint8_t *sector, SfAsMap *map, SfAddress **blocks);
    extern void SectorActivated(int32_t index);
    extern void TerrainPartCallback(SfStreamRequestView *request);
    extern void TerrainStreamCallback(SfStreamRequestView *request);
    SfAsTerr *terr = &gTerrSector[index];
    uint8_t *sector = terr->sector;
    SfAddress *blocks[4];
    SfAsCounts counts;
    SfAsMap *map;
    int32_t n;
    int32_t last;
    int32_t pos;
    int32_t i;

    terr->mode_3c = mode;
    if (*(int8_t *)(*(uint8_t **)(sector + 16) + 35) == -128) {
        goto activated;
    }
    map = &gSectorMap[index];
    n = AllocateFromTerrainCache(sector, map, blocks);
    if (n == 0) {
        return;
    }
    if (n < 0) {
        *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) |= 0x80000000;
        SectorActivated(index);
        return;
    }
    last = n - 1;
    {
        SfAsCounts init;
        init.c[0] = gSectorsPerBlock;
        init.c[1] = gSectorsPerBlock;
        init.c[2] = gSectorsPerBlock;
        init.c[3] = gSectorsPerBlock;
        counts = init;
    }
    pos = CdPosToInt(map->loc);
    for (i = 0; i < n; i++) {
        terr->parts[i] = *blocks[i];
    }
    for (i = last; i > 0; i--) {
        if (*blocks[i - 1] + (gSectorsPerBlock << 11) == *blocks[i]) {
            counts.c[i - 1] += counts.c[i];
            counts.c[i] = 0;
            if (i == last) {
                last = i - 1;
                n--;
            }
        }
    }
    for (i = 0; i < n;) {
        if (counts.c[i] != 0) {
            StreamRequest(*blocks[i], pos, counts.c[i], kind, i < last ? TerrainPartCallback : TerrainStreamCallback, index);
        }
        i++;
        if (gUsePCFiles) {
            pos += gSectorsPerBlock << 11;
        } else {
            pos += gSectorsPerBlock;
        }
    }
    return;
activated:
    SectorActivated(index);
}
