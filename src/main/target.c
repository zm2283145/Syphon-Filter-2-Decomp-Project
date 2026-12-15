#include "sf/recovered.h"

void iTargetProbDistance(uint8_t *gobj)
{
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point_l(void *a, int32_t *b, int32_t *dist) __asm__("EGSGeometry_GetFuzzyXZDistancePoint2Point");
    uint8_t *target = *(uint8_t **)(gobj + 20);
    uint8_t *other = gGobjArray_l[*(int16_t *)target];
    int32_t pos[4];
    int32_t dist;
    int prob;

    if (gobj[38] == 2 && (other == *(uint8_t **)gPlayerInfo || other == *(uint8_t **)(gPlayerInfo + 1372))) {
        dist = *(int16_t *)(*(uint8_t **)(gobj + 28) + 14);
    } else if (other[38] == 2 && (gobj == *(uint8_t **)gPlayerInfo || gobj == *(uint8_t **)(gPlayerInfo + 1372))) {
        dist = *(int16_t *)(*(uint8_t **)(other + 28) + 14);
    } else {
        int32_t *p = (int32_t *)*(uint8_t **)(*(uint8_t **)(other + 8) + 12);
        pos[0] = p[5];
        pos[1] = p[6];
        pos[2] = p[7];
        pos[1] = -pos[1];
        EGSGeometry_GetFuzzyXZDistancePoint2Point_l(*(void **)(gobj + 12), pos, &dist);
    }
    if (!gMultiPlayerFlag && dist < 192) {
        prob = 1000;
    } else {
        int range = **(int16_t **)(target + 28);
        if (gMultiPlayerFlag) {
            prob = (100 - (dist >> 5)) / 4;
        } else {
            prob = (range - dist) >> 5;
        }
    }
    *(int16_t *)(target + 32) = prob;
}

void iTargetProbCrouch(uint8_t *gobj)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    uint8_t *state = *(uint8_t **)(gobj + 20);
    uint8_t *target = (uint8_t *)gGobjArray[*(short *)state];
    *(short *)(state + 52) = 0;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        if (!iBitArrayTest(20, *(uint32_t **)(gobj + 16)) || !iBitArrayTest(1, *(uint32_t **)(gobj + 16)))
            return;
    } else {
        if (target != gPlayerInfo[0].gobj && target != gPlayerInfo[1].gobj)
            return;
        if ((*(uint8_t **)(target + 16))[12] != 2)
            return;
    }
    *(short *)(state + 52) = *(short *)(*(uint8_t **)(state + 28) + 44);
}

/* Bulk sweep round 10: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iTargetProbLos: Updates a target line-of-sight hit value from the visibility flags and lock time, scaled by level and difficulty and capped per weapon; resets it when the target is not visible. */
void iTargetProbLos(uint8_t *gobj)
{
    #define TARGET_GOBJ(i) ({ int16_t _i = (i); gGobjArray[_i]; })

    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_gobj __asm__("sf_gPlayer2Info");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gDifficultyHard;
    extern uint8_t gSuperAmmo;
    extern uint8_t *gLevData;
    uint8_t *t = *(uint8_t **)(gobj + 20);
    int32_t visible = 0;

    if (gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj) {
        uint8_t *o = TARGET_GOBJ(*(int16_t *)t);
        if ((*(uint32_t *)t & 0x20000) && *(int16_t *)(o + 2) == *(int16_t *)(t + 64))
            visible = 1;
    } else if ((*(uint32_t *)t & 0x20000) && *(int16_t *)t == *(int16_t *)(t + 64)) {
        uint32_t *st = *(uint32_t **)(gobj + 28);
        if ((st[0] & 0x40) && (!(st[1] & 1) || (st[0] & 0x800)))
            visible = 1;
    }
    if (visible) {
        if (gobj != gPlayerInfo_gobj && gobj != gPlayer2Info_gobj) {
            uint32_t b;
            int32_t k;

            visible = *(int32_t *)(t + 224);
            if (visible < 0) {
                int32_t now = gExeTick;

                b = visible & 0x7FFFFFFF;
                visible = now - ((int32_t *)t)[55];
                if (visible < 40)
                    ((int32_t *)t)[55] = now - ((b << 2) * (40 - visible)) / 40;
                else
                    ((int32_t *)t)[55] = now;
            }
            b = (uint32_t)(gExeTick - ((int32_t *)t)[55]) >> 2;
            if (b > 1024)
                b = 1024;
            *(int32_t *)(t + 224) = b;
            if (*(int16_t *)t == *(int16_t *)(gPlayerInfo_gobj + 2) || (gMultiPlayerFlag && *(int16_t *)t == *(int16_t *)(gPlayer2Info_gobj + 2))) {
                k = *(int16_t *)(gLevData + 76)
                    + ((int32_t)(*(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) << 20) >> 28);
                if (k < 0)
                    k = 0;
            } else {
                k = 3;
            }
            if (gDifficultyHard
                && (*(int16_t *)t == *(int16_t *)(gPlayerInfo_gobj + 2) || (gMultiPlayerFlag && *(int16_t *)t == *(int16_t *)(gPlayer2Info_gobj + 2)))
                && !(*(uint32_t *)(*(uint8_t **)(gobj + 28) + 4) & 1)) {
                if (sf2_level_index[0] == 0)
                    k += 5;
                else
                    k += 6;
            }
            *(int16_t *)(t + 46) = k * b;
            if (*(int16_t *)(t + 46) > *(int16_t *)(*(uint8_t **)(t + 28) + 26))
                *(int16_t *)(t + 46) = *(int16_t *)(*(uint8_t **)(t + 28) + 26);
        } else if (gSuperAmmo) {
            *(int16_t *)(t + 46) = 200;
        }
    } else {
        int32_t seen = ((int32_t *)t)[56];
        *(int16_t *)(t + 46) = *(uint16_t *)(*(uint8_t **)(t + 28) + 40);
        if (seen >= 0) {
            ((uint32_t *)t)[56] = seen | 0x80000000;
            ((int32_t *)t)[55] = gExeTick;
        }
    }
}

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

void ResetProbTimers(void *state)
{
    extern uint32_t sf_prob_timer_word_8011f604;
    uint32_t last = sf_prob_timer_word_8011f604;
    uint8_t *p = (uint8_t *)state;
    *(uint16_t *)(p + 0x3E) = 0;
    *(uint32_t *)(p + 0xDC) = 0;
    *(uint32_t *)(p + 0xE0) = 0x80000000;
    *(uint32_t *)(p + 0xE4) = last;
}

/* Follows ResetProbTimers, as in the January 17 prototype map. Runs the
 * target's probability callbacks, updates the hit probability at +0x3E and
 * maintains the on-screen target marker. */
