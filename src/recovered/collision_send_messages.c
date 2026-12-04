#include "sf/recovered.h"

/* iCollisionSendMessages (SYPHON.MAP name by position, SF2 SYPHON.MAP 0x800B6070 with the same references) */

/* iCollisionSendMessages (SYPHON.MAP name by position: SF2 SYPHON.MAP 0x800B6070 between iCollisionAddFaceToList and
 * iCollisionGobjGetCurrentMoveDir, same references - gGobjArray, gameObjectsInfo, EGSMathFIXMul, SysPostMessage,
 * the +-0xB4F000 facing limits). SF2 (836 bytes) adds the type-7 rule: a face whose normal Y is >= 2896 counts when the\n * object moves at all. Bit test written as the BIT_ARRAY_TEST statement-expression macro. For each touched face (count at *count) whose owner id (face->info halfword +0x12,
 * bits 4..13, minus 1) is valid, flagged (bit 14 of the same word) and whose face flag +0xA4 bit 0 is set, posts a
 * collision message 24/4 (gobj id, owner id, hit side) once per run of faces with the same owner: humans (type 1/2)
 * get the side from the facing/normal dot product (1 back, 2 side, 3 front), type 7 objects only when moving into
 * the face, objects whose info type byte +0x2A is 43 never. Local names are authored. */



void iCollisionSendMessages(uint8_t **faces, int32_t *count, uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfMsgVector;
    SfMsgVector facing;
    int32_t dot[2];
    SfMsgVector vel;
    int32_t dot2[2];
    uint8_t *face;
    uint8_t *info;
    uint8_t *obj;
    int16_t *m;
    int32_t i;
    int32_t id;
    int32_t prev;
    int32_t side;
    uint8_t ok;
    uint8_t sent;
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


    prev = -1;
    sent = 0;
    for (i = 0; i < *count; i++) {
        face = faces[i];
        info = *(uint8_t **)(face + 0x90);
        id = ((uint32_t)(*(uint16_t *)(info + 0x12) << 18) >> 22) - 1;
        if (id != prev) sent = 0;
        if (id >= 0 && !sent && BIT_ARRAY_TEST(info + 0x12, 14) && (*(uint32_t *)(face + 0xA4) & 1)) {
            obj = (uint8_t *)gGobjArray[id];
            ok = 1;
            side = 1;
            if ((uint8_t)(obj[0x26] - 1) < 2) {
                m = *(int16_t **)(*(uint8_t **)(obj + 8) + 0xC);
                facing.vx = m[2];
                facing.vy = m[5];
                facing.vz = m[8];
                facing.vy = -facing.vy;
                {
                    int32_t *d_ = dot;
                    *d_ = facing.vx * *(int32_t *)(face + 0x44) + facing.vy * *(int32_t *)(face + 0x48) +
                          facing.vz * *(int32_t *)(face + 0x4C);
                }
                if (dot[0] > 0xB4EFFF) {
                    side = 1;
                } else if (dot[0] >= -0xB4F000) {
                    side = 2;
                } else {
                    side = 3;
                }
            } else if (obj[0x26] == 7) {
                vel = *(SfMsgVector *)(*(uint8_t **)(obj + 0xC) + 0x20);
                {
                    int32_t *d_ = dot2;
                    *d_ = EGSMathFIXMul(vel.vx, *(int32_t *)(face + 0x44)) + EGSMathFIXMul(vel.vy, *(int32_t *)(face + 0x48)) +
                          EGSMathFIXMul(vel.vz, *(int32_t *)(face + 0x4C));
                }
                if (dot2[0] <= 0x10000) ok = 0;
                if (*(int32_t *)(face + 0x48) >= 2896 && (vel.vx || vel.vy || vel.vz)) ok = 1;
            } else {
                if (gameObjectsInfo[id * 76 + 0x2A] == 43) ok = 0;
            }
            if (ok) {
                SysPostMessage(24, 4, *(int16_t *)(gobj + 2), id, side, 0, 0, 0);
                sent = 1;
            }
        }
        prev = id;
    }
}