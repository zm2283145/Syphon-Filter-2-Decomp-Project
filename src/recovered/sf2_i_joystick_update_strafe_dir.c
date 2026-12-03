#include "sf/recovered.h"

void iJoystickUpdateStrafeDir(uint8_t *joy, uint8_t *buttons)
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

    typedef struct {
        uint8_t pad0[24];
        uint32_t b0 : 5;
        uint32_t left : 1;
        uint32_t right : 1;
        uint32_t b7 : 1;
        uint8_t prevDir;
        uint8_t dir;
        uint8_t pad2[13];
        int32_t rightButton;
        int32_t leftButton;
    } StrafeState;
    StrafeState *st = *(StrafeState **)(*(uint8_t **)(joy + 32) + 220);
    uint8_t wasLeft;
    uint8_t wasRight;

    st->prevDir = st->dir;
    wasLeft = st->left;
    wasRight = st->right;
    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 216) + 2848) <= 0) {
        uint8_t *bits = buttons + 4;
        st->left = BIT_ARRAY_TEST(bits, st->leftButton);
        st->right = BIT_ARRAY_TEST(bits, st->rightButton);
    } else {
        st->left = 0;
        st->right = 0;
    }
    if (st->left && st->right) {
        if (st->dir == 3 || st->dir == 4) {
            st->dir = 1;
        } else if (!wasLeft) {
            st->dir = 1;
        } else if (!wasRight) {
            st->dir = 2;
        }
    } else if (st->left) {
        st->dir = 1;
    } else if (st->right) {
        st->dir = 2;
    } else {
        st->dir = 0;
    }
}