void TargetCalcProb(int32_t arg0) {
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    extern int32_t D_8011F0F0;
    extern int16_t taser_a[] __asm__("gTaserGobjID");
    extern uint8_t d6cc_a[] __asm__("D_8011F6CC");
    extern uint8_t radio_a[] __asm__("gPlayerRadioFlag");
    extern uint8_t multi_a[] __asm__("gMultiPlayerFlag");
    extern uint8_t *p1_a[] __asm__("gPlayerInfo");
    extern uint8_t *p2_a[] __asm__("sf_gPlayer2Info");
    extern uint8_t **gobjs_a[] __asm__("gGobjArray");
    extern uint8_t *info_a[] __asm__("gameObjectsInfo");
    extern int32_t a64c_a[] __asm__("D_8012A64C");
    extern int32_t d594_a[] __asm__("D_80138594");
    extern uint32_t gWeaponPickupAmmo[][9];
    extern void iTargetProbLos(uint8_t *);
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextRemoveString(int32_t);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern int32_t InterfaceAddMarker(int32_t, uint8_t *, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    uint8_t *g;
    uint8_t *p;
    uint8_t *t;
    uint8_t *c;
    int16_t i;
    int32_t old;
    int16_t v;
    int32_t w;
    int32_t f;
    int32_t m;
    int32_t k;
    void (*fn)(uint8_t *);

    g = gobjs_a[0][arg0];
    p = *(uint8_t **)(g + 0x14);
    if (*(int16_t *)(*(uint8_t **)(g + 0x18) + 8) <= 0 || taser_a[0] == arg0) {
        ResetProbTimers(p);
        *(int16_t *)p = -1;
        return;
    }
    if (*(int16_t *)p < 0) {
        ResetProbTimers(p);
        return;
    }
    t = gobjs_a[0][*(int16_t *)p];
    for (i = 0; i < 15; i++) {
        ((int16_t *)(p + 0x20))[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        fn = ((void (**)(uint8_t *))(p + 4))[i];
        if (fn == 0) {
            break;
        }
        fn(g);
    }
    if (g[0x26] == 2) {
        if (d6cc_a[0] != 0 || radio_a[0] != 0 || (*(int32_t *)(*(uint8_t **)(g + 0x1C) + 0xC) & 0xF) == 1
            || *(int32_t *)(*(uint8_t **)(*(uint8_t **)(p1_a[0] + 0x20) + 0xE0) + 0x134) == 0x11) {
            ResetProbTimers(p);
            *(int16_t *)(p + 0x3E) = 0;
            return;
        }
        if ((*(int32_t *)(*(uint8_t **)(g + 0x1C) + 4) & 1)
            && (*(int16_t *)(t + 2) == *(int16_t *)(p1_a[0] + 2) || (multi_a[0] != 0 && *(int16_t *)(t + 2) == *(int16_t *)(p2_a[0] + 2)))) {
            old = *(int16_t *)(p + 0x3E);
            iTargetProbLos(g);
            v = *(int16_t *)(p + 0x2E) * 2;
            *(int16_t *)(p + 0x3E) = v;
            if (OBJ_FLAG(t, 10) && v >= 100) {
                *(int16_t *)(p + 0x3E) = 99;
            }
            if (*(int16_t *)(p + 0x3E) > 0) {
                f = 0;
                if (g == p1_a[0] || g == p2_a[0]) {
                    k = *(int32_t *)(*(uint8_t **)(g + 0x20) + 0xCC);
                } else {
                    k = *(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F;
                }
                if (*(int16_t *)(p + 0x20) == 1000) {
                    *(int16_t *)(p + 0x3E) += 1000;
                }
                if (k == 0x16 || k == 0x17 || k == 0x15 || k == 0x1C) {
                    f = 1;
                }
                if (D_8011F0F0 == -1 || !TextIsStringShowing(D_8011F0F0)) {
                    if (!f) {
                        D_8011F0F0 = InterfaceAddMarker(a64c_a[0], t, d594_a[0], 8);
                    }
                } else if (f) {
                    TextRemoveString(D_8011F0F0);
                    D_8011F0F0 = -1;
                } else {
                    TextChangeStringDuration(D_8011F0F0, 8);
                }
                if (!OBJ_FLAG(g, 8)) {
                    CASRequestAction(*(int16_t *)(g + 2), 0x2B);
                }
                c = *(uint8_t **)(g + 0x1C);
                if (!(*(int32_t *)c & 0x800000)) {
                    *(int32_t *)c |= 0x10000;
                }
                *(int32_t *)(*(uint8_t **)(g + 0x1C) + 4) |= 2;
                return;
            }
            if (*(int16_t *)(p + 0x3E) < 0 && old >= 31) {
                *(int32_t *)(*(uint8_t **)(g + 0x1C) + 4) |= 4;
            }
            TextRemoveString(D_8011F0F0);
            *(int32_t *)*(uint8_t **)(g + 0x1C) &= ~0x10000;
            c = *(uint8_t **)(g + 0x1C);
            D_8011F0F0 = -1;
            *(int32_t *)(c + 4) &= ~2;
            return;
        }
    }
    if (g == p1_a[0] || g == p2_a[0]) {
        m = *(int32_t *)(*(uint8_t **)(g + 0x20) + 0xCC);
    } else {
        m = *(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F;
    }
    v = gWeaponPickupAmmo[m][3] & 0x3F;
    *(int16_t *)(p + 0x3E) = v;
    if (t == p1_a[0] || t == p2_a[0]) {
        if (*(int16_t *)(*(uint8_t **)(*(uint8_t **)(t + 8) + 0x1C) + 4) + *(int16_t *)(*(uint8_t **)(*(uint8_t **)(t + 8) + 0x1C) + 6) + *(int16_t *)(*(uint8_t **)(*(uint8_t **)(t + 8) + 0x1C) + 8) < 0x400) {
            *(int16_t *)(p + 0x3E) = v - 40;
        }
    }
    for (i = 0; i < 15; i++) {
        *(int16_t *)(p + 0x3E) += ((int16_t *)(p + 0x20))[i];
    }
    if (*(int16_t *)(p + 0x3E) < 0) {
        *(int16_t *)(p + 0x3E) = 0;
    }
    if (g == p1_a[0] || g == p2_a[0]) {
        c = *(uint8_t **)(g + 0x20);
        w = *(int32_t *)(c + 0xCC);
        if (w == 0x13 || w == 0x14) {
            *(int16_t *)(p + 0x3E) = 0;
            return;
        }
        if (*(int16_t *)(p + 0x3E) < 15 && (*(int32_t *)p & 0x20000) && c[0x548] != 0 && ((gWeaponPickupAmmo[w][0] >> 27) & 7) == 1) {
            *(int16_t *)(p + 0x3E) = 15;
        }
    }
#undef OBJ_FLAG
}

/* TargetSetThreatLevel: SYPHON.MAP name (ported from the SF3 main-a match) (508 bytes in both games). Recomputes a gobj's threat level
 * (target record +20, word +232): 0 without a target (also clearing target flag 0x20000) or when unarmed (players:
 * weapon at +204 of their info, others: object-info weapon bits; class 24 always counts as armed), 1 for a type-2 gobj
 * whose AI mode bits (+12 & 0x30) are not 32, else the target distance term (+62 << 12) / 100 clamped to 1..4096.
 * When the target is a player whose info flag +516 is set, the old 0xC000 bits are kept. */
void TargetSetThreatLevel(int32_t id)
{
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *tgt = *(uint8_t **)(gobj + 20);
    int32_t level;
    int32_t weapon;
    int32_t t;

    if (*(int16_t *)tgt < 0) {
        *(uint32_t *)tgt &= ~0x20000;
        level = 0;
    } else {
        if (gameObjectsInfo[id * 76 + 42] != 24) {
            if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info)
                weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
            else
                weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
            if (weapon == 0) {
                level = 0;
                goto clamp;
            }
        }
        if (gobj[38] == 2 && (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 12) & 0x30) != 32) {
            level = 1;
        } else {
            level = (*(int16_t *)(tgt + 62) << 12) / 100;
            if (level <= 0)
                level = 1;
        }
    }
clamp:
    if (level > 4096)
        level = 4096;
    t = **(int16_t **)(gobj + 20);
    if (t >= 0 && (t == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && t == *(int16_t *)(sf_gPlayer2Info + 2)))
        && *(int32_t *)(*(uint8_t **)(gGobjArray[t] + 32) + 516))
        level |= *(uint32_t *)(tgt + 232) & 0xC000;
    *(uint32_t *)(tgt + 232) = level;
}

void iTargetCameraUpdate(uint8_t *player)
{
    extern void JoystickSetCamtrollerModeTarget(uint8_t *, int, uint8_t *, int);
    extern int JoystickSetMode(uint8_t *, int);
    uint8_t *cam = *(uint8_t **)(player + 32);
    int mode = *(int *)(*(uint8_t **)(cam + 220) + 8);
    short id;
    if (cam[1352] && (id = **(short **)(player + 20)) >= 0
        && (!gMultiPlayerFlag || (**(int **)(player + 20) & 0x800000)))
        JoystickSetCamtrollerModeTarget(player, 1, (uint8_t *)gGobjArray[id], 0);
    else
        JoystickSetCamtrollerModeTarget(player, 0, 0, 0);
    if (mode == 6)
        JoystickSetMode(*(uint8_t **)(*(uint8_t **)(player + 32) + 220), 6);
}

/* ValidateTarget: Checks whether a candidate object can be targeted by the player: range, facing angle, visibility and weapon limits, optionally rejecting the current target. */
uint8_t ValidateTarget(uint8_t *obj, int32_t idx, uint8_t flag)
{
    typedef struct { int32_t w[4]; } SfVtQuad;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void EGSGeometry_VectorGetXZAngleFromZAxis(int32_t *dir, int32_t *angle);
    extern uint8_t TargetViewConeCheck(int32_t id, SfVtQuad *from, int32_t *dir, int32_t range, int32_t cone, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(void *a, void *b, int32_t *dist);
    extern uint32_t EGSDisplayGetFuzzyFoggedOutDistance(void);
    uint8_t *tgt = ((uint8_t **)gGobjArray)[idx];
    uint8_t result = 0;
    uint8_t isp;
    int32_t pos[3];
    SfVtQuad from;
    int32_t dir[3];
    int32_t v[3];
    struct { int16_t m[9]; int16_t pad; int32_t t[3]; } mat;
    int32_t angle;
    int32_t dist;
    int32_t cone;
    int32_t *pv;

    if (!(**(uint32_t **)(tgt + 20) & 0x10000))
        return 0;
    if (tgt[39] & 2)
        return 0;
    from = **(SfVtQuad **)(obj + 12);
    {
        uint8_t *vp = *(uint8_t **)(*(uint8_t **)(tgt + 8) + 12);
        pos[0] = *(int32_t *)(vp + 20);
        pos[1] = *(int32_t *)(vp + 24);
        pos[2] = *(int32_t *)(vp + 28);
        pos[1] = -pos[1];
    }
    if (**(int32_t **)(tgt + 8) == 0)
        return 0;
    if (obj == gPlayerInfo || obj == sf_gPlayer2Info) {
        int16_t *src = ***(int16_t ****)(*(uint8_t **)(obj + 32) + 224);
        mat.m[0] = src[0];
        mat.m[1] = -src[1];
        mat.m[2] = src[2];
        mat.m[3] = -src[3];
        mat.m[4] = src[4];
        mat.m[5] = -src[5];
        mat.m[6] = src[6];
        mat.m[7] = -src[7];
        mat.m[8] = src[8];
        v[0] = mat.m[0];
        v[1] = mat.m[3];
        v[2] = mat.m[6];
        pv = v;
        if (v[1]) {
            v[1] = 0;
            GTEMath_VectorNormal((uint32_t *)pv, (uint32_t *)pv);
        }
        dir[0] = -v[2];
        dir[1] = 0;
        dir[2] = v[0];
    } else {
        uint32_t *bits = *(uint32_t **)(obj + 16);
        int32_t index = 20;
        int32_t word;
        uint32_t mask;
        if ((uint32_t)bits & 3) {
            index += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        if (bits[word] & mask) {
            int16_t *r = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
            dir[0] = r[2];
            dir[1] = r[5];
            dir[2] = r[8];
            dir[1] = -dir[1];
        } else {
            EGSFrameGetOrientation(*(const SfFrame **)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 24) + 56), 0, (SfVector3Words12 *)dir);
            dir[0] = -dir[0];
            dir[1] = -dir[1];
            dir[2] = -dir[2];
        }
    }
    dir[1] = 0;
    EGSGeometry_VectorGetXZAngleFromZAxis(dir, &angle);
    if (obj == gPlayerInfo || obj == sf_gPlayer2Info) {
        isp = (*(uint8_t **)(obj + 32))[0x548];
        if (*(int16_t *)(*(uint8_t **)(tgt + 24) + 8) <= 0 && !isp) {
            **(uint32_t **)(tgt + 20) &= ~0x10000;
            result = 0;
        } else if (isp || (**(uint32_t **)(tgt + 20) & 0x100000) || gMultiPlayerFlag) {
        cone = 625;
        if (isp)
            cone = 2048;
        if (!flag)
            cone = 4096;
        result = TargetViewConeCheck(*(int16_t *)(obj + 2), &from, dir, 32000, cone, pos);
        if (isp && !result)
            result = 3;
        } else
            result = 0;
    }
    if (gMultiPlayerFlag) {
        EGSGeometry_GetFuzzyXZDistancePoint2Point(*(void **)(gPlayerInfo + 12), *(void **)(sf_gPlayer2Info + 12), &dist);
        if (EGSDisplayGetFuzzyFoggedOutDistance() < dist || *(int16_t *)(*(uint8_t **)(tgt + 24) + 8) <= 0) {
            **(uint32_t **)(obj + 20) &= ~0x800000;
        } else if ((**(uint32_t **)(tgt + 20) & 0x400000) || (**(uint32_t **)(obj + 20) & 0x20000)) {
            **(uint32_t **)(obj + 20) |= 0x800000;
        } else if (**(uint32_t **)(obj + 20) & 0x800000) {
            if (dist > 1600)
                **(uint32_t **)(obj + 20) &= ~0x800000;
        }
    }
    return result;
}

int32_t FindTarget(uint8_t *object)
{
    typedef struct {
        uint8_t pad0[36];
        uint16_t status;
        uint8_t pad1[4];
        uint8_t type;
        uint8_t pad2[33];
    } ObjectInfo;
    typedef struct {
        uint8_t ready;
        uint8_t pad0[11];
        uint32_t ownership;
        uint8_t pad1[20];
    } TargetStatus;
    typedef struct {
        int32_t x, y, z;
    } Position;
    extern uint8_t targetMultiplayer[16];
    extern uint16_t targetDistanceLimit;
    extern const volatile int16_t targetTaserSelection;
    extern uint8_t *volatile targetPlayer, *volatile targetOtherPlayer;
    extern uint8_t **volatile targetObjects;
    extern ObjectInfo *volatile targetObjectInfo;
    extern TargetStatus targetStatuses[];
    extern uint8_t (*volatile targetFilter)(int16_t);
    extern uint8_t ValidateTarget(uint8_t *, int32_t, uint8_t);
    extern int32_t NPCPickNPCTarget(int32_t);
    extern int32_t npcGetActive(int32_t, int32_t);
    extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *, int *, int *);
    struct {
        Position position;
        uint8_t pad0[4];
        int32_t distance;
        uint8_t pad1[4];
    } scratch;
    register uint8_t *self __asm__("$16");
    register int32_t nearest __asm__("$20");
    register int32_t fallback __asm__("$23");
    register int32_t normalDistance __asm__("$21");
    register int32_t fallbackDistance __asm__("$22");
    register int32_t index __asm__("$18");
    register uint8_t *candidate __asm__("$19");
    register int32_t eligible __asm__("$17");
    register int32_t multiplayer __asm__("$2");
    register int32_t start __asm__("$4");
    register int32_t arrayOffset __asm__("$2");

#define SHORT_AT(ptr, offset) (*(int16_t *)((ptr) + (offset)))
#define WORD_AT(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    multiplayer = targetMultiplayer[0];
    normalDistance = targetDistanceLimit;
    __asm__ ("" : "=r"(normalDistance) : "0"(normalDistance), "r"(multiplayer));
    self = object;
    BIND(self);
    nearest = -1;
    BIND(nearest);
    fallback = -1;
    BIND(fallback);
    fallbackDistance = 32000;
    BIND(fallbackDistance);
    if (multiplayer) {
        register uint8_t *argObject __asm__("$4");
        register int32_t targetIndex __asm__("$5");
        register int32_t valid __asm__("$2");
        uint8_t *other = targetPlayer;
        if (self == other)
            other = targetOtherPlayer;
        nearest = SHORT_AT(other, 2);
        __asm__ ("move %0,%1" : "=r"(argObject) : "r"(self), "r"(nearest));
        targetIndex = nearest;
        __asm__ volatile (
            ".set\tnoreorder\n\t"
            "jal ValidateTarget\n\t"
            "li $6,1\n\t"
            ".set\treorder"
            : "=r"(valid), "=r"(argObject), "=r"(targetIndex) : "1"(argObject), "2"(targetIndex)
            : "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
              "$24", "$25", "$31", "hi", "lo", "memory");
        if (!(uint8_t)valid)
            nearest = -1;
        goto select_result;
    }

    {
        register int32_t type __asm__("$3") = self[38];
        BIND(type);
        if (type == 2) {
            nearest = SHORT_AT(targetPlayer, 2);
            if (PTR_AT(self, 28))
                nearest = NPCPickNPCTarget(SHORT_AT(self, 2));
            goto select_result;
        }
    }
    {
        register int32_t taser __asm__("$2");
        __asm__ volatile ("lh %0,targetTaserSelection" : "=r"(taser) : : "memory");
        if (taser >= 0)
            return taser;
    }
    start = 0;
    goto scan_next;
    do {
        register int32_t classId __asm__("$4");
        register int32_t faction __asm__("$5");
        uint8_t *health;
        register uint8_t *flags __asm__("$4");
        register uint8_t *currentPlayer __asm__("$3");
        register uint8_t **objects __asm__("$3") = targetObjects;
        register int32_t quarterIndex __asm__("$2");
        BIND(index);
        candidate = *(uint8_t **)((uint32_t)arrayOffset + (uint32_t)objects);
        start = -1;
        if (!candidate || !PTR_AT(candidate, 24))
            goto scan_next;
        if (self == targetPlayer || self == targetOtherPlayer) {
            register uint8_t *controls __asm__("$2") = PTR_AT(self, 32);
            BIND(controls);
            faction = WORD_AT(controls, 204);
            quarterIndex = index * 4;
        } else {
            register int32_t selfIndex __asm__("$3") = SHORT_AT(self, 2);
            register uint32_t status __asm__("$2") = targetObjectInfo[selfIndex].status;
            BIND(status);
            faction = status & 63;
            quarterIndex = index * 4;
        }
        {
            register int32_t classOffset __asm__("$2");
            register ObjectInfo *objectsInfo __asm__("$3") = targetObjectInfo;
            BIND(quarterIndex);
            classOffset = ((quarterIndex + index) * 4 - index) * 4;
            classId = *(uint8_t *)((uint32_t)classOffset + (uint32_t)objectsInfo + 42);
        }
        currentPlayer = targetPlayer;
        BIND(currentPlayer);
        if (self != currentPlayer && self != targetOtherPlayer) {
            eligible = 1;
        } else {
            eligible = 0;
            if (classId == 2)
                goto apply_eligibility;
            if (classId == 3) {
                int32_t controller = (targetStatuses[faction].ownership >> 6) & 1023;
                if (controller == 1022)
                    controller = -2;
                if (controller != -2)
                    goto apply_eligibility;
            }
            if (!targetStatuses[faction].ready)
                goto apply_eligibility;
            {
                uint8_t (*filter)(int16_t) = targetFilter;
                if (filter && !filter((int16_t)index))
                    goto apply_eligibility;
            }
            eligible = 1;
        }
apply_eligibility:
        BIND(eligible);
        {
            register int32_t active __asm__("$2");
            register int32_t enabled __asm__("$5");
            register uint32_t oldFlags __asm__("$3");
            register uint32_t inactiveMask __asm__("$2");
            register uint32_t enabledBit __asm__("$2");
            health = PTR_AT(candidate, 24);
            __asm__ volatile ("lh %0,8(%1)" : "=r"(active) : "r"(health) : "memory");
            flags = PTR_AT(candidate, 20);
            __asm__ (
                ".set\tnoreorder\n\t"
                "blez %1,1f\n\t"
                "move %0,$0\n\t"
                "move %0,%2\n"
                "1:\n\t"
                ".set\treorder"
                : "=&r"(enabled) : "r"(active), "r"(eligible), "r"(flags));
            __asm__ ("lui %0,0xfffe" : "=r"(inactiveMask) : "r"(enabled));
            oldFlags = WORD_AT(flags, 0);
            __asm__ ("ori %0,%0,0xffff" : "=r"(inactiveMask) : "0"(inactiveMask), "r"(oldFlags));
            oldFlags &= inactiveMask;
            BIND(oldFlags);
            enabledBit = enabled << 16;
            BIND(enabledBit);
            oldFlags |= enabledBit;
            BIND(oldFlags);
            WORD_AT(flags, 0) = oldFlags;
        }
        if (!(WORD_AT(PTR_AT(candidate, 20), 0) & (1u << 19)) ||
            index == SHORT_AT(self, 2))
            goto next;
        if (PTR_AT(self, 32)[1352] && index == SHORT_AT(PTR_AT(self, 20), 0))
            goto next;

        eligible = ValidateTarget(self, index, 1);
        {
            uint8_t *fixed = PTR_AT(candidate, 28);
            if (fixed &&
                (SHORT_AT(PTR_AT(candidate, 20), 0) == SHORT_AT(targetPlayer, 2) ||
                 (targetMultiplayer[0] &&
                  SHORT_AT(PTR_AT(candidate, 20), 0) == SHORT_AT(targetOtherPlayer, 2)))) {
                scratch.distance = SHORT_AT(fixed, 14);
            } else {
                uint8_t *matrix = PTR_AT(PTR_AT(candidate, 8), 12);
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                x = WORD_AT(matrix, 20);
                *(volatile int32_t *)&scratch.position.x = x;
                y = WORD_AT(matrix, 24);
                *(volatile int32_t *)&scratch.position.y = y;
                z = WORD_AT(matrix, 28);
                *(volatile int32_t *)&scratch.position.y = -y;
                *(volatile int32_t *)&scratch.position.z = z;
                EGSGeometry_GetFuzzyXZDistancePoint2Point((int *)PTR_AT(self, 12),
                                                          (int *)&scratch.position,
                                                          &scratch.distance);
            }
        }
        if (eligible == 1) {
            if (PTR_AT(self, 32)[1352] && !(WORD_AT(PTR_AT(candidate, 20), 0) & (1u << 20)))
                eligible = 2;
            if (eligible == 1) {
                if (scratch.distance < (int16_t)normalDistance) {
                    nearest = index;
                    normalDistance = scratch.distance;
                }
                goto next;
            }
        }
        if (PTR_AT(self, 32)[1352]) {
            register int32_t limit __asm__("$2") = (int32_t)((uint32_t)fallbackDistance << 16);
            if (eligible) {
                BIND(limit);
                if (scratch.distance < (limit >> 16)) {
                    fallback = index;
                    fallbackDistance = scratch.distance;
                }
            }
        }
next:
        start = -1;
scan_next:
        index = npcGetActive(start, 5);
        arrayOffset = index * 4;
    } while (index >= 0);
select_result:
    if (fallback != -1 && nearest == -1)
        nearest = fallback;
    return nearest;
#undef BIND
#undef PTR_AT
#undef WORD_AT
#undef SHORT_AT
}

