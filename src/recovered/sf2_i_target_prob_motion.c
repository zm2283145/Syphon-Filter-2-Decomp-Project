#include "sf/recovered.h"

/* iTargetProbMotion: SYPHON.MAP name (ported from the SF3 main-a match). Motion term of the NPC targeting probability.
 * the gp-relative file static at 0x8011F718 (SF3 0x80122468) has no SYPHON.MAP name: sf_mTargetLastMoving is AUTHORED. */
void iTargetProbMotion(uint8_t *gobj)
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
    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_gobj __asm__("sf_gPlayer2Info");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gLevData;
    extern int32_t sf_mTargetLastMoving;
    uint8_t *t = *(uint8_t **)(gobj + 20);
    uint8_t *o = (uint8_t *)gGobjArray[*(int16_t *)t];
    uint32_t ticks;

    if (gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj) {
        int32_t moving;
        uint32_t *flags;
        if (gMultiPlayerFlag && BIT_ARRAY_TEST(*(uint32_t **)(o + 16), 10))
            *(int16_t *)(t + 48) = -3000;
        flags = *(uint32_t **)(gobj + 16);
        moving = BIT_ARRAY_TEST(flags, 20);
        if (!BIT_ARRAY_TEST(flags, 1) || moving != sf_mTargetLastMoving
            || BIT_ARRAY_TEST(flags, 10) || BIT_ARRAY_TEST(flags, 12)
            || BIT_ARRAY_TEST(flags, 24)) {
            sf_mTargetLastMoving = moving;
            *(int32_t *)(t + 228) = gExeTick;
        }
        ticks = (uint32_t)(gExeTick - *(int32_t *)(t + 228)) >> 2;
        if (ticks > 100)
            ticks = 100;
        if (!gMultiPlayerFlag) {
            *(int16_t *)(t + 44) = *(int16_t *)(*(uint8_t **)(t + 28) + 20) * ticks;
            if (*(int16_t *)(*(uint8_t **)(t + 28) + 22) < *(int16_t *)(t + 44))
                *(int16_t *)(t + 44) = *(int16_t *)(*(uint8_t **)(t + 28) + 22);
        }
    } else if (o == gPlayerInfo_gobj || o == gPlayer2Info_gobj) {
        int32_t since;
        int32_t base;
        int32_t n;
        uint32_t *flags = *(uint32_t **)(o + 16);
        if (BIT_ARRAY_TEST(flags, 10)) {
            *(int32_t *)(t + 228) = -gExeTick;
            *(int16_t *)(t + 48) = *(uint16_t *)(*(uint8_t **)(t + 28) + 34);
            return;
        }
        if (BIT_ARRAY_TEST(flags, 3)) {
            *(int32_t *)(t + 228) = gExeTick;
            *(int16_t *)(t + 48) = *(uint16_t *)(*(uint8_t **)(t + 28) + 32);
            return;
        }
        since = *(int32_t *)(t + 228);
        base = *(int16_t *)(*(uint8_t **)(t + 28) + 32);
        if (since < 0) {
            since = -since;
            base = *(int16_t *)(*(uint8_t **)(t + 28) + 34);
        }
        n = (uint32_t)(gExeTick - since) >> 2;
        if (n > 100)
            n = 100;
        n = -n * *(int16_t *)(gLevData + 76);
        if (base < n)
            *(int16_t *)(t + 48) = base - n;
    }
}