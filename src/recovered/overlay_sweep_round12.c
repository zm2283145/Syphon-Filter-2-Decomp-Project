#include "sf/recovered.h"

/* Bulk sweep round 12: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* menu_0645C: Counts the enabled cheat menu rows from gCheatInfo, adjusts the current item, sets the on/off item and dims the row on hard difficulty. */
void menu_0645C(void)
{
    typedef struct { int32_t **text; uint8_t item[8]; } MenuRow;
    extern int32_t gCheatInfo;
    extern uint8_t gDifficultyHard;
    extern int32_t mCurItem;
    extern int32_t D_8014AF1C;
    extern uint8_t menuEnabled_8011F694;
    extern uint8_t menuItems_8014B1F8[];
    extern MenuRow menuRows_8014B1F4[];
    uint8_t *item = menuItems_8014B1F8;
    int32_t n = 0;

    if (gCheatInfo & 1) {
        n = 1;
        if (mCurItem == 0x15)
            mCurItem = 0;
        item += 12;
    }
    if (gCheatInfo & 2) {
        if (mCurItem == 0x16)
            mCurItem = n;
        n++;
        item += 12;
    }
    if (gCheatInfo & 4) {
        n++;
        iMenuSetOnOffItem(item, menuEnabled_8011F694, 0);
    }
    if (gCheatInfo & 8)
        n++;
    if (gCheatInfo & 0x10)
        n++;
    if (gDifficultyHard)
        TextSetStringIntensity(*menuRows_8014B1F4[D_8014AF1C].text, 0xA0, 0x5A, 0x5A);
    D_8014AF1C = n;
    if (n == 0)
        iSetTargetRect(0, 0, 0, 0);
}

/* iLoadSettingsComplete: Applies loaded settings when the data and its check copy agree (option flags, split screen, volumes, stereo, cheats); otherwise counts a retry and re-requests the load. */
void iLoadSettingsComplete(void)
{
    typedef struct {
        uint8_t pad[4];
        uint8_t o0, o1, o2, o3;
        unsigned int o4 : 8, o5 : 8, mp0 : 1, mp1 : 1, split : 1, stereo : 1, pad2 : 4, vol0 : 8;
        uint8_t vol1, vol2, pad3[2];
        uint8_t copy[0x74];
        uint8_t cheat[4];
        uint8_t cheatCopy[4];
    } Data;
    typedef struct { unsigned int pad : 9, a : 1, b : 1, c : 1, rest : 20; } Opt;
    typedef struct { unsigned char m0 : 1, m1 : 1, rest : 6; } MpOpt;
    extern uint8_t gCheatInfo[];
    extern Data *mData;
    #define GOPT (*(Opt *)&gGameOptionFlags)
    #define GOPT2 (*(Opt *)&D_8012A504)
    #define MPOPT (*(MpOpt *)&mpOptionIndex_8012A544)
    extern int32_t gGameOptionFlags;
    extern int32_t D_8012A504;
    extern uint8_t mpOptionIndex_8012A544;
    extern int8_t gSplitVertical;
    Data *d = mData;
    uint8_t *cheat = d->cheat;

    if (bcmp(&d->o0, d->copy, 12) == 0 && bcmp(cheat, d->cheatCopy, 4) == 0) {
        GOPT.a = d->o0;
        GOPT.b = d->o1;
        GOPT.c = d->o2;
        GOPT2.a = d->o3;
        GOPT2.b = d->o4;
        GOPT2.c = d->o5;
        MPOPT.m0 = d->mp0;
        MPOPT.m1 = d->mp1;
        gSplitVertical = d->split;
        SysSoundSetMasterVolume(0, d->vol0);
        SysSoundSetMasterVolume(1, d->vol1);
        SysSoundSetMasterVolume(2, d->vol2);
        SysSoundSetStereoFlag(d->stereo);
        EGSMiscMemcpy(gCheatInfo, cheat, 1);
        return;
    }
    if (++*(int32_t *)((uint8_t *)mData + 0x9A80) < 10) {
        (*(void (**)(int32_t))((uint8_t *)mData + 0x9A8C))(1);
    }
    #undef GOPT
    #undef GOPT2
    #undef MPOPT
}

/* iExecuteNewGame: Starts a new game from the title menu: clears save data, drains pending memory-card operations, then either asks about overwriting/creating save data or starts the first level; item 1 switches to multiplayer. */
void iExecuteNewGame(void)
{
    extern int32_t mCurItem;
    extern int32_t mStartLevel;
    extern uint8_t *mData;
    extern uint8_t D_80157370;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern uint8_t gDifficultyHard;
    extern SfAddress mStrings;
    extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void TitleScreenDone(void);
    extern void SaveClearData(void);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iOperationPop(void);
    extern void iCardDo(int32_t);
    extern void iTitlePushMode(int32_t);
    extern void iQuery(void *, int32_t, int32_t, void *);
    extern void iStartFirstLevel(int32_t);
    extern void func_8014C0F0(void);
    auto inline int32_t pending(void)
    {
        uint8_t *state = mData;
        int16_t *current = (int16_t *)(state + 0x9A50);
        return *current < *(int16_t *)(state + 0x9A52);
    }
    int32_t cur = mCurItem;
    int32_t n;
    void *msg;

    SysPlaySong(5, 1, 0, 0);
    TitleScreenDone();
    TextSpriteInitialize(mData + 0x8098, 410);
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
    switch (cur) {
    case 0:
        SaveClearData();
        gMultiPlayerFlag = 0;
        mStartLevel = 0;
        if (gDifficultyHard)
            SysPlaySong(5, 6, 0, 0);
        while (pending()) {
            iCardWaitForCompletion();
            iCardDo(iOperationPop());
        }
        iCardWaitForCompletion();
        n = 2;
        if (!mSettingsExist)
            n = 3;
        if (*(int32_t *)(mData + 0x9A7C) == 0 && 15 - n < D_80157370) {
            if (!mNumSyphonFiles) {
                if (mSettingsExist)
                    msg = (void *)(uintptr_t)(&mStrings)[99];
                else
                    msg = (void *)(uintptr_t)(&mStrings)[98];
            } else
                msg = (void *)(uintptr_t)(&mStrings)[100];
            iTitlePushMode(5);
            iQuery(msg, 2, 1, iStartFirstLevel);
        } else {
            iStartFirstLevel(1);
        }
        break;
    case 1:
        gDifficultyHard = 0;
        func_8014C0F0();
        iTitlePushMode(8);
        gMultiPlayerFlag = 1;
        break;
    }
}
