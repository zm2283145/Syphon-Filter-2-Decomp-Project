#include "sf/recovered.h"

/* sf_func_8002B4C4: overlay/file loader. Tries the load hog first, then retries the CD file up to
 * six times, reading into the destination or the texture-cache staging area by load kind. */
int32_t sf_func_8002B4C4(char *path, SfAddress *dest, uint8_t kind) {
    extern SfHog *gLoadHogFile;
    extern int SysLoadFromLoadHog(char *, SfAddress *, unsigned char);
    extern uint8_t _SN_OVL_title_org[];
    extern char D_80109094[];
    extern uint8_t tcOv[] __asm__("tcOverlay");
    char name[56];
    SfAddress file;
    int32_t size;
    uint32_t nread;
    int32_t tries;
    int32_t got;
    int32_t limit;
    int32_t t;

    DrawSync(0);
    tries = 0;
    if (gLoadHogFile != 0) {
        got = SysLoadFromLoadHog(path, dest, 0);
        if (got != 0) {
            if (kind == 4) {
                EGSMemRegisterVariableOverlayEnd((SfAddress)sf2_change_overlay_destination);
            }
            return got;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    sprintf(name, D_80109094, path);
    if (EGSFileOpen(name, &file) != 0) {
        goto retry;
    }
    EGSFileGetBufferSize((const uint8_t *)file, (uint32_t *)&size);
    if (EGSFileRead((SfFileSlot *)file, (kind == 0 || kind == 4) ? (void *)dest : (void *)sf2_texture_cache_base, size, &nread) != 0) {
        EGSFileClose(&file);
        goto retry;
    }
    if (kind == 4) {
        EGSMemRegisterVariableOverlayEnd((SfAddress)sf2_change_overlay_destination);
    } else if (kind == 1) {
        size = (size + 3) & ~3;
        t = size;
        limit = sf2_change_overlay_destination - _SN_OVL_title_org;
        if (limit < t) {
            t = limit;
        }
        size = t;
        EGSMiscMemcpy(dest, sf2_texture_cache_base, (uint32_t)t >> 2);
        EGSMemRegisterVariableOverlayEnd((SfAddress)(_SN_OVL_title_org + size));
        tcOv[0] = 0;
    }
    EGSFileClose(&file);
    return size;
}

void sf_func_8002DA38(int16_t obj, int32_t xa, uint8_t secondary) {
    extern int32_t *gObjectives;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint32_t D_8011F580;
    extern uint8_t *players[] __asm__("gPlayerInfo");
    extern uint8_t failed[] __asm__("gMissionFailed");
    extern uint8_t failedW[] __asm__("gMissionFailed");
    extern uint32_t tick[] __asm__("gExeTick");
    extern void iLevelMissionFailedFade(void);
    extern void SysStopXA(void);
    extern void PlayerFailMission(void);
    extern void SysPlayXA(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void StringObjectiveMsg(int32_t *, int32_t, int32_t, int32_t);
    extern int32_t LevelMissionCenterMsg(int32_t, int32_t, int32_t);
    extern void SysExeTickQueueTimer(void (*)(void), int32_t, int32_t);
    int32_t msg;
    int32_t i;
    int32_t mask;

    msg = 0;
    if (*(int16_t *)(*(uint8_t **)(players[0] + 0x18) + 8) <= 0) {
        return;
    }
    if (secondary == 0) {
        if (gObjectives != 0) {
            {
                int32_t b = gObjectives[7];
                int32_t m = 1 << obj;
                if (b & m) {
                    return;
                }
                gObjectives[7] = b | m;
            }
        }
        for (i = 0; i < gObjectives[0]; i++) {
            if (gObjectives[10 + i] == obj) {
                if (gObjectives != 0 && (mask = 1 << i, 1) && (gObjectives[3] & mask) && !(gObjectives[1] & mask)) {
                    gObjectives[2] |= mask;
                }
            }
        }
    } else if (gObjectives != 0) {
        {
            int32_t b = gObjectives[2];
            int32_t m = 1 << obj;
            if (b & m) {
                return;
            }
            gObjectives[2] = b | m;
        }
    }
    if (failed[0] == 0) {
        failedW[0] = 1;
    }
    if (mMissionFailedMsgFlag == 0) {
        mMissionFailedMsgFlag = 1;
    }
    if (xa != -1) {
        if (SysSoundIsXAPlaying() & 0xFF) {
            SysStopXA();
        }
        if (xa == -2) {
            PlayerFailMission();
        } else {
            SysPlayXA(xa, 0, 1, 0, 0x50);
        }
    }
    StringObjectiveMsg(&msg, obj, secondary, 0);
    if (tick[0] > D_8011F580) {
        LevelMissionCenterMsg(msg, 0x3C, 0);
        D_8011F580 = tick[0] + LevelMissionCenterMsg(secondary ? gObjectives[0x26 + obj] : gObjectives[0x38 + obj], 0x3C, 0) + 0x10;
        SetNextTickAllowMsgLongText(D_8011F580);
    }
    SysExeTickQueueTimer(iLevelMissionFailedFade, 0x3C, 0);
}

void sf_func_8003A478(uint8_t *gobj) {
    extern uint32_t gLevelIsGabe[];
    extern int16_t gSysInfo[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t mpFlag[] __asm__("gMultiPlayerFlag");
    extern void CASRequestAction(int32_t, int32_t);
    extern char D_8011F0CC[8];
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    if (mpFlag[0]) {
        char *name = *(char **)(*(uint8_t **)(gobj + 0x20) + 0x52C);
        if ((*(int32_t *)(name + 8) & 0x1000) && strcmp(name, D_8011F0CC)) {
            CASRequestAction(*(int16_t *)(gobj + 2), 0x5A);
            return;
        }
        if (mpFlag[0]) {
            return;
        }
    }
    if (!BFT(gLevelIsGabe, gSysInfo[0])) {
        CASRequestAction(*(int16_t *)(gPlayerInfo[0] + 2), 0x5A);
    }
}

void sf_func_8003B85C(int16_t idx, int32_t unused1, int32_t unused2, uint8_t right) {
    typedef struct {
        int32_t w[4];
    } SfFootPos;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int16_t gSysInfo[];
    extern uint8_t AirbasexLeafActive;
    extern int16_t D_8011F6B0;
    extern uint8_t D_8011F828;
    extern uint8_t *gLevData2;
    extern uint8_t D_8012B094[];
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysSoundGetSongVolPan(int32_t, int32_t, uint8_t *, int16_t *, int16_t *);
    extern void SysSoundPlaySongVolPan(int32_t, int32_t, int32_t, int32_t);
    extern void EGSDisplayRegisterFootprint(int32_t, uint8_t *, SfFootPos *);
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    uint8_t *g;
    void *face;
    int32_t cls;
    int32_t song;
    uint8_t fx;
    int16_t vol;
    int16_t pan;
    int32_t tex;

    g = (uint8_t *)gGobjArray[idx];
    fx = 0;
    if (!(*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 2)) {
        return;
    }
    if (g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) {
        face = CollisionGobjGetFaceBelow(g);
        if (face) {
            uint8_t *bits;
            cls = CollisionAnimFaceGetTextureClass(face);
            bits = *(uint8_t **)(g + 0x10);
            if (!BFT(bits, 0x14)) {
                if (!AirbasexLeafActive) {
                    if (!BFT(bits, 0x24)) {
                        song = D_8012B094[cls] + (right != 0);
                    } else {
                        song = right ? 0x2B : 0x2A;
                    }
                } else {
                    song = right ? 0x1B : 0x1A;
                }
                SysPlaySong(0, song, g, 0);
                if ((cls == 3 || cls == 0x13) && gSysInfo[0] == 8) {
                    fx = 1;
                }
            }
            if (!fx && D_8011F6B0 != -1 && (cls == 0x12 || D_8011F828 == 1)) {
                SysPostMessage(0x18, 4, right, D_8011F6B0, 0, 0, 0, 0);
            }
        } else if (D_8011F6B0 != -1 && D_8011F828 == 1) {
            SysPostMessage(0x18, 4, right, D_8011F6B0, 0, 0, 0, 0);
        }
    } else {
        uint8_t *bits = *(uint8_t **)(g + 0x10);
        if (!BFT(bits, 0x14)) {
        int32_t s2 = D_8012B094[gLevData2[0x13]] + (right != 0);
        if (BFT(bits, 2)) {
            SysSoundGetSongVolPan(0, s2, g, &vol, &pan);
            vol >>= 1;
            SysSoundPlaySongVolPan(0, s2, vol, pan);
        } else {
            SysPlaySong(0, s2, g, 0);
        }
        }
    }
    if (fx || D_8011F828 == 2) {
        SfFootPos pos;
        tex = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 8) + 0x18) + (right ? 0x1C : 4));
        { uint8_t *spr = SpriteFootFxTextureGet(right == 0);
        pos = *(SfFootPos *)(*(uint8_t **)(*(uint8_t **)(g + 0xC) + 0x158) + 0x88);
        EGSDisplayRegisterFootprint(tex, spr, &pos); }
    }
}

void sf_func_80041920(uint8_t *gobj) {
    extern void iParachuteIncreasePlayerCollisionRadiusWhileAttached(uint8_t *);
    extern void iParachuteRevertPlayerCollisionRadiusAfterDetached(uint8_t *);
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    uint8_t *g = gobj;

    if (BFT(*(uint8_t **)(gobj + 0x10), 0x22)) {
        iParachuteIncreasePlayerCollisionRadiusWhileAttached(gobj);
        EGSDisplayQueueInterrupt((SfAddress)sf_func_80041920, 1, (uint32_t)gobj);
    } else {
        iParachuteRevertPlayerCollisionRadiusAfterDetached(g);
    }
}

void sf_func_8006BA44(int16_t idx) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    uint8_t *g;
    uint8_t *p;
    uint8_t *q;
    int32_t a;
    int32_t b;

    g = (uint8_t *)gGobjArray[idx];
    if (g == 0) {
        return;
    }
    p = *(uint8_t **)(g + 0xC);
    if (p == 0) {
        return;
    }
    q = *(uint8_t **)(p + 0x158);
    if (q == 0) {
        return;
    }
    a = *(int32_t *)(q + 0x3C);
    b = *(int32_t *)(q + 0x38);
    if ((a == 7 || a == 8) && (b == 6 || b == 9 || b == 10)) {
        if (BFT(*(uint8_t **)(g + 0x10), 0x14)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x39);
        } else if (g != gPlayerInfo[0] && g != sf_gPlayer2Info[0]) {
            CASRequestAction(*(int16_t *)(g + 2), 6);
        } else {
            CASRequestAction(*(int16_t *)(g + 2), b);
        }
        if (*(int32_t *)(*(uint8_t **)(g + 0x10) + 8) & 0x30) {
            CASRequestAction(*(int16_t *)(g + 2), b);
            CASRequestAction(*(int16_t *)(g + 2), 6);
            CASRequestAction(*(int16_t *)(g + 2), 0x64);
        }
    } else if ((a == 6 || a == 9 || a == 10) && (b == 7 || b == 8)) {
        if (BFT(*(uint8_t **)(g + 0x10), 0x14)) {
            if (((g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) && !(uint8_t)JoystickGobjIsInRetreat(g)) ||
                (g != gPlayerInfo[0] && g != sf_gPlayer2Info[0])) {
                CASRequestAction(*(int16_t *)(g + 2), 0x3A);
            }
        } else {
            CASRequestAction(*(int16_t *)(g + 2), b);
        }
        if (*(int32_t *)(*(uint8_t **)(g + 0x10) + 8) & 0x30) {
            CASRequestAction(*(int16_t *)(g + 2), b);
            CASRequestAction(*(int16_t *)(g + 2), 8);
            CASRequestAction(*(int16_t *)(g + 2), 0x64);
        }
    } else if ((b == 6 || b == 9 || b == 10) && g != gPlayerInfo[0] && g != sf_gPlayer2Info[0]) {
        CASRequestAction(*(int16_t *)(g + 2), 6);
    } else {
        CASRequestAction(*(int16_t *)(g + 2), b);
    }
}

int32_t sf_func_800BEF78(uint8_t *gobj) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int16_t gSysInfo[];
    extern int32_t D_8012A640[];
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    int32_t r = 4;

    if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0]) {
        if (BFT(*(uint8_t **)(gobj + 0x10), 0x1E)) {
            if ((gSysInfo[0] == 10 || gSysInfo[0] == 11) || (*gSysInfo == 12 || *gSysInfo == 13)) {
                r = 2;
            } else if (gSysInfo[0] == 14 || gSysInfo[0] == 15) {
                r = 1;
            } else if (gSysInfo[0] == 1 && !D_8012A640[0]) {
                r = 3;
            } else if (gSysInfo[0] == 0x15 || gSysInfo[0] == 0x16) {
                r = 5;
            } else if ((gSysInfo[0] == 1 && D_8012A640[0]) || gSysInfo[0] == 4) {
                r = 0;
            } else {
                r = 5;
            }
        }
    } else if (BFT(*(uint8_t **)(gobj + 0x10), 0x1E)) {
        r = 5;
    }
    return r;
}
