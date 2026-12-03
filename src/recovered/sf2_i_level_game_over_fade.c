#include "sf/recovered.h"

void iLevelGameOverFade(void)
{
    extern unsigned char mGameOverFadeFlag;
    if (!mGameOverFadeFlag) {
        mGameOverFadeFlag = 1;
        InterfaceSetMode(0, 0);
        InterfaceSetMode(0, 11);
        InterfaceSetDoneCallback(0, (SfAddress)LevelDoRestart);
    }
}
