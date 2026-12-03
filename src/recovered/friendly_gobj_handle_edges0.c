#include "sf/recovered.h"

/* Name from the SF2 prototype SYPHON.MAP (same 396-byte size as SF2 0x800B726C and single call to
   iFriendlyGobjHandleEdges). Drops edges whose bit 1 (tagged bit array at edge+0x45) is clear by swapping
   them with the last entry, then handles the remaining edges. */

void iFriendlyGobjHandleEdges0(uint8_t *gobj, SfEdgeList *list)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, SfEdgeList *list, SfEdgeList *edges);
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    int32_t i;

    for (i = 0; i < list->count_48; i++) {
        if (!BIT_ARRAY_TEST(list->edges_4c[i] + 0x45, 1)) {
            iFriendlySwap(&list->edges_4c[i], &list->edges_4c[list->count_48 - 1], 4);
            list->count_48--;
        }
    }
    iFriendlyGobjHandleEdges(gobj, list, list);
}