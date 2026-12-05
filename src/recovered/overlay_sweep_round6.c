#include "sf/recovered.h"

uint32_t sf_func_801425F0(void) {
    extern uint32_t *gObjectives;
    uint32_t shown;

    shown = gObjectives[4];
    shown &= ~(gObjectives[1] | gObjectives[2]);
    return shown;
}

void sf_func_80145268(void) {
    struct MenuSpr { uint8_t d[0x28]; int32_t active; };
    struct MenuPq { int32_t active; uint8_t d[0x1C]; uint8_t poly2[0x20]; };
    struct MenuBlk {
        uint8_t p0[0x5F68];
        uint8_t polyA[0x18];
        uint8_t polyB[0x1CF9C - 0x5F80];
        struct MenuSpr spr[2];
        uint8_t p1[0x1D2B4 - 0x1CFF4];
        int32_t polyC[8];
        int32_t polyD[8];
        struct MenuPq pq[9];
    };
    extern int32_t D_8014B1D8[];
    extern struct MenuBlk *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC44;
    extern uint8_t D_80142178[];
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iSetTargetRect(int32_t, int32_t, int32_t, int32_t);
    extern void PlasmaInitPalette(int32_t, void *);
    struct MenuBlk *base;
    SfAddress cam;
    int32_t i;
    uint32_t j;

    base = MenuGlobal_80114920;
    cam = gTextCamera;
    if (!(MenuGlobal_8014AC44 & 0x80)) {
        StreamSynchronous();
    }
    for (i = 0; i < 2; i++) {
        if (base->spr[i].active != 0) {
            EGSDisplayDeleteSprite((uint8_t *)cam, (uint8_t *)&base->spr[i]);
        }
    }
    if (base->polyC[0] != 0) {
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyC);
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyD);
        EGSDisplayDeletePoly(cam, base->polyA);
        EGSDisplayDeletePoly(cam, base->polyB);
    }
    for (i = 0; i < 9; i++) {
        if (*(int32_t *)((uint8_t *)base + i * 0x40 + 0x1D2F4) != 0) {
            uint8_t *p = (uint8_t *)base + 0x1D2F4 + i * 0x40;
            EGSDisplayDeletePoly(cam, p);
            EGSDisplayDeletePoly(cam, p + 0x20);
        }
    }
    for (j = 0; j < 6; j++) {
        TextSetStringIntensity(D_8014B1D8[j], 0x6E, 0x82, 0xC8);
    }
    iSetTargetRect(0, 0, 0, 0);
    PlasmaInitPalette(4, D_80142178);
}

void sf_func_8014F5EC(void) {
    extern uint8_t D_80157370;
    extern uint8_t mNumSyphonFiles;
    extern int16_t D_80157372;
    extern uint8_t mSettingsExist;
    extern uint32_t D_80157378;
    extern uint8_t *mData;
    extern char D_8014BF80[];
    extern char titleCardGameFileTemplate[];
    extern char titleCardFileTemplate[];
    extern struct { char name[0xC]; char title[0xC]; int32_t size; uint8_t pad[0xC]; } D_80157118[];
    extern char *strstr(const char *, const char *);
    extern int32_t MemCardGetDirentry(int32_t, char *, void *, uint32_t *, int32_t, int32_t);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iCardCheckError(int32_t);
#define BFS(ptr, idx) ({ \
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
        bits_[word_] |= mask_; \
    })
    uint32_t i;
    int32_t n;

    D_80157370 = 0;
    mNumSyphonFiles = 0;
    D_80157372 = 0;
    mSettingsExist = 0;
    if (!iCardWaitForCompletion()) {
        return;
    }
    if (!iCardCheckError(MemCardGetDirentry(0, D_8014BF80, D_80157118, &D_80157378, 0, 0xF))) {
        return;
    }
    for (i = 0; i < D_80157378; i++) {
        if (strstr(D_80157118[i].name, titleCardGameFileTemplate) == D_80157118[i].name) {
            if (!strcmp(D_80157118[i].name, titleCardFileTemplate)) {
                mSettingsExist = 1;
            } else {
                strcpy(D_80157118[i].name, D_80157118[i].title);
                BFS(&D_80157372, i);
                mNumSyphonFiles++;
            }
        }
        n = (D_80157118[i].size + 0x1FFF) / 0x2000;
        D_80157118[i].size = n;
        D_80157370 += n;
    }
    *(int32_t *)(mData + 0x9A7C) = 0;
}

void sf_func_80153E24(void) {
    extern int32_t D_80158558;
    extern int32_t D_8015855C;
    extern int32_t D_80158560;
    extern int32_t D_80158564;
    extern int32_t mData;
    extern int32_t mNewMenu;
    extern uint32_t mTitleMode;
    extern void (*D_80156C0C[][8])(void);
    extern void InterfaceAnimate(int32_t);
    extern void TextUpdate(void);
    extern void func_8014CDB8(int32_t);
    extern void func_80153D30(void);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t);
    extern void func_80152EC0(int32_t);
    extern void func_801538C4(uint32_t);
    extern void func_800C26D4(int32_t);
    extern void func_8014F7D4(void);
    extern uint32_t D_8014BD18[];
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
    extern uint32_t sysTick __asm__("gSystemTick");
    uint32_t mode;

    mode = mTitleMode;
    InterfaceAnimate(0);
    TextUpdate();
    if (D_80158558 != 0 || D_8015855C != 0) {
        func_8014CDB8(0);
    }
    if (D_80158560 != 0 || D_80158564 != 0) {
        func_8014CDB8(1);
    }
    if (mode >= 0x10) {
        func_80153D30();
        return;
    }
    if (mode == 0xF) {
        if (sysTick < 0x28) {
            iTitleStart();
            iTitlePushMode(3);
            return;
        }
        if (gMultiPlayerFlag == 0) {
            TitleSaveScreen(0);
            return;
        }
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag != 0) {
            iTitlePushMode(8);
            iTitlePushMode(0xD);
        }
        return;
    }
    if (mNewMenu != 0) {
        func_80152EC0(mNewMenu);
    } else {
        if (D_80156C0C[mode][0] != 0) {
            D_80156C0C[mode][0]();
        }
        if (mode == mTitleMode) {
            func_801538C4(mode);
        }
        if (BFT(D_8014BD18, mode)) {
            func_800C26D4(mData + 0x19CB4);
        }
    }
    if (mTitleMode != 3 && mTitleMode < 0xF) {
        func_8014F7D4();
    }
}
