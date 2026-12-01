#include "sf/recovered.h"

int32_t SysIsPaused(void)
{
    uint32_t state = sf2_system_state;
    uint32_t paused = 0;
    if (state != 0 && state - 5u >= 2u)
        paused = state != 9;
    return paused;
}

void SysSaveScreen(uint32_t value)
{
    PauseTerrainStream();
    SysStatePush(4);
    TitleSaveScreen(value);
}

void SysReallyHalt(void)
{
    uint32_t state = gSysHaltState;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    if (state == 3)
        SysStopAllSongs();
    else if (state != 4)
        SysStopSound();
    if (state == 5)
        iSysCloseWindows();
    SysStatePush(2);
    TextInitialize(0);
}

void SysHalt(uint32_t state)
{
    gSysHaltState = (uint8_t)state;
}

void SysStartLevel(void)
{
    gLevelReady = 1;
    SysStopMovie();
}

void RestoreIRMode(void)
{
    EGSDisplayInfraredOn(gCameraArray, 3);
}

void SysStatePush(uint32_t state)
{
    ++mSystemStateDepth;
    mSystemStateStack[mSystemStateDepth] = state;
    iSysStartState(state, 1);
}

void SysStatePop(void)
{
    --mSystemStateDepth;
    iSysStartState(mSystemStateStack[mSystemStateDepth], 0);
}
