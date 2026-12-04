#include "sf/recovered.h"

/* AllocateFromTerrainCache (SYPHON.MAP name by position, SF2 prototype 0x8009CCB4 with the same references; one inline-asm break 255 where the prototype called EGSDebugAssert, listed in INLINE-ASM-FUNCTIONS.txt) */

/* AllocateFromTerrainCache (SYPHON.MAP name by position: SF2 prototype 0x8009CCB4 between FindBadCacheEntries and
 * StreamVramPage, same references). Allocates the terrain cache blocks a sector needs (sector byte +8 divided by
 * gSectorsPerBlock): returns 0 when the owner already holds a block still in use, -1 when it re-activated its own
 * inactive blocks; otherwise frees the oldest inactive blocks (posting a VRAM release message 0x26 for each block
 * with a VRAM slot) until enough are free, then claims free blocks for the owner, storing them through out, and
 * returns how many it claimed. Where the prototype called EGSDebugAssert, SF3 retail has a lone
 * 'break 0,255' instruction (no C equivalent), written as inline asm. Field names are authored. */

int32_t AllocateFromTerrainCache(int32_t owner, uint8_t *sector, void *out_arg)
{
#ifdef SF_PS1_MATCHING
#define TERRAIN_CACHE_ASSERT_BREAK() __asm__ volatile("break 255")
#else
#define TERRAIN_CACHE_ASSERT_BREAK() ((void)0)
#endif
    typedef struct SfTerrainCacheBlock {
        int32_t opaque_00;
        int32_t owner_04;
        uint8_t *sector_08;
        int32_t vram_0c;
        int32_t time_10;
    } SfTerrainCacheBlock;

    extern int32_t gSectorsPerBlock;

    extern int32_t gNumTerrainDataBlocks;

    extern SfTerrainCacheBlock *gTerrainCache;

    extern int32_t gTerrainCacheInactiveBlocks;

    extern int32_t gTerrainCacheFreeBlocks;

    extern void FindBadCacheEntries(void);
    SfTerrainCacheBlock **out = out_arg;
    SfTerrainCacheBlock *b;
    int32_t i;
    int32_t count;
    int32_t needed;
    int32_t left;
    int32_t oldest;
    uint8_t found;

    found = 0;
    needed = sector[8] / gSectorsPerBlock;
    count = 0;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].owner_04 == owner) {
            if (gTerrainCache[i].time_10 <= 0) return 0;
            if (gTerrainCache[i].time_10 >= 2) {
                found = 1;
                gTerrainCache[i].time_10 = 0;
                gTerrainCacheInactiveBlocks--;
            }
        }
    }
    if (found) return -1;
    if (gTerrainCacheInactiveBlocks < needed) {
        FindBadCacheEntries();
        if (gTerrainCacheInactiveBlocks < needed) TERRAIN_CACHE_ASSERT_BREAK();
    }
    while (gTerrainCacheFreeBlocks < needed) {
        oldest = 0x7FFFFFFF;
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            if (gTerrainCache[i].time_10 >= 2 && gTerrainCache[i].time_10 < oldest) oldest = gTerrainCache[i].time_10;
        }
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            b = &gTerrainCache[i];
            if (b->time_10 == oldest) {
                b->time_10 = 1;
                b->owner_04 = 0;
                if (b->vram_0c >= 0) SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (b->vram_0c & 0xFFFF) | 0x260000, 0, 0, 0);
                b->vram_0c = -1;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    left = needed;
    for (i = 0; left > 0; i++) {
        if (i >= gNumTerrainDataBlocks) return count;
        if (gTerrainCache[i].time_10 == 1) {
            left--;
            gTerrainCache[i].owner_04 = owner;
            gTerrainCache[i].sector_08 = sector;
            gTerrainCache[i].vram_0c = sector[9];
            gTerrainCache[i].time_10 = -1;
            out[count++] = &gTerrainCache[i];
            gTerrainCacheFreeBlocks--;
            gTerrainCacheInactiveBlocks--;
        }
    }
    return count;
}