#include "sf/recovered.h"

/* iGameCameraGetAdditionalYOffsetDuringHang: SYPHON.MAP name. Extra camera Y offset while the followed object (camera
 * +220 -> +16) is hanging (state byte +12 == 8): -32 when its bit 21 is set and the camera mode (+308) is 8, 9 or 10,
 * otherwise 64 when 'raised' is set, else 0. */
int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *cam, uint8_t raised)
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
    uint8_t *obj = *(uint8_t **)(*(uint8_t **)(cam + 220) + 16);
    int32_t mode = *(int32_t *)(cam + 308);

    if (obj[12] == 8) {
        if (BIT_ARRAY_TEST(obj, 21) && ((0x700 >> mode) & 1))
            return -32;
        return (raised != 0) << 6;
    }
    return 0;
#undef BIT_ARRAY_TEST
}