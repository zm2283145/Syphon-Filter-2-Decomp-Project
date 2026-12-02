#include "sf/recovered.h"

void iSaveReallyComplete(void)
{
    extern int32_t mContinueToNextLevel;
    extern int32_t mStartLevel;
    extern int32_t mTitleMode;
    extern int32_t titleLevelStartState;
    extern uint8_t *mData;
    extern void iSetSelection(int, int, int, int, int);
    extern void iTitlePushMode(int);
    extern void iTitlePopMode(void);
    extern void iKillCursor(int);

    if (mContinueToNextLevel) {
        mStartLevel = sf2_level_index[0];
        iSetSelection(0, 0, 0, 0, 0);
        titleLevelStartState = 0;
        iTitlePushMode(11);
    } else {
        *(int32_t *)(mData + 0x9A7C) = 6;
        if (mTitleMode != 8)
            iTitlePopMode();
        iKillCursor(0);
        iKillCursor(1);
    }
}
