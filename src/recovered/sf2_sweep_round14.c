#include "sf/recovered.h"

/* Bulk sweep round 14: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iSndXACB: XA sound callback: tracks XA play position, stops and flushes finished or stalled streams and posts the end message, otherwise updates volume and pan from the source object; handles the resume (-6) state and queued XA playback, re-queueing itself through EGSDisplayQueueInterrupt. */
void iSndXACB(void) {
    extern uint32_t D_8011F914;
    extern uint32_t D_8011F91C;
    extern uint8_t mSndCallbackInfo[];
    extern int16_t sf_main_half_80134d24[];
    extern uint8_t D_80134D3C[];
    extern void iSndXACB();
    extern void snd_StopXA(void);
    extern void snd_ContinueXA(void);
    extern void snd_SetXAVolPan(int32_t vol, int32_t pan);
    extern void iSndCalcVolPan(int32_t a, int32_t b, uint8_t *gobj, int32_t d, int16_t *vol, int16_t *pan);
    extern void iScriptEvent(int32_t ev);
    extern void SysPlayXA(int32_t id, uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern uint8_t gTerrainStreamPauseFar[] __asm__("gTerrainStreamPause+0");
    uint8_t *s = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;
    uint32_t pos;
    uint8_t *gobj;

    if (*(int32_t *)s == -1 && sf_main_half_80134d24[0] != -1) {
        pos = snd_GetXAPos();
        if (pos != D_8011F91C) {
            D_8011F914 = 0;
            D_8011F91C = pos;
        } else {
            D_8011F914++;
        }
        if (snd_PlayingXA() == 0 || D_8011F914 >= 0x3D) {
            if (snd_PlayingXA() != 0 && D_8011F914 >= 0x3D) {
                snd_StopXA();
            }
            if (*(int16_t *)(s + 4) != -1 && *(int16_t *)(s + 6) != -1) {
                SysPostMessage(*(int16_t *)(s + 4) & 0xFF, 4, 0xFFFF, *(int16_t *)(s + 6), 0, 0, 0, 0);
            }
            /* retail passes the event id; SysFlushXA ignores it (old K&R call) */
            ((void (*)(int32_t))SysFlushXA)(*(int16_t *)(s + 8));
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(s + 8) | 0x50000, 0, 0, 0);
            *(int16_t *)(s + 4) = -1;
            *(int16_t *)(s + 6) = -1;
            *(int16_t *)(s + 8) = -1;
            s[0xC] = 0xFF;
            s[0xD] = 0x50;
        } else {
            if (*(int16_t *)(s + 6) != -1 && *(int16_t *)(s + 8) != -1) {
                iSndCalcVolPan(4, -1, (uint8_t *)(*gGobjArrayFar)[*(int16_t *)(s + 6)], 0, &vol, &pan);
                snd_SetXAVolPan(vol, pan);
                if (vol < 0x14) {
                    iScriptEvent(*(int16_t *)(s + 8));
                }
            }
            *(int32_t *)s = -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
        }
    }
    if (*(int32_t *)s == -6) {
        gTerrainStreamPauseFar[0] = 1;
        snd_ContinueXA();
        *(int32_t *)s = -1;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
    if (*(int32_t *)D_80134D3C == -2) {
        gobj = 0;
        if (*(int16_t *)(D_80134D3C + 6) != -1) {
            gobj = (uint8_t *)(*gGobjArrayFar)[*(int16_t *)(D_80134D3C + 6)];
        }
        SysPlayXA(*(int16_t *)(D_80134D3C + 8), gobj, 1, 0, 0x50);
    }
}

/* sf_func_8003D1CC: Player/NPC weapon message handler: cancels a taser pause, re-opens the weapon menu on message 0x34 when the sniper/menu flags allow, and on message 0x26 cleans up, replaces the weapon and requests the matching CAS holster actions by weapon class. */
void sf_func_8003D1CC(int16_t id, int32_t msg) {
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t particleTaserState;
    extern uint8_t D_8012F630[];
    extern void iPlayerOpenWeaponMenuCheck();
    extern void SniperSetMode(uint8_t *gobj, int32_t mode);
    extern void PlayerCleanupBeforeNastiness(uint8_t *gobj);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CASRequestAction(int16_t id, int32_t action);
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
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t kind;
    int32_t ok;
    int32_t mode;

    if (*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC) == 0x12 &&
        (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) && particleTaserState != 0) {
        sf2_pause_object_mode((SfAddress)gobj, 0);
    }
    if (msg != 0x26) {
        if (msg == 0x34) {
            uint32_t flags = *(uint32_t *)(gobj + 0x10);
            if (!BIT_ARRAY_TEST(flags, 24) || !BIT_ARRAY_TEST(flags, 9)) {
                if (BIT_ARRAY_TEST(*(uint32_t *)(gobj + 0x10), 9)) {
                    SniperSetMode(gobj, 0);
                }
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 8) = 0;
                EGSDisplayQueueInterrupt((SfAddress)iPlayerOpenWeaponMenuCheck, 1, (uint32_t)gobj);
            }
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            PlayerCleanupBeforeNastiness(gobj);
        }
        WeaponReplace(gobj);
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        ok = 0;
        if (kind == 0 || kind == 0x13 || kind == 0x14 || D_8012F630[kind * 0x24] == 0 || kind == 0x16 || kind == 0x17) {
            ok = 1;
        }
        if (ok) {
            CASRequestAction(id, 0x2C);
        }
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        mode = ({ uint32_t t_ = *(uint32_t *)(D_8012F630 + kind * 0x24); (t_ >> 27) & 7; });
        switch (mode) {
        case 0:
            CASRequestAction(id, 0x27);
            break;
        case 1:
        c1:
            CASRequestAction(id, 0x28);
            break;
        case 2:
            CASRequestAction(id, 0x29);
            break;
        case 4:
            goto c1;
        }
    }
}

