#include "sf/recovered.h"

#include "sf3/recovered.h"

/* iCASUpdateActionData: SF2 SYPHON.MAP name by position and size (SF2 0x800411E4, 632 bytes in both). Updates a gobj's CAS
 * action bit fields (gobj +16, 43 bits) for a request: when the current sequence entry is of kind 2, the anim sequence of
 * the request (CASGetAnimSequence) names up to three anim data records (bytes +6..+8, gCASAnimDataList) whose set/clear
 * masks (+8/+16) are applied; otherwise the action's own masks (+32/+40) are. A type-1 request also clears action bit
 * 20 unless bit 38 is set. */
void iCASUpdateActionData(uint8_t *gobj, uint8_t *act, uint8_t *req, int32_t mode)
{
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
#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })
    extern uint8_t *gCASAnimDataList[];
    extern uint8_t *CASGetAnimSequence_u(uint8_t *act, uint8_t anim, int32_t mode) __asm__("CASGetAnimSequence");
    extern void BFClear_u(uint32_t *destination, const uint32_t *source, int32_t bit) __asm__("BFClear");
    uint8_t updated = 0;
    int32_t *list = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);

    if (list[0] != -1 && list[list[0] + 4] == 2) {
        uint8_t *seq = CASGetAnimSequence_u(act, req[1], mode);
        if (seq != 0) {
            uint8_t *p;
            if (seq[6] != 255 && (p = gCASAnimDataList[seq[6]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 8), 43);
                updated = 1;
                BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 16), 43);
            }
            if (seq[7] != 255 && (p = gCASAnimDataList[seq[7]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 8), 43);
                updated = 1;
                BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 16), 43);
            }
            if (seq[8] != 255 && (p = gCASAnimDataList[seq[8]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 8), 43);
                updated = 1;
                BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(p + 16), 43);
            }
        }
    }
    if (!updated) {
        BFSet(*(uint32_t **)(gobj + 16), (uint32_t *)(act + 32), 43);
        BFClear_u(*(uint32_t **)(gobj + 16), (uint32_t *)(act + 40), 43);
    }
    if (req[0] == 1) {
        uint32_t *bits = *(uint32_t **)(gobj + 16);
        if (BIT_ARRAY_TEST(bits, 20) && !BIT_ARRAY_TEST(bits, 38))
            BIT_ARRAY_CLEAR(bits, 20);
    }
}
