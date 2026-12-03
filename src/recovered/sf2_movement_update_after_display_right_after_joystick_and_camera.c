#include "sf/recovered.h"

void MovementUpdateAfterDisplay_RightAfterJoystickAndCamera(void)
{
    extern void iMovementUpdateLoop0_1(void);
    extern void iMovementUpdateLoop0_2(void);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0_1());
    SF_SCRATCHPAD_CALL_LAST(iMovementUpdateLoop0_2());
}

