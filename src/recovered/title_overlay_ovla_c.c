#include "sf/recovered.h"

/* TITLE.OVL routines recovered by agent ovl-a; names from SYPHON.MAP unless marked AUTHORED. */
void iTitlePopMode(void)
{
    typedef struct { int16_t item; int16_t mode; } SfTitleModeStackEntry;
    extern int32_t mTitleMode;
    extern int32_t mTitleModeStackDepth;
    extern int32_t mCurItem;
    extern SfTitleModeStackEntry mTitleModeStack[];
    extern void iOperationFlush(void);
    extern void iTitleSetMode(int32_t mode);
    if (mTitleModeStackDepth >= 2) {
        if (mTitleMode != 1 && mTitleMode != 5 && mTitleMode != 7) {
            iOperationFlush();
        }
        mTitleModeStackDepth--;
        while (mTitleModeStack[mTitleModeStackDepth].mode == 5) {
            mTitleModeStackDepth--;
        }
        iTitleSetMode(mTitleModeStack[mTitleModeStackDepth].mode);
        mCurItem = mTitleModeStack[mTitleModeStackDepth].item;
    }
}

void iSetupMpOptions(void)
{
    extern uint8_t *mData;
    extern uint8_t gMpGameInfo;
    extern SfAddress mStrings;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    extern int32_t sprintf(char *destination, const char *format, ...);
    int32_t window = TextAddWindow(-72, -60, 144, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    (&gMpGameInfo)[141] = SysSoundGetMasterVolume(0);
    (&gMpGameInfo)[142] = SysSoundGetMasterVolume(1);
    (&gMpGameInfo)[143] = SysSoundGetMasterVolume(2);
    sprintf((char *)mMpSfxString, (char *)(uintptr_t)(&mStrings)[54], 100);
    sprintf((char *)mMpMusicString, (char *)(uintptr_t)(&mStrings)[55], 100);
    sprintf((char *)mMpVoiceString, (char *)(uintptr_t)(&mStrings)[56], 100);
}