/* TargetInitGobj: SYPHON.MAP name. Allocates and clears the 236-byte target record of a game object when none is given,
 * clears its 15 probability slots, points it at its mProbTable row and installs the probability callback list for the
 * mode (1/2: distance, crouch, LOS, motion, aiming; 3: no crouch; 0: none), then resets the target state and stamps
 * gExeTick. Ported from the SF3 match (the SF2 record is 236 bytes). Field names are authored. */
void TargetInitGobj(uint8_t *gobj, void *target, int mode)
{
    typedef int (*TargetProbFn)(void);
    typedef struct { uint8_t data[54]; } ProbRow;
    typedef struct {
        int32_t id : 16;
        uint32_t active : 1;
        uint32_t f17 : 1;
        uint32_t f18 : 1;
        uint32_t f19 : 1;
        uint32_t f20 : 1;
        uint32_t rest : 11;
        TargetProbFn probFn[6];
        ProbRow *prob;
        int16_t probValue[15];
        uint8_t pad62[2];
        int16_t target0;
        int16_t target1;
        int16_t target2;
        uint8_t pad70[2];
        int16_t count;
        uint8_t pad74[146];
        int32_t timer0;
        int32_t timer1;
        int32_t tick;
        int32_t timer2;
    } TargetInfo;
    extern ProbRow mProbTable[];
    extern int iTargetProbDistance(void);
    extern int iTargetProbCrouch(void);
    extern int iTargetProbLos(void);
    extern int iTargetProbMotion(void);
    extern int iTargetProbAiming(void);
    TargetInfo *t = target;
    int i;

    if (t == 0) {
        t = (TargetInfo *)EGSMemMalloc(236);
        memset(t, 0, 236);
    }
    *(TargetInfo **)(gobj + 20) = t;
    for (i = 14; i >= 0; i--)
        t->probValue[i] = 0;
    t->prob = &mProbTable[mode - 1];
    if (mode == 1)
        goto all;
    if (mode == 2) {
    all:
        t->probFn[0] = iTargetProbDistance;
        t->probFn[1] = iTargetProbCrouch;
        t->probFn[2] = iTargetProbLos;
        t->probFn[3] = iTargetProbMotion;
        t->probFn[4] = iTargetProbAiming;
        t->probFn[5] = 0;
    } else if (mode == 3) {
        t->probFn[0] = iTargetProbDistance;
        t->probFn[1] = iTargetProbLos;
        t->probFn[2] = iTargetProbMotion;
        t->probFn[3] = iTargetProbAiming;
        t->probFn[4] = 0;
    } else if (mode == 0) {
        t->probFn[0] = 0;
    }
    t->timer1 = 0x80000000;
    t->timer0 = 0;
    t->count = 0;
    t->timer2 = 0;
    t->target0 = -1;
    t->target2 = -1;
    t->target1 = -1;
    t->f19 = 0;
    t->f17 = 0;
    t->f20 = 0;
    t->id = -1;
    t->active = 1;
    t->tick = gExeTick;
}

