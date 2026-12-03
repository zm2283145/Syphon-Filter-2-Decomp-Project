#include "sf/recovered.h"

void TargetSetCAS(int16_t id, int action)
{
    typedef struct { int16_t id; int16_t pad; uint32_t time; } TargetTimer;
    extern TargetTimer mTargetTimerList[8];
    extern uint32_t gExeTick;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    int free = -1;
    uint8_t found = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (mTargetTimerList[i].id == id) {
            if (action == 43) {
                mTargetTimerList[i].time = gExeTick;
            } else if (action == 44) {
                mTargetTimerList[i].id = -1;
            } else if (action == 45) {
                if (gExeTick - mTargetTimerList[i].time > 60) {
                    CASRequestAction_l(id, 44);
                }
            }
            found = 1;
            break;
        }
        if (mTargetTimerList[i].id == -1) {
            free = i;
        }
    }
    if (found) {
        return;
    }
    if (free != -1 && action == 43) {
        mTargetTimerList[free].id = id;
        mTargetTimerList[free].time = gExeTick;
    }
    if (action == 45) {
        if (id == *(int16_t *)(*(uint8_t **)gPlayerInfo + 2)) {
            return;
        }
        if (gMultiPlayerFlag && id == *(int16_t *)(*(uint8_t **)(gPlayerInfo + 1372) + 2)) {
            return;
        }
        CASRequestAction_l(id, 44);
    }
}
