#include "sf/recovered.h"

void iUpdateCheckCD(void)
{
    extern int32_t mStartLevel;
    extern int8_t gCurrentDisc;
    extern int32_t mContinueToNextLevel;
    extern int32_t mTitleMode;
    extern void iTitleStop(void);
    extern void SwapExec(void);
    int disc = 0;

    if (mStartLevel >= 8 && mStartLevel != 21)
        disc = mStartLevel < 23;
    if (gCurrentDisc == disc) {
        iTitleStop();
        if (mContinueToNextLevel)
            mTitleMode = 18;
        else
            mTitleMode = 16;
    } else {
        InterfaceSetMode(0, 9);
        SwapExec();
    }
}