int TargetAcquireNext(char *target)
{
    extern int FindTarget(char *);
    int found = FindTarget(target);
    if (found == -1)
        return **(short **)(target + 0x14);
    return found;
}

/* iTargetModeRelCB: SYPHON.MAP name. Display-interrupt callback: if the target-mode release is pending, re-acquire in
 * mode 2; then clear the pending flag (player info +1354) and the object's 0x800000 state bit. */
void iTargetModeRelCB(uint8_t *gobj)
{
    extern void TargetAcquire(uint8_t *gobj, int mode);

    uint8_t *self = gobj;

    if (*(uint8_t *)(*(uint8_t **)(gobj + 32) + 1354))
        TargetAcquire(gobj, 2);
    *(uint8_t *)(*(uint8_t **)(self + 32) + 1354) = 0;
    **(uint32_t **)(self + 20) &= ~0x800000;
}

void sf_func_8004CF8C(int16_t id, int32_t msg) {
    typedef struct { uint8_t pad[0x24]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad2[0x4C - 0x26]; } ObjInfo;
    typedef struct { uint8_t flag; uint8_t pad[0x23]; } AmmoEntry;
    extern ObjInfo *gObjInfoA[] __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArrayA[] __asm__("gGobjArray");
    extern AmmoEntry gWeaponPickupAmmo[];
    extern uint8_t *gPlayerInfoA[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2InfoA[] __asm__("sf_gPlayer2Info");
    extern int32_t D_80138590;
    extern void TargetAcquire(uint8_t *, int32_t);
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern void TextRemoveString(int32_t);
    extern int32_t InterfaceMessage(int32_t, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    uint8_t *gobj;
    uint8_t *info;
    int16_t *tgt;
    int32_t str;
    uint8_t bad;
    int32_t w;
    uint8_t *flags;
    uint8_t *cur;

    gobj = gGobjArrayA[0][id];
    info = *(uint8_t **)(gobj + 0x20);
    flags = info + 0x548;
    if (msg == 3) {
        if (flags[1] != 0) {
            flags[0] = 1;
            TargetAcquire(gobj, 1);
            flags[1] = 0;
            return;
        }
        TargetAcquire(gobj, 0);
        cur = *(uint8_t **)(gobj + 0x20);
        if (cur[0x548] == 0) {
            return;
        }
        tgt = *(int16_t **)(gobj + 0x14);
        str = *(int32_t *)(cur + 0x54C);
        bad = 0;
        if (*tgt < 0 || (gMultiPlayerFlag != 0 && !(*(int32_t *)tgt & 0x800000))) {
            bad = 1;
        }
        if (TextIsStringShowing(str) != 0) {
            if (bad) {
                TextChangeStringDuration(str, 0x28);
            } else {
                TextRemoveString(str);
            }
            return;
        }
        if (bad && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xE0) + 0x134) != 0x11) {
            if (gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) {
                w = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            } else {
                w = gObjInfoA[0][*(int16_t *)(gobj + 2)].weapon;
            }
            if (gWeaponPickupAmmo[w].flag != 0) {
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x54C) = InterfaceMessage(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xD8), D_80138590, 0);
            }
        }
    } else if (msg == 4) {
        flags[2] = 0;
        if (flags[0] != 0) {
            flags[1] = 1;
            return;
        }
        if ((gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0) {
            CASRequestAction(id, 0xE);
        }
        **(int16_t **)(gobj + 0x14) = -1;
        flags[0] = 1;
    }
}

/* TargetAcquireNoneCAS: SYPHON.MAP name. Animation callback: event 66 marks the target-mode release pending and queues
 * iTargetModeRelCB five frames later; any other event re-acquires in mode 2. */
void TargetAcquireNoneCAS(int16_t id, int event)
{
    extern void TargetAcquire(uint8_t *gobj, int mode);
    extern void iTargetModeRelCB(uint8_t *gobj);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    if (event == 66) {
        *(uint8_t *)(*(uint8_t **)(gobj + 32) + 1354) = 1;
        EGSDisplayQueueInterrupt((SfAddress)iTargetModeRelCB, 5, (uint32_t)gobj);
    } else {
        TargetAcquire(gobj, 2);
    }
}

