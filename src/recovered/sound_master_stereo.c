#include "sf/recovered.h"

void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t mStereoModeFlag;
    extern void snd_SetPlaybackMode(int32_t);
    mStereoModeFlag = flag == 0;
    snd_SetPlaybackMode(mStereoModeFlag);
}
