#include "sf/recovered.h"

int iJoystickIsThereAnyDirectionalInput(uint8_t *joy)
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

    struct dir { int a, b, x, y, z, c, d; };
    struct dir *dirs = *(struct dir **)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 220) + 96);
    uint8_t *state = *(uint8_t **)(joy + 16);
    int i;
    if (state[12] == 9)
        return 1;
    if (BIT_ARRAY_TEST(state, 10))
        return 1;
    for (i = 0; i < 4; i++) {
        if (dirs[i].x || dirs[i].y || dirs[i].z)
            return 1;
    }
    return 0;
}
