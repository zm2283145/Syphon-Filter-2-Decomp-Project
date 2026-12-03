#include "sf/recovered.h"

void StringMissionFailedMsg(void)
{
    extern SfAddress gStringTable[];
    extern void LevelMissionStatusMsg(SfAddress string);
    LevelMissionStatusMsg(gStringTable[8]);
}

void StringInitMessages(void)
{
    extern struct { int32_t id; int32_t time; } mStringSubObjectiveInfo[];
    int32_t i;
    for (i = 0; i < 2; i++) {
        mStringSubObjectiveInfo[i].id = -1;
        mStringSubObjectiveInfo[i].time = 0;
    }
}

void StringObjectiveMsg(SfAddress *out, uint32_t unused, uint32_t objective, uint32_t complete)
{
    extern SfAddress gStringTable[];
    if ((uint8_t)objective) {
        if ((uint8_t)complete) {
            *out = gStringTable[5];
        } else {
            *out = gStringTable[6];
        }
    } else {
        *out = gStringTable[7];
    }
}
