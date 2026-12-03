#include "sf/recovered.h"

void MovementUpdateAfterDisplay_RightBeforeJoystickAndCamera(void)
{
    extern void iMovementUpdateLoop0(void);
    extern void iMovementProcessTeleportRequestList(void);
    extern void iMovementUpdateLoop0_0(void);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0());
    SF_SCRATCHPAD_CALL(iMovementProcessTeleportRequestList());
    SF_SCRATCHPAD_CALL_LAST(iMovementUpdateLoop0_0());
}
