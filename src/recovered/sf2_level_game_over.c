#include "sf/recovered.h"

void LevelGameOver(void)
{
    extern unsigned char mMissionFailedMsgFlag;
    extern void iLevelGameOverFade(int);
    if (!mMissionFailedMsgFlag)
        iLevelGameOverFade(0);
}
