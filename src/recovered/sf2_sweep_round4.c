#include "sf/recovered.h"

/* Bulk-sweep round 4: ranked near misses refined into exact MAIN C. */

/* Called through the EGSDisplayHASetCurrentFrame alias in EGSDisplayHAStart3.
 * Looks up the gobj's HA animation, then walks its frame records until it
 * finds the requested frame code; returns 0x2D with no animation, 0x2E at the
 * 0xFC end marker. */
int32_t EGSDisplayHASetCurrentFrame(uint8_t *gobj, int32_t type, int32_t id) {
    uint8_t *ha;
    uint8_t *hdr;
    uint8_t *s;
    int32_t code;
    uint32_t bits;
    uint32_t hi;
    int32_t i;
    uint8_t c;

    ha = EGSDisplayGetHA(gobj, type);
    hdr = *(uint8_t **)(*(uint8_t **)(gobj + 0x10) + 0x20);
    if (ha == 0) {
        return 0x2D;
    }
    s = *(uint8_t **)(ha + 0xC);
    for (;;) {
        if ((s[0] >> 4) != 0xF) {
            return 0;
        }
        code = s[1];
        if (code == id) {
            *(uint8_t **)(ha + 0x10) = s;
            *(int32_t *)(ha + 0x14) = code;
            return 0;
        }
        if (code == 0xFC) {
            return 0x2E;
        }
        s += 2;
        hi = s[0];
        bits = s[1] | (hi << 8);
        s += 2;
        for (i = 0; i < *(int32_t *)(hdr + 4); i++, bits >>= 1) {
            c = *s;
            if (bits & 1) {
                if (!(c & 0x80)) {
                    s += 2;
                } else if (c & 0x40) {
                    s += 4;
                } else if (!(c & 0x20)) {
                    s += 3;
                } else {
                    s += 6;
                }
                if (code == 1 || i == 0) {
                    s += 3;
                }
            }
        }
    }
}

/* Periodic callback registered by EGSFileStreamPlay. Once CdSync reports the
 * seek is complete it retries the CdControl seek and CdRead2 up to ten times,
 * reporting error 0x25 and pausing the stream if every try fails. */
void checkStreamReadyCallback(void) {
    extern uint8_t gPlaySoundOnlyFlag;
    extern int32_t gCheckStreamReadyCallbackID;
    extern int32_t D_8011EE58;
    extern void EGSDeviceCounterUnsetPeriodicCallback(int32_t);
    extern int32_t CdRead2(int32_t);
    extern void checkEndOfStreamCallback(void);
    int32_t r = 0;
    int32_t i = 0;
    uint8_t result[8];

    CdSync(1, result);
    if (result[0] == 2) {
        if (gCheckStreamReadyCallbackID != 0) {
            EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
        }
        gCheckStreamReadyCallbackID = 0;
        while (r == 0) {
            if (++i > 10) {
                break;
            }
            r = CdControl(2, (const SfCdLocation *)(gStreamFilePointer + 0xC), 0);
            if (r == 1) {
                r = CdRead2(gPlaySoundOnlyFlag == 1 ? 0xC0 : 0x1C0);
            }
        }
        if (r == 0) {
            fileCallErrorCallback(0x25);
            EGSFileStreamPause(1);
        } else if (gPlaySoundOnlyFlag == 1 && D_8011EE58 == 0) {
            EGSDeviceCounterSetPeriodicCallback((SfAddress)checkEndOfStreamCallback, 3, (SfAddress *)&D_8011EE58);
        }
    }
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

/* Called by MovementUpdateBeforeDisplay. Animates every gobj on the movement
 * list and finishes a climb-down once its orientation exceeds 0x400. */
void iMovementUpdateLoop1_0(void) {
    extern uint8_t *mMovementList;
    extern void iPlayerClimbDownResetOrientationCallback(uint8_t *);
    uint8_t *n;
    uint8_t *o;
    uint8_t *next;
    uint8_t *h;
    int32_t a;

    n = mMovementList;
    while (n != 0) {
        o = *(uint8_t **)(n + 0xC);
        next = *(uint8_t **)(o + 0x18C);
        EGSDisplayRequestAnimateHMD(*(SfDisplayHmdRequestView **)(n + 8));
        *(int32_t *)(o + 0x104) &= ~0x800;
        h = *(uint8_t **)(o + 0x158);
        if (h != 0 && (*(int32_t *)(h + 0x40) & 0x10)) {
            a = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(n + 8) + 0x24) + 0x72);
            if ((a < 0 ? -a : a) > 0x400) {
                iPlayerClimbDownResetOrientationCallback(n);
                *(int32_t *)(h + 0x40) &= ~0x10;
            }
        }
        n = next;
    }
}

/* Ends at NPCProcessLos, as NPCDoShootingSchedule does in the January 17
 * prototype map. Steps through the five-entry shooting schedule and asks the
 * first eligible NPC to take a shot through func_80083DA8. */
