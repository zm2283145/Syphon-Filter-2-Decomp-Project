#include "sf/recovered.h"

/* iShrinkPlayerWhenCrawling (SYPHON.MAP; gPlayerInfo, EGSFrameGetPosition, EGSFrameSetPositionParent,
 * EGSMathFIXMul). For a player game object in a crawl-capable state (model flag bit 36 set, animation slot 0
 * free) it saves the 15 skeleton frame positions (work +0x110) on entering the crawl and sets them to a quarter
 * (FIX 0x400) while crawling; leaving the crawl restores the saved positions. The crawl flag lives at work +0x10C.
 * The first scaled component is written through an integer-cast address (a non-aggregate store, so the next
 * load may pass it as in retail). */

void iShrinkPlayerWhenCrawling(uint8_t *gobj)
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
    extern struct { uint8_t *gobj_000; uint8_t pad_004[0x558]; uint8_t *gobj_55c; } gPlayerInfo;
    extern void EGSFrameSetPositionParent(uint8_t *frame, int32_t *position);
    uint8_t *work;
    uint8_t *crawl;
    SfLosVector *saved;
    uint8_t *anim;
    uint8_t *info;
    uint8_t shrink;
    int32_t *pos;
    int32_t i;
    int32_t scaled[3];

    if (gobj == gPlayerInfo.gobj_000 || gobj == gPlayerInfo.gobj_55c) {
        work = *(uint8_t **)(gobj + 32);
        if (gobj != 0) {
            info = *(uint8_t **)(gobj + 8);
            if (info != 0 && (uint8_t)(gobj[38] - 1) < 2 && (*(uint32_t *)(*(uint8_t **)(info + 16) + 40) & 0x400000)
                && !(info[8] & 0x10) && *(int32_t *)(gobj + 12) != 0) {
                shrink = 0;
                crawl = work + 268;
                saved = (SfLosVector *)(work + 272);
                anim = info;
                if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 36) && *(int32_t *)anim == 0) {
                    shrink = 1;
                }
                if (*crawl == 0) {
                    if (shrink) {
                        for (i = 0, pos = (int32_t *)saved; i < 15; i++) {
                            uint8_t *frame = (*(uint8_t ***)(anim + 24))[i];
                            EGSFrameGetPosition((SfFrame *)frame, *(SfFrame **)(*(uint8_t **)(frame + 32) + 32), (uint32_t *)pos);
                            pos += 4;
                        }
                    }
                } else if (!shrink) {
                    for (i = 0, pos = (int32_t *)saved; i < 15; i++) {
                        EGSFrameSetPositionParent((*(uint8_t ***)(anim + 24))[i], pos);
                        pos += 4;
                    }
                }
                if (shrink) {
                    for (i = 0; i < 15; i++) {
                        *(int32_t *)((uint32_t)scaled + 0) = EGSMathFIXMul(saved[i].vx, 1024);
                        scaled[1] = EGSMathFIXMul(saved[i].vy, 1024);
                        scaled[2] = EGSMathFIXMul(saved[i].vz, 1024);
                        EGSFrameSetPositionParent((*(uint8_t ***)(anim + 24))[i], scaled);
                    }
                }
                *crawl = shrink;
            }
        }
    }
#undef BIT_ARRAY_TEST
}

