#include "sf/recovered.h"

/* InterfaceCountdownGet: SYPHON.MAP name (port of SF3 main-a's match; SF2 fields at +3144/+3148/+3156). */
int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *minutes, int32_t *seconds)
{
    *minutes = *(int32_t *)(iface + 3144);
    *seconds = *(int32_t *)(iface + 3148);
    return *(int32_t *)(iface + 3156);
}