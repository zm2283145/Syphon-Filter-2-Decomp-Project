#include "sf/recovered.h"

void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t mStereoModeFlag;
    extern void snd_SetPlaybackMode(int32_t);
    mStereoModeFlag = flag == 0;
    snd_SetPlaybackMode(mStereoModeFlag);
}

int32_t SysSoundGetMasterVolume(uint32_t index)
{
    extern int8_t mMstrVol[];
    return mMstrVol[index];
}

void SysFlushXA(void)
{
    extern void snd_UnprepareXA(void);
    extern void UnpauseTerrainStream(void);
    snd_UnprepareXA();
    UnpauseTerrainStream();
}
