#include "sf/recovered.h"

/* InterfaceStartCountdown: SYPHON.MAP name (SF2 shape differs from SF3: it recurses for iface == 0 and sets up the
 * countdown fields itself). Positions the countdown at (x*20+1, y*20) with 'time', state 3, then runs
 * iInterfaceCountdownUpdate. */
void InterfaceStartCountdown(uint8_t *iface, int16_t x, int16_t y, int32_t time)
{
    extern uint8_t *gInterface[];
    extern void iInterfaceCountdownUpdate(uint8_t *iface);
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceStartCountdown(gInterface[i], x, y, time);
            }
        }
    } else {
        *(int32_t *)(iface + 3144) = x * 20 + 1;
        *(int32_t *)(iface + 3148) = y * 20;
        *(int32_t *)(iface + 3160) = 3;
        *(int32_t *)(iface + 3152) = time;
        *(int32_t *)(iface + 3156) = 1;
        iInterfaceCountdownUpdate(iface);
    }
}