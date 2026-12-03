#include "sf/recovered.h"

int iCASIsActionValid(uint8_t *cas, uint8_t *action, unsigned char *index)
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

    uint8_t *cur = *(uint8_t **)(*(uint8_t **)(cas + 16) + 16);
    int *list = (int *)(cur + 8);

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 1;
    if (*(int *)(action + 12) && !BIT_ARRAY_TEST(action + 12, *index))
        return 0;
    if ((unsigned char)BFCompEQ(*(const uint32_t **)(cas + 16), (const uint32_t *)(action + 16), 43) && !(unsigned char)BFCompNZ(*(const uint32_t **)(cas + 16), (const uint32_t *)(action + 24), 43))
        return 1;
    return 0;
}