void TargetAimCAS(int32_t actorId)
{
    typedef struct {
        uint8_t pad[36];
        uint16_t flags;
        uint8_t remainder[38];
    } ObjectInfo;
    typedef struct {
        uint8_t ready;
        uint8_t remainder[35];
    } WeaponInfo;
    extern const ObjectInfo *objects __asm__("gameObjectsInfo");
    extern const WeaponInfo weapons[] __asm__("playerWeaponActionReady");
    extern SfAddress firstActor __asm__("sf2_joystick_actor_0");
    extern SfAddress secondActor __asm__("sf2_joystick_actor_1");
    /* This call site passes a zero in the full O32 flag slot. */
    extern void requestAim(SfAddress, SfLosVector *, SfAddress, uint32_t,
                           uint8_t, uint8_t, int32_t) __asm__("AnimateGobjRequestAim");
    struct {
        volatile int32_t axis[4];
        SfLosVector point;
        volatile int32_t normal[4];
        volatile uint16_t matrix[9];
        uint8_t pad[14];
    } scratch;
    register int32_t actorSlot __asm__("$4") = (uint32_t)actorId << 16;
    register SfAddress *actors __asm__("$2");
    register uint8_t *gobj __asm__("$16");
    register int32_t alternate __asm__("$8");
    register int32_t weapon __asm__("$3");
    register int32_t ineligible __asm__("$4");
    uint8_t *traits;

#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
#define READ_WORD(ptr, off) (*(uint32_t *)((ptr) + (off)))
#define READ_H(ptr, off) (*(int16_t *)((ptr) + (off)))
#define IS_LOCAL() ((SfAddress)(uintptr_t)gobj == firstActor || (SfAddress)(uintptr_t)gobj == secondActor)
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define READ_CELL(out, index) \
    __asm__ volatile ("lhu %0,%1" : "=r"(out) : "m"(matrix[index]) : "memory")
    __asm__ ("" : "=r"(actorSlot) : "0"(actorSlot));
    actors = gGobjArray;
    __asm__ ("" : "=r"(actors) : "0"(actors));
    actorSlot >>= 14;
    __asm__ ("" : "=r"(actorSlot) : "0"(actorSlot) : "$16", "$31");
    actorSlot = (uintptr_t)actorSlot + (uintptr_t)actors;
    __asm__ ("" : "=r"(actorSlot) : "0"(actorSlot));
    gobj = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)actorSlot;
    __asm__ ("" : "=r"(gobj) : "0"(gobj) : "$8");
    alternate = 0;
    if (IS_LOCAL()) {
        weapon = READ_WORD(READ_PTR(gobj, 32), 204);
    } else {
        register int32_t objectIndex __asm__("$3") = READ_H(gobj, 2);
        register uint32_t objectFlags __asm__("$2");
        BIND1(objectIndex);
        objectFlags = objects[objectIndex].flags;
        BIND1(objectFlags);
        weapon = objectFlags & 63;
    }
    __asm__ ("" : "=r"(weapon), "=r"(alternate) : "0"(weapon), "1"(alternate) : "$4");
    ineligible = 0;
    if (!weapon || (uint32_t)(weapon - 19) < 2) {
        ineligible = 1;
    } else {
        register int32_t ready __asm__("$2") = weapons[weapon].ready;
        BIND1(ready);
        if (!ready) {
            ineligible = 1;
        } else {
            register int32_t excludedWeapon __asm__("$2") = weapon - 22;
            BIND1(excludedWeapon);
            if ((uint32_t)excludedWeapon < 2)
                ineligible = 1;
        }
    }
    __asm__ ("" : "=r"(ineligible) : "0"(ineligible));
    if (ineligible)
        return;
    if (gMultiPlayerFlag && !(READ_WORD(READ_PTR(gobj, 20), 0) & 0x00820000))
        return;
    {
        register int32_t initialFlags __asm__("$2") = READ_H(READ_PTR(gobj, 20), 0);
        register int32_t alternateByte __asm__("$3") = (uint8_t)alternate;
        BIND2(initialFlags, alternateByte);
        if (alternateByte)
            goto facing;
        if (initialFlags >= 0) {
            register uintptr_t flags __asm__("$5") = READ_WORD(gobj, 16);
            register int32_t tag __asm__("$2") = flags & 3;
            register int32_t bit __asm__("$4") = 9;
            register int32_t wordIndex __asm__("$2");
            register unsigned mask __asm__("$3");
            if (tag) {
                __asm__ ("" : "=r"(tag) : "0"(tag));
                bit = tag * 8 + 9;
                flags &= ~3u;
            }
            wordIndex = bit >> 5;
            bit &= 31;
            __asm__ ("" : "=r"(wordIndex), "=r"(bit) : "0"(wordIndex), "1"(bit));
            mask = 1;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            if (!(((const uint32_t *)flags)[wordIndex] & (mask << bit)))
                goto disable;
        }
        if (READ_PTR(gobj, 32)[1352] != 0) {
            traits = READ_PTR(gobj, 20);
            if (READ_H(traits, 0) < 0 || !(READ_WORD(traits, 0) & 0x00080000))
                goto facing;
        } else {
            goto facing;
        }
    }
disable:
    requestAim((SfAddress)(uintptr_t)gobj, 0, 0, 0, 0, 0, 7);
    return;
facing:
    {
        register uintptr_t flags __asm__("$4") = READ_WORD(gobj, 16);
        register uint32_t tag __asm__("$5") = flags & 3;
        register uintptr_t base __asm__("$6");
        register int32_t bit __asm__("$3") = 8;
        register unsigned mask __asm__("$7");
        register int32_t word __asm__("$2");
        BIND2(flags, tag);
        base = flags;
        if (tag) {
            register uintptr_t tagMask __asm__("$2");
            word = tag * 8;
            BIND1(word);
            bit = word + 8;
            BIND1(bit);
            tagMask = ~3u;
            BIND1(tagMask);
            base = flags & tagMask;
            BIND1(base);
        }
        word = bit >> 5;
        bit &= 31;
        __asm__ ("" : "=r"(word), "=r"(bit) : "0"(word), "1"(bit));
        mask = 1;
        __asm__ ("" : "=r"(mask) : "0"(mask));
        if (!(((const uint32_t *)base)[word] & (mask << bit)))
            return;
        bit = 9;
        if (tag) {
            register uintptr_t tagMask __asm__("$2");
            word = tag * 8;
            BIND1(word);
            bit = word + 9;
            BIND1(bit);
            tagMask = ~3u;
            BIND1(tagMask);
            flags &= tagMask;
            BIND1(flags);
        }
        word = bit >> 5;
        bit &= 31;
        __asm__ ("" : "=r"(word), "=r"(bit) : "0"(word), "1"(bit));
        if (((const uint32_t *)flags)[word] & (mask << bit))
            return;
    }
    if (IS_LOCAL()) {
        register uint8_t *state __asm__("$4") = READ_PTR(gobj, 32);
        register uint32_t view __asm__("$3");
        BIND1(state);
        view = READ_WORD(READ_PTR(state, 220), 472);
        BIND1(view);
        if (view >= 2) {
            register uint32_t limit __asm__("$2");
            __asm__ volatile ("addiu %0,$0,2" : "=r"(limit));
            if (view != limit)
                goto remote_axis;
        }
        {
            register const uint16_t *matrix __asm__("$3") =
                (const uint16_t *)READ_PTR(READ_PTR(READ_PTR(state, 224), 0), 0);
            register int32_t entry __asm__("$2");
            register int32_t x __asm__("$6");
            register int32_t y __asm__("$4");
            register int32_t z __asm__("$5");
            register uint32_t *normal __asm__("$2");
            READ_CELL(x, 0);
            scratch.matrix[0] = x;
            READ_CELL(entry, 1);
            entry = -entry;
            BIND1(entry);
            scratch.matrix[1] = entry;
            READ_CELL(entry, 2);
            scratch.matrix[2] = entry;
            READ_CELL(y, 3);
            x = (uint32_t)x << 16;
            BIND1(x);
            y = -y;
            BIND1(y);
            scratch.matrix[3] = y;
            READ_CELL(entry, 4);
            x >>= 16;
            BIND1(x);
            scratch.matrix[4] = entry;
            READ_CELL(entry, 5);
            y = (uint32_t)y << 16;
            BIND1(y);
            entry = -entry;
            BIND1(entry);
            scratch.matrix[5] = entry;
            READ_CELL(z, 6);
            y >>= 16;
            BIND1(y);
            scratch.matrix[6] = z;
            READ_CELL(entry, 7);
            z = (uint32_t)z << 16;
            BIND1(z);
            entry = -entry;
            BIND1(entry);
            scratch.matrix[7] = entry;
            READ_CELL(entry, 8);
            z >>= 16;
            BIND1(z);
            scratch.normal[0] = x;
            scratch.normal[1] = y;
            scratch.normal[2] = z;
            scratch.matrix[8] = entry;
            if (y != 0) {
                normal = (uint32_t *)scratch.normal;
                BIND1(normal);
                scratch.normal[1] = 0;
                GTEMath_VectorNormal(normal, normal);
            }
            {
                register int32_t normalZ __asm__("$2") = scratch.normal[2];
                register int32_t normalX __asm__("$3") = scratch.normal[0];
                BIND2(normalZ, normalX);
                __asm__ volatile ("sw $0,%1\n\tsubu %0,$0,%0"
                                  : "=r"(normalZ), "=m"(scratch.axis[1]) : "0"(normalZ));
                scratch.axis[0] = normalZ;
                *(int32_t *)&scratch.axis[2] = normalX;
            }
            goto aim;
        }
    }
