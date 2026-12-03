#include "sf/recovered.h"

void LevelObjectivesIncomplete(void)
{
    extern unsigned char gMissionFailed;
    extern int gStringTable[];
    extern void StringMissionFailedMsg(void);
    extern void LevelMissionStatusMsg(int);
    if (gMissionFailed)
        StringMissionFailedMsg();
    else
        LevelMissionStatusMsg(gStringTable[4]);
}