/* sf_func_800A7BD4: Text window string ticker: walks a window's string list (or the persistent list), scrolls lines when earlier strings expire, deletes expired strings and removes empty windows, animates strings on/off, and returns the earliest pending deadline; then clamps the window scroll and runs or frees the window background. */
uint32_t sf_func_800A7BD4(SfTextWindowView *win) {
    extern void iTextAnimateStringOn(uint8_t *node);
    extern void func_800A8798(uint8_t *node);
    extern void iRunWindowBackground(SfTextWindowView *window);
    SfListNode *prev;
    uint8_t *s;
    uint16_t *p;
    uint8_t *g;
    int32_t i;
    /* register hints: retail keeps the list cursor in s4 and the scroll total in s5 */
    register int32_t scroll __asm__("$21");
    register SfListNode *node __asm__("$20");
    int32_t step;
    int32_t dt;
    int32_t n;
    int32_t h;
    uint32_t result;
    uint32_t count;
    uint32_t dl;
    uint32_t tick;
    auto inline int32_t duration(uint8_t *t, uint32_t c);
    auto inline int32_t duration(uint8_t *t, uint32_t c) { return (int32_t)(c << 12) / *(uint16_t *)(t + 0x16) + 8; }

    result = -1;
    if (win != 0) {
        node = (SfListNode *)win->strings;
    } else {
        node = (SfListNode *)mPersistentText;
    }
    scroll = 0;
    if (node != 0) {
        do {
            s = (uint8_t *)node->value;
            if (s[0x14] & 0x10) {
                if (*(uint32_t *)(s + 8) < 0xFFFFFFFF) {
                    *(uint32_t *)(s + 8) += 1;
                }
                goto next;
            }
            if (win != 0 && scroll != 0) {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    g = *(uint8_t **)s;
                    i = 0;
                    if (i < *(uint16_t *)(s + 0xC)) {
                        p = (uint16_t *)(g + 0xA);
                        do {
                        if (!(win->flags & 0x20)) {
                            *p -= scroll;
                        } else {
                            *p += scroll;
                        }
                            i++;
                            p += 8;
                        } while (i < *(uint16_t *)(s + 0xC));
                    }
                }
                s = (uint8_t *)node->value;
            }
            step = 8;
            dl = *(uint32_t *)(s + 8);
            tick = gSystemTick[0];
            if (tick >= dl) {
                dt = tick - dl;
                if (win != 0 && (win->flags & 0x10)) {
                    step = 6;
                }
                h = s[0x13];
                if (step >= 9) {
                    n = step / 9 + 1;
                    if (8 - step / n < dt) {
                        scroll += n * h;
                    }
                } else if (8 - step < dt) {
                    scroll += h;
                }
                if (dt >= 8) {
                    iTextDeleteString((SfTextStringView *)s);
                    prev = node;
                    node = (SfListNode *)node->next;
                    if (win != 0) {
                        win->unknown_07 -= step * h;
                        EGSListRemove(&win->strings, prev);
                        if (win->strings == 0 && win->background == 0) {
                            iTextRemoveWindow(win);
                        }
                    } else {
                        EGSListRemove(&mPersistentText, prev);
                    }
                    continue;
                }
                iTextAnimateStringOff(s);
                result = 0;
            } else {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    count = *(uint16_t *)(s + 0xC);
                    if (*(uint32_t *)(s + 4) + duration(s, count) >= gSystemTick[0]) {
                        iTextAnimateStringOn(s);
                        result = 0;
                    } else if ((*(uint32_t *)(s + 0x10) & 0xFFFFFF) !=
                               (*(uint32_t *)(*(uint8_t **)s + count * 16 - 0xC) & 0xFFFFFF)) {
                        func_800A8798(s);
                        result = 0;
                    } else if (*(uint32_t *)(s + 8) < result) {
                        result = *(uint32_t *)(s + 8);
                    }
                }
            }
        next:
            node = (SfListNode *)node->next;
        } while (node != 0);
    }
    if (win != 0) {
        if ((int8_t)(win->unknown_07 += scroll) < 0) {
            win->unknown_07 = 0;
        }
        if (win->strings == 0 && (int8_t)win->unknown_07 != 0) {
            win->unknown_07 = 0;
        }
        if (win->background != 0) {
            if (win->strings != 0 && (win->flags & 2)) {
                iRunWindowBackground(win);
                return result;
            }
            if (*(uint32_t *)win->background != 0) {
                EGSDisplayDeletePoly(gTextCamera, (uint8_t *)win->background);
            }
        }
    }
    return result;
}