remote_axis:
    {
        register uint8_t *matrix __asm__("$3") = READ_PTR(READ_PTR(gobj, 8), 12);
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        register uint32_t *axis __asm__("$4");
        register int32_t x __asm__("$2") = READ_H(matrix, 4);
        BIND1(x);
        scratch.axis[0] = x;
        __asm__ volatile (".set\tnoreorder\n\tlh %0,10(%4)\n\tla %2,%5\n\t"
                          "sw %0,%3\n\tlh %1,16(%4)\n\tsubu %0,$0,%0\n\t.set\treorder"
                          : "=&r"(y), "=r"(z), "=&r"(axis), "=m"(scratch.axis[1])
                          : "r"(matrix), "m"(scratch.axis[0]));
        BIND1(y);
        scratch.axis[1] = y;
        *(int32_t *)&scratch.axis[2] = z;
        if (y != 0) {
            scratch.axis[1] = 0;
            GTEMath_VectorNormal(axis, axis);
        }
    }
aim:
    {
        register int32_t dz __asm__("$2");
        register int32_t coord __asm__("$3");
        register SfAddress actor __asm__("$4");
        register int32_t priorY __asm__("$6");
        register SfAddress other __asm__("$6");
        register uint32_t mode __asm__("$7");
        register SfLosVector *point __asm__("$5");
        scratch.point.vx = EGSMathFIXMul(scratch.axis[0], 6400);
        scratch.point.vy = EGSMathFIXMul(scratch.axis[1], 6400);
        dz = EGSMathFIXMul(scratch.axis[2], 6400);
        BIND1(dz);
        __asm__ volatile (".set\tnoreorder\n\t"
                          "sw %7,%0\n\tlw %3,12(%8)\n\tlw %4,%1\n\tlw %3,0(%3)\n\t"
                          "la %5,%1\n\taddu %3,%3,%4\n\tsw %3,%1\n\t"
                          "lw %3,12(%8)\n\tlw %6,%2\n\tlw %3,4(%3)\n\t"
                          "addu %4,%8,$0\n\taddu %3,%3,%6\n\tsw %3,%2\n\t"
                          ".set\treorder"
                          : "=m"(scratch.point.vz), "=m"(scratch.point.vx), "=m"(scratch.point.vy),
                            "=&r"(coord), "=&r"(actor), "=&r"(point), "=&r"(priorY)
                          : "r"(dz), "r"(gobj)
                          : "memory");
        __asm__ volatile (".set\tnoreorder\n\t"
                          "lw %0,12(%3)\n\taddu %1,$0,$0\n\tlw %0,8(%0)\n\t"
                          "addu %2,$0,$0\n\taddu %0,%0,%4\n\t.set\treorder"
                          : "=&r"(coord), "=r"(mode), "=r"(other)
                          : "r"(actor), "r"(dz));
        scratch.point.vz = coord;
        requestAim(actor, point, other, mode, 1, 0, 7);
    }
#undef READ_CELL
#undef BIND2
#undef BIND1
#undef IS_LOCAL
#undef READ_H
#undef READ_WORD
#undef READ_PTR
}

void TargetSetCAS(int16_t id, int action)
{
    typedef struct { int16_t id; int16_t pad; uint32_t time; } TargetTimer;
    extern TargetTimer mTargetTimerList[8];
    extern uint32_t gExeTick;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    int free = -1;
    uint8_t found = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (mTargetTimerList[i].id == id) {
            if (action == 43) {
                mTargetTimerList[i].time = gExeTick;
            } else if (action == 44) {
                mTargetTimerList[i].id = -1;
            } else if (action == 45) {
                if (gExeTick - mTargetTimerList[i].time > 60) {
                    CASRequestAction_l(id, 44);
                }
            }
            found = 1;
            break;
        }
        if (mTargetTimerList[i].id == -1) {
            free = i;
        }
    }
    if (found) {
        return;
    }
    if (free != -1 && action == 43) {
        mTargetTimerList[free].id = id;
        mTargetTimerList[free].time = gExeTick;
    }
    if (action == 45) {
        if (id == *(int16_t *)(*(uint8_t **)gPlayerInfo + 2)) {
            return;
        }
        if (gMultiPlayerFlag && id == *(int16_t *)(*(uint8_t **)(gPlayerInfo + 1372) + 2)) {
            return;
        }
        CASRequestAction_l(id, 44);
    }
}

/* TargetAcquire: Acquires or cycles the player target according to the request mode, keeping the current target while it stays valid and calling FindTarget otherwise. */
void TargetAcquire(uint8_t *obj, int32_t mode)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gWeaponInfo[][36];
    extern int16_t FindTarget(uint8_t *obj);
    extern int16_t TargetAcquireNext(uint8_t *obj);
    extern uint8_t func_8004C394(uint8_t *obj, int32_t idx, uint8_t flag);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void iTargetCameraUpdate(uint8_t *obj);
    extern void NPCChangingTarget(int32_t id, int32_t target, int32_t old);
    extern void func_8004B9FC(int32_t id);
#define SF_TA_BIT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
#define SF_TA_NOAIM(g) ({ \
        int32_t weapon_; \
        int32_t skip_; \
        if ((g) == gPlayerInfo || (g) == sf_gPlayer2Info) \
            weapon_ = *(int32_t *)(*(uint8_t **)((g) + 32) + 204); \
        else \
            weapon_ = *(uint16_t *)(gameObjectsInfo + *(int16_t *)((g) + 2) * 76 + 36) & 0x3F; \
        skip_ = 0; \
        if (weapon_ == 0 || (uint32_t)(weapon_ - 19) < 2 || gWeaponInfo[weapon_][12] == 0 || (uint32_t)(weapon_ - 22) < 2) \
            skip_ = 1; \
        skip_; \
    })
    int16_t *tgt = *(int16_t **)(obj + 20);
    int32_t old = *tgt;
    uint8_t locked;

    if (obj[38] == 2) {
        *tgt = FindTarget(obj);
    } else {
        locked = (*(uint8_t **)(obj + 32))[1352];
        if (mode == 0 || (old < 0 && mode != 2)) {
            if (locked && old >= 0) {
                if (!func_8004C394(obj, old, 0))
                    *tgt = -1;
            } else {
                *tgt = FindTarget(obj);
            }
        } else if (mode == 1) {
            *tgt = TargetAcquireNext(obj);
            *(uint32_t *)tgt |= 0x80000;
        } else if (mode == 2) {
            *tgt = -1;
            (*(uint8_t **)(obj + 32))[1352] = 0;
        }
        if (gMultiPlayerFlag
            && ((SF_TA_BIT(*(void **)(obj + 16), 25)
                 && !((*(uint8_t **)(obj + 32))[1352] && **(int16_t **)(obj + 20) >= 0 && (**(uint32_t **)(obj + 20) & 0x800000))
                 && (*(int32_t *)(*(uint8_t **)(obj + 32) + 16) & 7) == 4)
                || SF_TA_NOAIM(obj))) {
            CASRequestAction(*(int16_t *)(obj + 2), 44);
        } else if (SF_TA_NOAIM(obj)) {
            CASRequestAction(*(int16_t *)(obj + 2), 45);
        } else if (!SF_TA_BIT(*(void **)(obj + 16), 25)) {
            if (**(int16_t **)(obj + 20) >= 0 && func_8004C394(obj, *tgt, 0)) {
                if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 32) + 224) + 308) == 17) {
                    CASRequestAction(*(int16_t *)(obj + 2), 44);
                    *tgt = -1;
                    (*(uint8_t **)(obj + 32))[1352] = 0;
                } else if (!gMultiPlayerFlag || (**(uint32_t **)(obj + 20) & 0x20000)) {
                    CASRequestAction(*(int16_t *)(obj + 2), 43);
                } else {
                    CASRequestAction(*(int16_t *)(obj + 2), 45);
                }
            } else {
                *tgt = -1;
                if (mode != 2)
                    CASRequestAction(*(int16_t *)(obj + 2), 45);
            }
        }
        if (obj == gPlayerInfo || obj == sf_gPlayer2Info)
            iTargetCameraUpdate(obj);
    }
    if (*tgt != old) {
        ResetProbTimers(tgt);
        if (obj != gPlayerInfo && obj != sf_gPlayer2Info) {
            NPCChangingTarget(*(int16_t *)(obj + 2), *tgt, old);
        } else if (*tgt >= 0) {
            int16_t *other = *(int16_t **)(((uint8_t **)gGobjArray)[*tgt] + 20);
            if (*(int16_t *)(obj + 2) == *other) {
                *(uint32_t *)tgt = (*(uint32_t *)tgt & ~0x20000) | (*(uint32_t *)other & 0x20000);
                func_8004B9FC(*(int16_t *)(obj + 2));
            }
        }
    }
}

