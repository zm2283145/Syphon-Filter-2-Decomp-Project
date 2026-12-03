#include "sf/recovered.h"

/* EGSDisplayHMDCache: SYPHON.MAP name. Maintains the model's display cache (hmd+16 -> +32 -> +16: count + 60-byte entries):
 * drops entries whose owner no longer validates, then either claims a free entry for hmd (linking its frame under the
 * entry's frame node) or releases hmd's entry. Ported from the SF3 match. */
void EGSDisplayHMDCache(uint8_t *hmd, int32_t add)
{
    typedef struct { uint8_t *owner; uint8_t *frame; int32_t data; int32_t used; uint8_t pad[44]; } SfHMDCacheEntry;
    typedef struct { int32_t count; SfHMDCacheEntry *entries; } SfHMDCache;
    extern uint8_t ValidateHMD(int32_t id);
    extern void EGSFrameAddNode_l(int32_t parent, int32_t node) __asm__("EGSFrameAddNode");
    SfHMDCache *cache = *(SfHMDCache **)(*(uint8_t **)(*(uint8_t **)(hmd + 16) + 32) + 16);
    uint8_t *self = hmd;
    int32_t i;

    if (cache == 0)
        return;
    for (i = 0; i < cache->count; i++) {
        uint8_t *owner = cache->entries[i].owner;
        if (owner != 0 && !ValidateHMD(*(uint16_t *)(owner + 20) & 0x3FF))
            cache->entries[i].owner = 0;
    }
    for (i = 0; i < cache->count; i++) {
        SfHMDCacheEntry *e = &cache->entries[i];
        if (add) {
            if (e->owner == 0) {
                e->owner = hmd;
                *(uint8_t **)(self + 24) = e->frame;
                *(int32_t *)(self + 36) = e->data;
                e->used = 0;
                EGSFrameAddNode_l(*(int32_t *)(e->frame + 56), *(int32_t *)(hmd + 12));
                return;
            }
        } else if (e->owner == hmd) {
            e->owner = 0;
            *(uint8_t **)(self + 24) = 0;
            *(int32_t *)(self + 36) = 0;
            return;
        }
    }
}