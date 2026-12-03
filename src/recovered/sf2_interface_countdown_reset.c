#include "sf/recovered.h"

/* InterfaceCountdownReset: SYPHON.MAP name (port of SF3 main-a's match; SF2 field at +3144). NULL interface resets both
 * players; a negative time aborts the countdown. */
void InterfaceCountdownReset(uint8_t *iface, int32_t time)
{
    extern uint8_t *gInterface[];
    extern void InterfaceCountdownAbort(uint8_t *iface);
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                InterfaceCountdownReset(gInterface[i], time);
        }
    } else if (time < 0) {
        InterfaceCountdownAbort(iface);
    } else {
        *(int32_t *)(iface + 3144) = time;
    }
}