/* TargetShoot (SF2 0x8004DDE0, 2808 bytes; SYPHON.MAP name, called by iPlayerShoot and other shot handlers): resolves a
 * non-sniper shot. Requests the shot recoil, reads the weapon (player weapon slot or the object's info table), takes the
 * shooter's and target's frames, runs TargetViewConeCheck for cone weapons, damages a blocking object (ref) and returns
 * when it is a window; with no target or no line of sight damages the victim by fuzzy distance (near/far damage, 1022
 * maps to -2) or leaves a bullet hole / terrain hit and counts a miss; otherwise rolls the hit chance (value against
 * rand), handles the misses (victim restore, nearby impact point, scatter, distance damage) and returns the hit value,
 * counting the player's shot streak. Fresh C written from the US retail code.
 * FORCED MATCH (marked FORCED below and listed in forced_match): an empty asm in the near-damage remap helper of the
 * first distance site; at the second distance site the iPlayerShoot recipe ($2 register hint on r, (int16_t) casts on
 * the damage loads, an explicit int16 temporary and an empty asm use of d, so d stays in v1); a second extern alias of
 * playerWeaponActionPending for the last streak update (the two updates are identical and jump2 would cross-jump them).
 * Natural-looking constructs a reviewer may judge: every zero return except the state-15 one written 'goto done' (this
 * keeps the state-15 'return 0' as the only v0 = 0 return block, which retail's other returns jump to), the near arm's
 * 'goto unhurt' into the far arm's -2 block and the far test written '!='. int16_t weapon is plain C.
 * Dropping the alias leaves 9 differing lines, dropping the $2 hint 8; no hint-free variant was built. */

/* TargetShoot: non-sniper shot resolution */
typedef struct SfTsVec { int32_t x, y, z, pad; } SfTsVec; static inline int32_t TsWeapon(uint8_t *g) { extern uint8_t *gPlayerInfo; extern uint8_t *sfTsP2 __asm__("sf_gPlayer2Info"); extern uint8_t *gameObjectsInfo; int32_t w; if (g == gPlayerInfo || g == sfTsP2) w = *(int32_t *)(*(uint8_t **)(g + 32) + 204); else w = *(uint16_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo + 36) & 0x3F; return w; } static inline int16_t TsR(int32_t d) { return d == 1022 ? -2 : d; } /* FORCED: empty asm before r = -2 keeps the near-damage 1022 arm of the first distance site from cross-jumping into the far arm (retail keeps it). */ static inline int32_t TsDmgA(int16_t d) { int32_t r; if (d == 1022) { __asm__(""); r = -2; } else r = d; return r; } static inline int32_t TsDmg(int16_t d) { int32_t r; if (d == 1022) r = -2; else r = d; return r; } int32_t TargetShoot(uint8_t *gobj, uint8_t canHit)
{
    typedef struct SfTsTarget {
        int16_t id;
        uint8_t pad_02[60];
        int16_t value;
        uint8_t pad_40[2];
        int16_t victim;
        int16_t ref;
        uint8_t pad_46[2];
        int16_t fx;
        uint8_t pad_4a[18];
        SfTsVec hit;
        uint8_t pad_6c[16];
        SfTsVec normal;
    } SfTsTarget;
    typedef struct SfTsFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTsFrame;
    typedef struct SfTsWeapon {
        uint8_t pad_00[12];
        uint32_t pad_bits : 27;
        uint32_t kind : 3;
        uint32_t pad_bits2 : 2;
        uint8_t pad_10[6];
        int16_t death_action;
        uint32_t accuracy : 6;
        uint32_t near_damage : 10;
        uint32_t far_damage : 10;
        uint32_t pad_bits3 : 6;
        uint8_t pad_1c[8];
    } SfTsWeapon;
    extern SfTsWeapon gWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sfTsP2 __asm__("sf_gPlayer2Info");
    extern uint8_t *gameObjectsInfo;
    extern uint8_t **sfTsGobjs __asm__("gGobjArray");
    extern uint8_t *gLevData2;
    extern int16_t gSysInfo;
    extern int32_t sfTsStreak __asm__("playerWeaponActionPending");
    /* FORCED: a second alias of playerWeaponActionPending keeps the two identical shot-streak updates from being cross-jumped into one (retail keeps both). */
    extern int32_t sfTsStreak2 __asm__("playerWeaponActionPending");
    extern void sfTsRecoil(uint8_t *gobj, int32_t mode) __asm__("AnimateGobjRequestShotRecoil");
    extern uint8_t sfTsCone(int16_t id, SfTsVec *me, SfTsVec *dir, int32_t range, int32_t angle, SfTsVec *at) __asm__("TargetViewConeCheck");
    extern void sfTsAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfTsDamage(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfTsDistance(SfTsVec *a, SfTsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfTsHole(int16_t id, SfTsVec *at, SfTsVec *normal, SfTsVec *dir, int16_t fx) __asm__("DamageTerrainWithBulletHole");
    extern void sfTsTerrain(int16_t id, SfTsVec *at, SfTsVec *normal, SfTsVec *dir, int16_t fx) __asm__("DamageTerrain");
    extern int32_t sfTsNoDamage(int16_t id) __asm__("NPCDoNoDamage");
    extern uint8_t sfTsNearby(uint8_t *gobj, SfTsVec *eye, SfTsVec *point, SfTsVec *normal) __asm__("iTargetGobjGetRandomNearbyPoint");
    extern int32_t rand(void);
    SfTsVec muzzle;
    SfTsVec me;
    SfTsVec tpos;
    SfTsVec dir;
    SfTsVec tdir;
    int32_t dist;
    uint8_t *t = 0;
    uint8_t visible = 1;
    SfTsTarget *target = *(SfTsTarget **)(gobj + 20);
    int32_t value = target->value;
    uint16_t fx;
    int16_t weapon;
    SfTsFrame *f;

    if (gobj == gPlayerInfo || gobj == sfTsP2)
        sfTsRecoil(gobj, 0);
    else
        sfTsRecoil(gobj, 1);
    fx = target->fx;
    if (target->fx == 0)
        fx = gLevData2[19];
    weapon = TsWeapon(gobj);
    f = *(SfTsFrame **)(*(uint8_t **)(gobj + 8) + 12);
    dir.x = f->m[0][2];
    dir.y = f->m[1][2];
    dir.z = f->m[2][2];
    dir.y = -dir.y;
    me = **(SfTsVec **)(gobj + 12);
    if ((*(SfTsTarget **)(gobj + 20))->id >= 0) {
        t = sfTsGobjs[(*(SfTsTarget **)(gobj + 20))->id];
        f = *(SfTsFrame **)(*(uint8_t **)(t + 8) + 12);
        tpos.x = f->t[0];
        tpos.y = f->t[1];
        tpos.z = f->t[2];
        tpos.y = -tpos.y;
        f = *(SfTsFrame **)(*(uint8_t **)(t + 8) + 12);
        tdir.x = f->m[0][2];
        tdir.y = f->m[1][2];
        tdir.z = f->m[2][2];
        tdir.y = -tdir.y;
        if (gWeaponInfo[weapon].kind == 2)
            visible = sfTsCone(*(int16_t *)(gobj + 2), &me, &dir, 32000, 2048, &tpos);
    } else {
        sfTsAction(*(int16_t *)(gobj + 2), 43);
    }
    if (target->ref >= 0) {
        sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->ref, TsR(gWeaponInfo[weapon].far_damage), 2194);
        if (sfTsGobjs[target->ref][38] == 15) {
          done:
            return 0;
        }
    }
    if ((*(SfTsTarget **)(gobj + 20))->id < 0 || !visible) {
        int32_t dmg;
        int32_t victim;

        f = *(SfTsFrame **)(*(uint8_t **)(gobj + 8) + 12);
        muzzle.x = f->t[0];
        muzzle.y = f->t[1];
        muzzle.z = f->t[2];
        muzzle.y = -muzzle.y;
        sfTsDistance(&muzzle, &target->hit, &dist);
        { int32_t w = weapon;
        if (dist < 961)
            dmg = TsDmgA(gWeaponInfo[w].near_damage);
        else
            dmg = TsDmg(gWeaponInfo[w].far_damage); }
        victim = target->victim;
        if (victim >= 0) {
            if (victim == *(int16_t *)(gPlayerInfo + 2))
                goto done;
            if (gMultiPlayerFlag && victim == *(int16_t *)(sfTsP2 + 2))
                goto done;
            sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), victim, dmg, gWeaponInfo[weapon].death_action);
            goto done;
        }
        if (weapon != 21 && weapon != 28)
            sfTsHole(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
        else
            sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
        if (gobj == gPlayerInfo || gobj == sfTsP2) {
            sfTsStreak = sfTsStreak > 0 ? -1 : sfTsStreak - 1;
            goto done;
        }
        goto done;
    }
    if (gobj[38] == 2) {
        if (value >= 120 && !sfTsNoDamage(*(int16_t *)(gobj + 2)))
            return value;
        value = 0;
    } else if (value >= 100 || weapon == 21 || weapon == 28) {
        return 100;
    }
    if (!canHit || value <= 0 || value < rand() % 100) {
        if (gobj[38] == 2) {
            uint8_t *vic = 0;

            if (target->victim >= 0)
                vic = sfTsGobjs[(*(SfTsTarget **)(gobj + 20))->victim];
            if (vic != 0 && !((uint32_t)(vic[38] - 1) < 2) && *(int16_t *)(*(uint8_t **)(vic + 24) + 8) > 0) {
                int32_t saved = target->id;

                target->id = -1;
                sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->victim, TsR(gWeaponInfo[weapon].far_damage), gWeaponInfo[weapon].death_action);
                target->id = saved;
                goto done;
            }
            if ((**(int32_t **)(gobj + 20) & 0x20000) && (target->id == *(int16_t *)(gPlayerInfo + 2) || (gMultiPlayerFlag && target->id == *(int16_t *)(sfTsP2 + 2)))) {
                SfTsVec n;

                if (sfTsNearby(t, &me, &me, &n) != 1)
                    goto done;
                if (gSysInfo == 9 && weapon == 21) {
                    me = tpos;
                    fx = 25;
                    me.y -= 96;
                }
                sfTsHole(*(int16_t *)(gobj + 2), &me, &n, &n, (int16_t)fx);
                goto done;
            }
            if (vic == 0)
                sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &target->normal, (int16_t)fx);
            goto done;
        }
        if (**(int32_t **)(gobj + 20) & 0x20000) {
            SfTsVec v;

            v.x = me.x - target->hit.x;
            v.y = me.y - target->hit.y;
            v.z = me.z - target->hit.z;
            target->hit.x += (v.x >> 4) + (rand() & 0xFF) - 127;
            target->hit.y += (v.y >> 4) + (rand() & 0xFF) - 127;
            target->hit.z += (v.z >> 4) + (rand() & 0xFF) - 127;
            sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &v, (int16_t)fx);
        } else if (target->victim >= 0) {
            if (target->victim != *(int16_t *)(gPlayerInfo + 2) && !(gMultiPlayerFlag && target->victim == *(int16_t *)(sfTsP2 + 2))) {
                f = *(SfTsFrame **)(*(uint8_t **)(gobj + 8) + 12);
                muzzle.x = f->t[0];
                muzzle.y = f->t[1];
                muzzle.z = f->t[2];
                muzzle.y = -muzzle.y;
                sfTsDistance(&muzzle, &target->hit, &dist);
                /* FORCED: $2 hint on r, (int16_t) casts on the damage loads, the ext temporary and the empty asm use of d keep d out of the a3 preference of dmg (iPlayerShoot recipe). */
                { int32_t w = weapon; int32_t d, dmg, ext; register int32_t r __asm__("$2");
                if (dist < 961) { d = (int16_t)gWeaponInfo[w].near_damage; if (d == 1022) goto unhurt; dmg = d; }
                else { d = (int16_t)gWeaponInfo[w].far_damage; if (d != 1022) r = d; else { unhurt: r = -2; } dmg = r; }
                ext = (int16_t)dmg; __asm__ volatile ("" : : "r"(d));
                sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->victim, ext, gWeaponInfo[weapon].death_action);
                }
            }
        } else {
            sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &target->normal, (int16_t)fx);
        }
        sfTsStreak2 = sfTsStreak2 > 0 ? -1 : sfTsStreak2 - 1;
        goto done;
    }
    sfTsStreak = sfTsStreak < 0 ? 1 : sfTsStreak + 1;
    return value;
}

