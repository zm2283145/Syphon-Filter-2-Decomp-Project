#include "sf/recovered.h"

int32_t SaveIsPlayerVirginal(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mSolData[];
    return *(uint16_t *)(mSolData + gSysInfo * 0x98) == 0;
}

uint32_t SaveGetHighestLevel(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mLevelData[];
    if (gSysInfo < 0x15 && gSysInfo >= mLevelData[1]) {
        mLevelData[1] = gSysInfo;
    }
    return mLevelData[1];
}

void SaveReturnToSOL(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mPlayerData, mSolData + gSysInfo * 0x98, 0x26);
}

void SaveSOLState(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mSolData + gSysInfo * 0x98, mPlayerData, 0x26);
}
