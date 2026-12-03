#include "sf/recovered.h"

/* PlayerRecordGrenadeTargetPointUponManualAimRelease: SYPHON.MAP name. Unless a throw is armed (player info +52 bit 0x10),
 * stores the sniper target point as the grenade target (+32), sets the countdown byte (+53) to 8 and queues
 * iPlayerCountdownGrenadeTargetPointAvailableTime_Callback. */
void PlayerRecordGrenadeTargetPointUponManualAimRelease(uint8_t *gobj)
{
    typedef struct { int32_t w[4]; } SfVec16;
    extern SfVec16 *SniperGetTarget(uint8_t *gobj, int32_t *out);
    extern void iPlayerCountdownGrenadeTargetPointAvailableTime_Callback(void);
    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint8_t *arg = info + 4;
    int32_t tmp[2];

    if (!(*(uint32_t *)(info + 52) & 0x10)) {
        *(SfVec16 *)(info + 32) = *SniperGetTarget(gobj, tmp);
        info[53] = 8;
        EGSDisplayQueueInterrupt((SfAddress)iPlayerCountdownGrenadeTargetPointAvailableTime_Callback, 1, (uint32_t)arg);
    }
}