/* Claude MAIN matcher round 24: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iTargetGobjGetRandomNearbyPoint: counts the gobj's face-node list (+0x08 -> +0x28, next at +4), starts at a random node and, when a reference position is given, walks the ring (wrapping to the head) until it finds an active face (tagged pointer +0x0C: untagged, flag byte at -1 for quads (count 4) or -12 otherwise without bit 0x40, and a nonzero word at -4) whose first vertex is not in front of the position along the face normal; otherwise the start node is used. On success writes a random point inside the face (vertex 0 plus each further vertex offset scaled by rand() & 0xFFF, y negated) and the face normal (y negated); returns the found flag. Fresh C */
int32_t iTargetGobjGetRandomNearbyPoint(uint8_t *gobj, int32_t *pos, int32_t *out, int32_t *normal)
{
    typedef struct { int32_t x, y, z, pad; } SfRnVec;
    typedef struct { uint8_t pad_0[4]; uint8_t *tag; int16_t *normal; uint8_t pad_c[8]; int32_t count; int16_t *verts[1]; } SfRnFace;
    typedef struct SfRnNode { uint8_t pad_0[4]; struct SfRnNode *next; SfRnFace face; } SfRnNode;
    SfRnVec r;
    SfRnVec d;
    SfRnNode *p;
    SfRnNode *best;
    SfRnFace *f;
    int32_t i;
    int32_t k;
    int32_t s;
    uint8_t found;

    i = 0;
    for (p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40); p != 0; p = p->next)
        i++;
    if (i == 0)
        return 0;
    k = rand() % i;
    p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40);
    for (i = 0; i < k; p = p->next)
        i++;
    best = p;
    if (pos != 0) {
        found = 0;
        do {
            uint8_t *t = p->face.tag;
            int32_t active;

            SfRnFace *ff = &p->face;
            if (((uint32_t)t & 3) != 0 || (*(ff->count == 4 ? t - 1 : t - 12) & 0x40))
                active = 0;
            else
                active = *(uint32_t *)(t - 4) & 0x7fffffff;
            if (active) {
                int16_t *v = ff->verts[0];
                int16_t *nm = ff->normal;

                d.x = v[0] - pos[0];
                d.y = -v[1] - pos[1];
                d.z = v[2] - pos[2];
                if (nm[0] * d.x - nm[1] * d.y + nm[2] * d.z <= 0) {
                    found = 1;
                    best = p;
                }
            }
            p = p->next;
            if (p == 0)
                p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40);
        } while (!found && p != 0 && p != best);
    } else {
        found = 1;
    }
    if (found == 1) {
        out[0] = best->face.verts[0][0];
        out[1] = best->face.verts[0][1];
        out[2] = best->face.verts[0][2];
        f = &best->face;
        for (i = 1; i < f->count; i++) {
            r.x = f->verts[i][0] - out[0];
            r.y = f->verts[i][1] - out[1];
            r.z = f->verts[i][2] - out[2];
            s = rand() & 0xfff;
            r.x = EGSMathFIXMul(r.x, s);
            r.y = EGSMathFIXMul(r.y, s);
            r.z = EGSMathFIXMul(r.z, s);
            out[0] += r.x;
            out[1] += r.y;
            out[2] += r.z;
        }
        out[1] = -out[1];
        normal[0] = f->normal[0];
        normal[1] = -f->normal[1];
        normal[2] = f->normal[2];
    }
    return found;
}

/* TargetViewConeCheck: SYPHON.MAP name. Returns 1 when target lies inside the yaw cone (fov) of dir seen from eye and
 * within range, 2 for a wider close-range lock (players with weapon class 1 or within 640 units, inside 90 degrees),
 * 0 otherwise; a player holding a class-2 (scoped) weapon outside free-look also needs the pitch inside the cone.
 * Ported from SF3 main-a's match (SF2 weapon index at mode +204, weapon class in gWeaponInfo +12, free-look +1352). */
int TargetViewConeCheck(int id, int32_t *eye, int32_t *dir, int range, int fov, int32_t *target)
{
    typedef struct { int32_t vx, vy, vz, pad; } TvcVec4;
    
    typedef struct {
        int32_t dirYaw;
        int32_t targetYaw;
        int32_t yawDiff;
        int32_t dirPitch;
        int32_t targetPitch;
        int32_t pitchDiff;
    } TvcConeAngles;
    typedef struct { uint8_t pad[12]; uint32_t lo : 27; uint32_t type : 3; uint32_t hi : 2; uint8_t pad2[20]; } WeaponInfo36;
    extern WeaponInfo36 gWeaponInfo[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int ratan2(int y, int x);
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(TvcVec4 *v, int32_t *angle);
    int32_t dist[2];
    TvcVec4 d;
    TvcConeAngles a;
    int result = 0;
    uint8_t visible = 1;
    uint8_t *gobj;
    uint8_t *mi;
    int adiff;

    EGSGeometry_GetFuzzyDistancePoint2Point(eye, target, dist);
    if (dist[0] < range) {
        gobj = (uint8_t *)gGobjArray[id];
        *(int32_t *)((uint8_t *)&a + 0) = ratan2(dir[0], dir[2]);
        d.vx = ((TvcVec4 *)target)->vx - ((TvcVec4 *)eye)->vx;
        d.vy = ((TvcVec4 *)target)->vy - ((TvcVec4 *)eye)->vy;
        d.vz = ((TvcVec4 *)target)->vz - ((TvcVec4 *)eye)->vz;
        a.targetYaw = ratan2(d.vx, d.vz);
        a.yawDiff = (a.targetYaw - a.dirYaw) & 0xFFF;
        if (a.yawDiff > 2048)
            a.yawDiff -= 4096;
        if ((gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0])
            || (mi = *(uint8_t **)(gobj + 32), gWeaponInfo[*(int32_t *)(mi + 204)].type == 2 && mi[1352] == 0)) {
            {
                EGSGeometryINT_VectorGetAngleFromXZPlane((TvcVec4 *)dir, &a.dirPitch);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&d, &a.targetPitch);
                {
                    int32_t dp = a.dirPitch;
                    int32_t tp = a.targetPitch;
                    a.pitchDiff = (tp - dp) & 0xFFF;
                }
                if (a.pitchDiff > 2048)
                    a.pitchDiff -= 4096;
                if ((a.pitchDiff < 0 ? -a.pitchDiff : a.pitchDiff) > (fov >> 1))
                    visible = 0;
            }
        }
        adiff = __builtin_abs(a.yawDiff);
        if (adiff <= (fov >> 1)) {
            result = 1;
        } else if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0]) {
            if (gWeaponInfo[*(int32_t *)(*(uint8_t **)(gobj + 32) + 204)].type == 1 || dist[0] <= 640) {
                if (adiff <= 1024)
                    result = 2;
            }
        }
    }
    if (!visible)
        result = 0;
    return result;
}
