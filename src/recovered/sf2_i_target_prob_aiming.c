#include "sf/recovered.h"

/* iTargetProbAiming: SF2 SYPHON.MAP name (iTargetProbCrouch, iTargetProbLos, iTargetProbMotion, iTargetProbAiming in both
 * games; SF3 1044 bytes, SF2 992). Aiming term of the NPC targeting probability. The angle between the gobj's facing
 * (rotation matrix column, y flipped) and the direction to its target is folded into 0..2048; NPCs of type 2 hand it to
 * NPCPickAimer. For a single-player player gobj the result goes to +36: +(113 - a) / 2 when nearly facing, -(a - 1024) / 32
 * when facing away, -3000 for weapons of class 2 (gWeaponInfo +12 bits 27..29) beyond 1200. When the target is a player:
 * -5000 at +34 while gPlayerRadioFlag is set, else, when target flag bit 3 is set, a penalty from the angle between the
 * player's view and the NPC (0..-60), else 0. */
void iTargetProbAiming(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } TpaVec;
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
    extern uint8_t gPlayerRadioFlag;
    extern uint8_t gWeaponInfo[];
    extern int32_t ratan2(int32_t y, int32_t x);
    extern void NPCPickAimer(int32_t id, int32_t angle);
    uint8_t *t = *(uint8_t **)(gobj + 20);
    uint8_t *o = (uint8_t *)gGobjArray[*(int16_t *)t];
    TpaVec tpos;
    TpaVec pos;
    TpaVec d;
    TpaVec dir;
    TpaVec p1;
    TpaVec p2;
    TpaVec d2;
    int16_t *sv;
    int32_t *op;
    int32_t ang;
    int32_t head;
    int32_t aim;
    int32_t prob;
    int32_t w;

    sv = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    pos = *(TpaVec *)*(uint8_t **)(gobj + 12);
    op = *(int32_t **)(*(uint8_t **)(o + 8) + 12);
    tpos.vx = op[5];
    tpos.vy = op[6];
    tpos.vz = op[7];
    tpos.vy = -tpos.vy;
    dir.vx = sv[2];
    dir.vy = sv[5];
    dir.vz = sv[8];
    dir.vy = -dir.vy;
    head = ratan2(dir.vz, dir.vx);
    prob = 0;
    d.vz = tpos.vz - pos.vz;
    d.vx = tpos.vx - pos.vx;
    d.vy = tpos.vy - pos.vy;
    aim = ratan2(d.vz, d.vx);
    ang = head - aim;
    if (ang < 0)
        ang += 4096;
    if (ang > 2048)
        ang = 4096 - ang;
    if (*(uint8_t *)(gobj + 38) == 2)
        NPCPickAimer(*(int16_t *)(gobj + 2), ang);
    if ((gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj) && !gMultiPlayerFlag) {
        if (ang < 113)
            prob = (113 - ang) >> 1;
        else if (ang > 1024)
            prob = (1024 - ang) >> 5;
        if (gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj)
            w = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
        else
            w = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
        if (((*(uint32_t *)(gWeaponInfo + w * 36 + 12) >> 27) & 7) == 2 && ang > 1200)
            prob = -3000;
        *(int16_t *)(t + 36) = prob;
        return;
    }
    if (o == gPlayerInfo_gobj || o == gPlayer2Info_gobj) {
        if (gPlayerRadioFlag && (o == gPlayerInfo_gobj || o == gPlayer2Info_gobj)) {
            *(int16_t *)(t + 34) = -5000;
            return;
        }
        if (BIT_ARRAY_TEST(*(uint32_t **)(o + 16), 3)) {
            p2 = *(TpaVec *)(*(uint8_t **)(o + 12) + 32);
            p1 = *(TpaVec *)(*(uint8_t **)(gobj + 12) + 32);
            d2.vx = p2.vx - p1.vx;
            d2.vy = p2.vy - p1.vy;
            d2.vz = p2.vz - p1.vz;
            ang = aim - ratan2(d2.vz, d2.vx);
            if (ang < 0)
                ang += 4096;
            if (ang > 2048)
                ang = 4096 - ang;
            if (ang > 1024)
                ang = 2048 - ang;
            prob = -((ang * 120) >> 11);
            *(int16_t *)(t + 34) = prob;
        } else
            *(int16_t *)(t + 34) = 0;
    }
}
