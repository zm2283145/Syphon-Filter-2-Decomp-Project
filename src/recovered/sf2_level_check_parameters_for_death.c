#include "sf/recovered.h"

void LevelCheckParametersForDeath(int16_t *gobj, int32_t type, uint8_t param)
{
    typedef struct {
        uint8_t unknown_00[0x18];
        int32_t count;
        uint8_t unknown_1c[0xa4];
        int16_t type[6];
        int16_t refID[6];
        uint8_t param[6];
    } SfLevelObjectives;
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern int16_t gSneakFailObjIDFar[] __asm__("gSneakFailObjID");
    extern SfLevelObjectives mLevelObjectives;
    extern uint8_t *gObjectives;
    extern uint8_t gLevelAlerted;
    extern void LevelMissionFailed(int16_t objective, int32_t a, int32_t b);
    int32_t refID;
    int32_t i;
    int32_t count;

    if (gMissionFailedFar[0])
        return;
    refID = *(int16_t *)(gameObjectsInfo + gobj[1] * 76 + 74);
    count = mLevelObjectives.count;
    for (i = 0; i < count; i++) {
        if (gObjectives != 0 && (*(uint32_t *)(gObjectives + 32) & (1 << i)) && mLevelObjectives.type[i] == type &&
            (mLevelObjectives.refID[i] == refID || mLevelObjectives.refID[i] == -1) &&
            (mLevelObjectives.param[i] == 0 || mLevelObjectives.param[i] == param)) {
            if (!gLevelAlerted && gSneakFailObjIDFar[0] != -1 &&
                *(int16_t *)(gameObjectsInfo + gSneakFailObjIDFar[0] * 76 + 74) == i) {
                SysPostMessage(18, 5, gSneakFailObjIDFar[0], gSneakFailObjIDFar[0], 0, 0, 0, 0);
            } else {
                LevelMissionFailed(i, -1, 0);
            }
            return;
        }
    }
}