void NPCDoShootingSchedule(void) {
    typedef struct { uint16_t lo : 5; uint16_t hi : 11; } Cnt5_;
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    typedef struct { int32_t a; int32_t b; } Pair_;
    extern uint8_t D_8011F844;
    extern int16_t aimID;
    extern int32_t D_801348DC[];
    extern int16_t taser_a[] __asm__("gTaserGobjID");
    extern uint8_t d6cc_a[] __asm__("D_8011F6CC");
    extern uint8_t radio_a[] __asm__("gPlayerRadioFlag");
    extern uint8_t multi_a[] __asm__("gMultiPlayerFlag");
    extern uint8_t *p1_a[] __asm__("gPlayerInfo");
    extern uint8_t *p2_a[] __asm__("sf_gPlayer2Info");
    extern uint32_t tick_a[] __asm__("gExeTick");
    extern uint8_t **gobjs_a[] __asm__("gGobjArray");
    extern uint8_t *info_a[] __asm__("gameObjectsInfo");
    extern void func_80083DA8(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    int32_t i;
    int32_t id;
    uint8_t *g;
    uint8_t *c;
    uint8_t *p;
    int32_t k;
    int16_t h;
    uint8_t *q;
    int32_t n;
    Pair_ s;

    for (i = 4; i != -1; i--) {
        if (++D_8011F844 >= 5) {
            D_8011F844 = 0;
        }
        id = D_801348DC[D_8011F844];
        if (id < 0) {
            continue;
        }
        g = gobjs_a[0][id];
        c = *(uint8_t **)(g + 0x1C);
        if ((**(int16_t **)(g + 0x14) >= 0 || (*(int32_t *)c & 0x01000000) || *(int16_t *)(g + 2) == taser_a[0])
            && !(*(int32_t *)(c + 0xC) & 0x2000)
            && (*(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F)
            && (*(int32_t *)(c + 0xC) & 0xF) != 1) {
            s = *(Pair_ *)c;
            if ((*(int32_t *)c & 0x800)
                && (*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 0x40000)
                && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x30) == 0
                && *(uint8_t *)(*(uint8_t **)(g + 0x10) + 0xC) != 0xC
                && (p = *(uint8_t **)(g + 0x14), *(int16_t *)(p + 0x3E) > 0 || *(int16_t *)(p + 0x42) >= 0
                    || (k = *(int32_t *)(*(uint8_t **)(g + 0x1C) + 0xC) & 0xF) == 3 || (k == 2 && (*(int32_t *)p & 0x20000))
                    || (**(int32_t **)(g + 0x1C) & 0x01000000) || tick_a[0] - *(uint32_t *)(p + 0xDC) < 0x28)) {
                if (((Cnt5_ *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26))->lo > 0
                    && (!(s.a & 0x400) || id == aimID)) {
                    q = *(uint8_t **)(g + 0x14);
                    h = *(int16_t *)q;
                    if (h < 0 || h == *(int16_t *)(q + 0x40)) {
                        if ((d6cc_a[0] == 0 && radio_a[0] == 0)
                            || (h != *(int16_t *)(p1_a[0] + 2) && (multi_a[0] == 0 || h != *(int16_t *)(p2_a[0] + 2)))
                            || (*(int32_t *)(c + 0xC) & 0xF) == 3) {
                            func_80083DA8(g, *(int16_t *)(c + 0xE));
                        }
                    }
                }
            } else if (OBJ_FLAG(g, 8) && !(*(int32_t *)(c + 4) & 2)) {
                CASRequestAction(*(int16_t *)(g + 2), 0x2D);
            }
            return;
        }
        if (OBJ_FLAG(g, 8)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x2D);
        }
    }
#undef OBJ_FLAG
}

/* Finds or allocates the gobj's slot in the seven-entry mAnimateAimListInfo
 * table and returns its index, or -1 when the table is full. */
int32_t iAnimateGobjAddToAimList(int32_t id, uint8_t *val) {
    typedef struct Slot_ {
        uint8_t f0;
        uint8_t active;
        uint8_t pad2[2];
        int32_t id;
        uint8_t state;
        uint8_t pad9[3];
        int32_t fC;
        uint8_t f10;
        uint8_t pad11[0x17];
        int32_t f28;
        uint8_t pad2C[0x18];
        uint8_t f44;
        uint8_t pad45[3];
        int32_t f48;
        uint8_t f4C;
        uint8_t pad4D[3];
        int32_t f50;
        uint8_t pad54[0x10];
    } Slot_;
    extern Slot_ mAnimateAimListInfo[7];
    int32_t i;
    uint8_t c;

    if (id != 0) {
        for (i = 0; i < 7; i++) {
            if (id == mAnimateAimListInfo[i].id && mAnimateAimListInfo[i].active) {
                if (mAnimateAimListInfo[i].state == 1) {
                    if (*val == 0) {
                        mAnimateAimListInfo[i].state = *val;
                        mAnimateAimListInfo[i].f48 = 0;
                        mAnimateAimListInfo[i].f50 = 0;
                    }
                } else {
                    *val = mAnimateAimListInfo[i].state;
                }
                return i;
            }
        }
        for (i = 0; i < 7; i++) {
            if (!mAnimateAimListInfo[i].active) {
                break;
            }
        }
        if (i < 7) {
            mAnimateAimListInfo[i].active = 1;
            mAnimateAimListInfo[i].id = id;
            c = *val;
            mAnimateAimListInfo[i].fC = 0;
            mAnimateAimListInfo[i].f10 = 1;
            mAnimateAimListInfo[i].f28 = 0;
            mAnimateAimListInfo[i].f44 = 0;
            mAnimateAimListInfo[i].f48 = 0;
            mAnimateAimListInfo[i].f4C = 0;
            mAnimateAimListInfo[i].f50 = 0;
            mAnimateAimListInfo[i].state = c;
            return i;
        }
    }
    return -1;
}
