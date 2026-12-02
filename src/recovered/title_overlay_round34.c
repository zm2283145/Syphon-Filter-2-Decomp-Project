#include "sf/recovered.h"

void TitleSaveScreen(uint32_t nextLevel)
{
    extern int32_t mTitleMode;
    extern int32_t mContinueToNextLevel;
    extern void iTitleStart(void);
    extern void iTitlePushMode(int);
    mContinueToNextLevel = nextLevel;
    if (mTitleMode == 15) {
        iTitleStart();
        iTitlePushMode(0);
    }
    iTitlePushMode(2);
    iTitlePushMode(5);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 9);
}
