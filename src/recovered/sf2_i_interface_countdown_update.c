#include "sf/recovered.h"

/* iInterfaceCountdownUpdate: SYPHON.MAP name. When the countdown (+3144) has run out (3148 >= 3144) it fires the done
 * callback (+3152) through the display interrupt queue and posts message 0x1B0000; otherwise it ticks the countdown down
 * (unless the interface mode +96 is one of 0,7..11) and redraws it. A newly created countdown string is placed. */
void iInterfaceCountdownUpdate(uint8_t *iface)
{
    extern void iInterfaceCountdownDisplay(uint8_t *iface);
    extern void iInterfaceCountdownPlace(uint8_t *iface);
    uint8_t *cd = iface + 2948;
    int created = *(int32_t *)(iface + 3140) != -1;

    if (*(uint32_t *)(iface + 3148) >= *(uint32_t *)(iface + 3144)) {
        if (*(SfAddress *)(iface + 3152) != 0) {
            EGSDisplayQueueInterrupt(*(SfAddress *)(iface + 3152), 1, 0);
            *(SfAddress *)(iface + 3152) = 0;
        }
        *(int32_t *)(iface + 3156) = 0;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x1B0000, 0, 0, 0);
    } else if (!((0xF81 >> *(int32_t *)(iface + 96)) & 1)) {
        *(int32_t *)(iface + 3144) = *(int32_t *)(iface + 3144) - 1;
        iInterfaceCountdownDisplay(iface);
    }
    if (!created && *(int32_t *)(cd + 192) != -1 && *(int32_t *)(iface + 40) >= 0)
        iInterfaceCountdownPlace(iface);
}