#include "sf/recovered.h"

void iPlayerCountdownGrenadeTargetPointAvailableTime_Callback(uint32_t data)
{
    unsigned char *player = (unsigned char *)data;
    if (player[0x31]) {
        player[0x31]--;
        EGSDisplayQueueInterrupt((SfAddress)iPlayerCountdownGrenadeTargetPointAvailableTime_Callback, 1, data);
    } else {
        player[0x31] = 0;
    }
}
