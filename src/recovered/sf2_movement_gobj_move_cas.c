#include "sf/recovered.h"

void MovementGobjMoveCAS(int16_t id, void *arg)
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

    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern void iMovementWorldRelative(int16_t id, void *arg);
    extern void iMovementCharacterRelative(int16_t id, void *arg);
    extern int GetSp(void);
    void (*fn)(int16_t, void *);
    uint8_t *gobj = gGobjArray_l[id];
    int type = (*(uint8_t **)(gobj + 16))[12];

    if ((uint8_t)type == 16 || (uint8_t)type == 14 || (uint32_t)(type - 1) < 2 || (uint8_t)type == 4 || (uint32_t)(type - 8) < 2) {
        uint8_t *bits = *(uint8_t **)(gobj + 16);
        if (!BIT_ARRAY_TEST(bits, 18) && !BIT_ARRAY_TEST(bits, 13) && !BIT_ARRAY_TEST(bits, 19)) {
            fn = iMovementWorldRelative;
            if (bits[12] == 8) {
                fn = iMovementCharacterRelative;
            }
            if (GetSp() > 0) {
                fn(id, arg);
            } else {
                SF_SCRATCHPAD_ASM_CALLR2(fn, id, arg);
            }
        }
    }
    SF_LOAD_DELAY();
}
