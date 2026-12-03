#include "sf/recovered.h"

void JoystickGobjGetIntendedClimbDir(uint8_t *gobj, int32_t *out, uint8_t flag)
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

    struct v4 { int32_t v[4]; };
    extern struct v4 sf_joystick_climb_dir_default_8010a3d0;
    uint8_t *st = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 220);
    struct v4 dir = sf_joystick_climb_dir_default_8010a3d0;
    uint8_t *bits = *(uint8_t **)(gobj + 16);

    if ((uint32_t)(bits[12] - 1) < 2 && !BIT_ARRAY_TEST(bits, 15) && !BIT_ARRAY_TEST(bits, 23) && !flag) {
        dir.v[0] = *(int16_t *)(st + 724);
        dir.v[1] = *(int16_t *)(st + 726);
        dir.v[2] = *(int16_t *)(st + 728);
    }
    if (dir.v[0] == 0 && dir.v[1] == 0 && dir.v[2] == 0) {
        int16_t *m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir.v[0] = m[2];
        dir.v[1] = m[5];
        dir.v[2] = m[8];
        dir.v[1] = -dir.v[1];
    }
    *(struct v4 *)out = dir;
}
