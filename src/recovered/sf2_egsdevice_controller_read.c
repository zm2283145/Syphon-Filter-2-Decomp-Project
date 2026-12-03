#include "sf/recovered.h"

/* EGSDeviceControllerRead: SYPHON.MAP name (port of SF3's match). Returns the 60-byte gControllerInfo record of 'port'
 * (1 when port >= 8). */
int32_t EGSDeviceControllerRead(void *out_arg, uint32_t port)
{
    typedef struct { uint8_t data[60]; } ControllerState;
    extern ControllerState gControllerInfo[];
    ControllerState **out = out_arg;
    if (port >= 8) {
        return 1;
    }
    *out = &gControllerInfo[port];
    return 0;
}
