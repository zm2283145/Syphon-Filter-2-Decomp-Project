#include "sf/recovered.h"

/* iCollisionGobjUpdateStiffDetectorInfo: SYPHON.MAP name by position (SF2 0x8008AC4C, same size and callees
 * CASGetHipMotion, EGSFrameTransformVector, MovementBasicInfoUpdateCurrent, MovementBasicInfoUpdate,
 * JoystickGobjAlterHipMotion). Keeps the stiff detector (collision work +0x128/+0x12C) in step with the hip motion:
 * while a hip motion plays (mode 1, no pending push) it moves the detector to the hip height (scaled down for
 * crawling models), sets the push vector from the hip X/Z motion and copies the previous detector's face list;
 * with no hip motion and mode 0 it restores the detector relative to the previous one. Always returns 1. Field
 * names are authored. */

int32_t iCollisionGobjUpdateStiffDetectorInfo(uint8_t *gobj, uint8_t mode)
{
    extern int8_t *CASGetHipMotion(int32_t id);
    extern void JoystickGobjAlterHipMotion(uint8_t *gobj, int32_t *push);
    /* Both branches end by setting the detector height; written per branch (cross-jumped into one tail in retail). */
#define iCollisionStiffSetHeight(gobj, stiff) { \
        int32_t height = *(int16_t *)(*(uint8_t **)((gobj) + 12) + 274) - *(int16_t *)(*(uint8_t **)((gobj) + 12) + 266); \
        *(int16_t *)((stiff) + 22) = height; \
    }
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
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);
    int8_t *hip = CASGetHipMotion(*(int16_t *)(gobj + 2));
    uint8_t *stiff;
    uint8_t *prev;
    SfStiffVec v;
    int32_t reserved[6];
    int32_t scale;
    int32_t i;

    if (hip != 0 && mode == 1 && *(int32_t *)(info + 8) == 0 && *(int32_t *)(info + 12) == 0
        && *(int32_t *)(info + 16) == 0) {
        if (*(uint8_t **)(info + 296) == 0) {
            *(uint8_t **)(info + 296) = *(uint8_t **)(info + 300);
            *(uint8_t **)(info + 300) = 0;
        }
        stiff = *(uint8_t **)(info + 296);
        if (stiff == 0) {
            return 1;
        }
        if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 36) && **(int32_t **)(gobj + 8) == 0) {
            scale = 1024;
        } else {
            scale = 4096;
        }
        v.x = 0;
        {
            int32_t lift = hip[1] * scale / 4096;
            v.y = *(int16_t *)(stiff + 20) - lift;
        }
        v.z = 0;
        EGSFrameTransformVector((uint32_t *)&v, *(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), 0, (uint32_t *)&v);
        MovementBasicInfoUpdateCurrent((uint32_t *)(stiff + 48));
        MovementBasicInfoUpdate((uint32_t *)(stiff + 48), (SfOffset4 *)&v);
        {
            int32_t hx = hip[0];
            *(int32_t *)(info + 12) = 0;
            *(int32_t *)(info + 8) = -(hx << 12);
        }
        *(int32_t *)(info + 16) = -(hip[2] << 12);
        JoystickGobjAlterHipMotion(gobj, (int32_t *)(info + 8));
        if (*(uint8_t **)(info + 288) != 0) {
            *(int32_t *)(stiff + 356) = *(int32_t *)(*(uint8_t **)(info + 288) + 356);
            for (i = 0; i < 18; i++) {
                (*(int32_t **)(stiff + 360))[i] = (*(int32_t **)(*(uint8_t **)(info + 288) + 360))[i];
            }
        } else {
            *(int32_t *)(stiff + 356) = 0;
        }
        *(uint8_t **)(info + 288) = stiff;
        info[284] = 1;
        info[285] = 1;
        info[286] = 1;
        iCollisionStiffSetHeight(gobj, stiff);
    } else {
        if (hip != 0 || mode != 0) {
            return 1;
        }
        if (*(uint8_t **)(info + 300) == 0) {
            *(uint8_t **)(info + 300) = *(uint8_t **)(info + 296);
            *(uint8_t **)(info + 296) = 0;
        }
        stiff = *(uint8_t **)(info + 296);
        if (stiff == 0) {
            return 1;
        }
        if (*(uint8_t **)(info + 288) == 0) {
            goto done;
        }
        v.x = 0;
        v.y = 0;
        v.z = 0;
        prev = *(uint8_t **)(info + 288);
        v.y = *(int32_t *)(prev + 116) - *(int16_t *)(prev + 20) + *(int16_t *)(stiff + 20);
        MovementBasicInfoUpdateCurrent((uint32_t *)(stiff + 48));
        MovementBasicInfoUpdate((uint32_t *)(stiff + 48), (SfOffset4 *)&v);
        iCollisionStiffSetHeight(gobj, stiff);
    }
done:
    return 1;
#undef BIT_ARRAY_TEST
#undef iCollisionStiffSetHeight
}