/* sf_func_800836D8: NPC per-frame awareness update: copies the player and NPC positions, and for player-controlled objects refreshes the visibility distance. For live NPCs it gets path info and distance, acquires a target, tests target and player visibility (honouring invisibility flags), posts the first-sighting message, and boosts the threat timer for valid enemy targets. For dead NPCs it contacts the living, measures distance to the player, drops pickups and clears death-fall scream and XA state; then it bumps the target threat counter and ticks the level countdown. */
void sf_func_800836D8(int32_t id) {
    typedef struct { int32_t v[4]; } V4;
    typedef struct { uint8_t pad[0x24]; uint32_t flags; } Ai;
    typedef struct { uint32_t f0; uint32_t f4; Ai *ai; uint32_t fC; } Info;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern uint8_t *gPlayerInfoFar[] __asm__("gPlayerInfo+0");
    extern uint8_t *gPlayer2InfoFar[] __asm__("sf_gPlayer2Info+0");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo+0");
    extern uint16_t gSysInfoFar[] __asm__("gSysInfo+0");
    extern uint8_t *gLevData2Far[] __asm__("gLevData2+0");
    extern int32_t D_8011F634Far[] __asm__("D_8011F634+0");
    extern int32_t pcPos[];
    extern int32_t npcPos[];
    extern int32_t pathInfo;
    extern int32_t npcVisibilityDistance;
    extern uint8_t npcPCInvisibleFlag;
    extern uint8_t npcDeathfallScreamFlag;
    extern int8_t D_8011F880;
    extern uint8_t D_8011F89C;
    extern void func_80080AFC(void);
    extern void LevelGetPathInfo(int32_t id, int32_t *out, int32_t *path);
    extern void TargetAcquire(uint8_t *gobj, int32_t mode);
    extern int32_t func_8007B218(uint8_t *gobj, int32_t target);
    extern void func_8007E420(uint8_t *gobj);
    extern void NPCDeadContactTheLiving(uint8_t *gobj);
    extern void NPCDropPickupStuff(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void func_8004B9FC(int32_t id);
    extern void TargetSetThreatLevel(int32_t id);
    uint8_t *gobj;
    /* Register hints: retail keeps vis in s2 and info in s3; they emit no instructions. */
    register int32_t vis __asm__("$18");
    register Info *info __asm__("$19");
    Ai *ai;
    uint8_t *m;
    uint8_t *p;
    int32_t tgt;
    int32_t done;
    int32_t n;
    uint32_t flags;

    gobj = (uint8_t *)gGobjArrayFar[0][id];
    *(V4 *)pcPos = **(V4 **)(gPlayerInfoFar[0] + 0xC);
    done = 0;
    if (id == *(int16_t *)(gPlayerInfoFar[0] + 2) ||
        (gMultiPlayerFlagFar[0] != 0 && id == *(int16_t *)(gPlayer2InfoFar[0] + 2))) {
        npcVisibilityDistance = D_8011F634Far[0];
        func_80080AFC();
    } else {
        info = *(Info **)(gobj + 0x1C);
        *(V4 *)npcPos = **(V4 **)(gobj + 0xC);
        vis = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0) {
            int32_t pathOut;
            int32_t dist;

            LevelGetPathInfo(*(int16_t *)(gobj + 2), &pathOut, &pathInfo);
            EGSGeometry_GetFuzzyDistancePoint2Point(npcPos, pcPos, &dist);
            *(int16_t *)((uint8_t *)info + 0xE) = dist;
            TargetAcquire(gobj, 0);
            tgt = **(int16_t **)(gobj + 0x14);
            if (tgt >= 0 && (**(uint32_t **)(gobj + 0x14) & 0x20000) &&
                (uint32_t)(*((uint8_t *)gGobjArrayFar[0][tgt] + 0x26) - 1) < 2) {
                vis = func_8007B218(gobj, tgt);
            }
            if ((npcPCInvisibleFlag != 0 || (info->f4 & 0x1000000)) &&
                (tgt == *(int16_t *)(gPlayerInfoFar[0] + 2) ||
                 (gMultiPlayerFlagFar[0] != 0 && tgt == *(int16_t *)(gPlayer2InfoFar[0] + 2)))) {
                vis = 0;
            }
            flags = info->f4;
            info->f0 = (info->f0 & ~0x40) | ((vis & 1) << 6);
            if (!(flags & 0x1000)) {
                if (tgt != *(int16_t *)(gPlayerInfoFar[0] + 2) &&
                    (gMultiPlayerFlagFar[0] == 0 || tgt != *(int16_t *)(gPlayer2InfoFar[0] + 2))) {
                    if ((flags & 0x10000) || !(**(uint32_t **)(gobj + 0x14) & 0x100000) ||
                        (vis = func_8007B218(gobj, *(int16_t *)(gPlayerInfoFar[0] + 2)), npcPCInvisibleFlag != 0) ||
                        (info->f4 & 0x1000000)) {
                        vis = 0;
                    }
                }
                if (vis != 0) {
                    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xE0000, 0, 0, 0);
                    info->f4 |= 0x1000;
                }
            }
            func_8007E420(gobj);
            p = *(uint8_t **)(gobj + 0x14);
            if ((*(uint32_t *)p & 0x20000) && tgt >= 0 && tgt != *(int16_t *)(gPlayerInfoFar[0] + 2) &&
                (gMultiPlayerFlagFar[0] == 0 || tgt != *(int16_t *)(gPlayer2InfoFar[0] + 2)) &&
                gameObjectsInfoFar[0][tgt * 0x4C + 0x2A] != 0x18 &&
                *((uint8_t *)gGobjArrayFar[0][tgt] + 0x26) != 2) {
                *(uint16_t *)(p + 0x3E) = 200;
                done = 1;
            }
        } else {
            int32_t a[4];
            int32_t b[4];
            int32_t dist2;

            ai = (*(Info **)(gobj + 0x1C))->ai;
            NPCDeadContactTheLiving(gobj);
            m = *(uint8_t **)(gPlayerInfoFar[0] + 0xC);
            b[0] = *(int16_t *)(m + 0x108);
            b[1] = *(int16_t *)(m + 0x10A);
            b[2] = *(int16_t *)(m + 0x10C);
            m = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
            a[0] = *(int32_t *)(m + 0x14);
            a[1] = *(int32_t *)(m + 0x18);
            a[2] = *(int32_t *)(m + 0x1C);
            a[1] = -a[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &dist2);
            *(int16_t *)((uint8_t *)info + 0xE) = dist2;
            if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x40080) == 0x40000) {
                if (dist2 < 0xA0) {
                    NPCDropPickupStuff(*(int16_t *)(gobj + 2));
                }
                if (((info->fC & 0x2000) || !(ai->flags & 0x1F0000)) &&
                    !(ai->flags & 0x400000)) {
                    NPCDropPickupStuff(*(int16_t *)(gobj + 2));
                }
                if (gSysInfoFar[0] != 5 && gSysInfoFar[0] != 6) {
                    if ((int32_t)info->f4 < 0 &&
                        (!(info->f0 & 2) || (ai->flags & 0x400000))) {
                        SysStopGobjXA(*(int16_t *)(gobj + 2));
                        npcDeathfallScreamFlag = 0;
                        info->f4 &= 0x7FFFFFFF;
                    }
                    if (ai->flags & 0x400000) {
                        D_8011F880 = 1;
                        ai->flags &= 0xFFE0FFFF;
                    }
                }
                if (ai->flags & 0x400000) {
                    ai->flags &= 0xFFBFFFFF;
                }
            }
        }
    }
    if (done == 0) {
        tgt = **(int16_t **)(gobj + 0x14);
        func_8004B9FC(id);
        if (tgt >= 0 && *(uint8_t **)(gobj + 0x1C) != 0) {
            n = (*(uint32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) >> 6) & 3;
            if (n > 0) {
                uint8_t *q = *(uint8_t **)(gobj + 0x14);

                if (*(uint32_t *)q & 0x20000) {
                    auto inline int32_t base(uint8_t *r) { return *(uint16_t *)(r + 0x3E) + 0x38; }
                    *(uint16_t *)(q + 0x3E) = base(q) + ((n - 1) << 5);
                }
            }
        }
    }
    TargetSetThreatLevel(id);
    if (gLevData2Far[0][0x2C] != 0 && D_8011F89C != 0) {
        D_8011F89C -= 1;
    }
}
