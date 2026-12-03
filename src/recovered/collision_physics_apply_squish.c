#include "sf/recovered.h"

/* iCollisionPhysicsApplySquish (SYPHON.MAP; EGSMath_VectorModulus, EGSMathFIXMul). Sums the normals (+0x44) of the
 * faces whose normal y (+0x48) is at least the limit at info+0x1C; when any qualify, each such normal is scaled by
 * the squish strength (0x19998 for a type-2 gobj with type bits 1 and 19 set, else 0xCCCC; divided by the length of
 * the summed normal when more than one face qualifies) and subtracted from the velocity. Local names are authored; the strength reuses the loop counter (as retail's\n * register use shows) and only the first product is stored through an integer-cast address (gcc 2.7.2 alias rule). */

void iCollisionPhysicsApplySquish(uint8_t *gobj, uint8_t *info, uint8_t **faces, int32_t count, int32_t *velocity)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        uint32_t one_ = 1; \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = one_ << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t vx, vy, vz, pad; } SqVector;
    typedef struct { uint8_t pad_00[0x44]; int32_t normal[3]; } SqFace;
    typedef struct { SqFace *face; } SqFaceRef;
    SqVector sum = {0, 0, 0, 0};
    int32_t push[3];
    int32_t modulus;
    int32_t i;
    int32_t hits;
    int32_t scale;
    uint8_t *type;

    hits = 0;
    for (i = 0; i < count; i++) {
        if (*(int32_t *)(faces[i] + 0x48) >= *(int16_t *)(info + 0x1C)) {
            sum.vx += *(int32_t *)(faces[i] + 0x44);
            sum.vy += *(int32_t *)(faces[i] + 0x48);
            hits++;
            sum.vz += *(int32_t *)(faces[i] + 0x4C);
        }
    }
    if (hits > 0) {
        type = *(uint8_t **)(gobj + 0x10);
        if (type[0xC] == 2 && BIT_ARRAY_TEST(type, 1) && BIT_ARRAY_TEST(type, 19)) {
            i = 0x19998;
        } else {
            i = 0xCCCC;
        }
        scale = i;
        if (hits >= 2) {
            EGSMath_VectorModulus(&sum.vx, &modulus);
            scale = (i << 12) / modulus;
        }
        for (i = 0; i < count; i++) {
            if (*(int32_t *)((faces[i]) + 0x48) >= *(int16_t *)(info + 0x1C)) {
                int32_t *out = push;
                *(int32_t *)((uint32_t)push + 0) = EGSMathFIXMul(*(int32_t *)((faces[i]) + 0x44), -scale);
                out[1] = EGSMathFIXMul(((SqFaceRef *)&faces[i])->face->normal[1], -scale);
                out[2] = EGSMathFIXMul(*(int32_t *)((faces[i]) + 0x4C), -scale);
                velocity[0] += push[0];
                velocity[1] += push[1];
                velocity[2] += push[2];
            }
        }
    }
#undef BIT_ARRAY_TEST
}