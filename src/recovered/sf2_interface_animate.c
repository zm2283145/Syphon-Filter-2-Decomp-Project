#include "sf/recovered.h"

/* InterfaceAnimate (SYPHON.MAP name; ported from the SF3 main-a match). With a null interface it animates both gInterface
 * records and returns whether any is still busy. Otherwise, while a mode change is pending (+104), it runs every other
 * mode's animate routine (table at 0x8010A4A0, modes 1..11) with 0 and the current mode (+96) with 1 (modes 10/11 always,
 * others only once both +76 and +80 are negative); when nothing is busy the change completes (+100 = mode, queued
 * interrupt +108 fired once). In multiplayer it also redraws the score (iInterfaceAnimateMP with the higher +40 of the two
 * interfaces), then updates the bars (+32). SF2's interface record is 4 bytes shorter before these fields than SF3's.
 * The table symbol name is an authored address-derived placeholder. */
uint8_t InterfaceAnimate(uint8_t *iface)
{
    extern uint8_t *gInterface[2];
    extern int32_t (*sf_interface_animate_table_8010a4a0[12])(uint8_t *iface, int32_t current);
    extern uint8_t gMultiPlayerFlag;
    extern void iInterfaceAnimateMP(int32_t score);
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t mode = *(int32_t *)(iface + 96);
    uint8_t busy = 0;
    int32_t i;

    if (iface == 0) {
        int32_t any = 0;
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                any |= InterfaceAnimate(gInterface[i]);
        }
        return any;
    }
    if (*(int32_t *)(iface + 104) != 0) {
        for (i = 1; i < 12; i++) {
            if (i != mode)
                busy |= sf_interface_animate_table_8010a4a0[i](iface, 0);
        }
        if (mode == 10 || mode == 11 || (*(int32_t *)(iface + 80) < 0 && *(int32_t *)(iface + 76) < 0)) {
            if (mode != 0)
                busy |= sf_interface_animate_table_8010a4a0[mode](iface, 1);
        } else {
            busy = 1;
        }
        if (!busy) {
            *(int32_t *)(iface + 104) = 0;
            *(int32_t *)(iface + 100) = mode;
            if (*(SfAddress *)(iface + 108) != 0) {
                EGSDisplayQueueInterrupt(*(SfAddress *)(iface + 108), 1, 0);
                *(SfAddress *)(iface + 108) = 0;
            }
        }
        if (gMultiPlayerFlag) {
            int32_t a = *(int32_t *)(gInterface[0] + 40);
            int32_t b = *(int32_t *)(gInterface[1] + 40);
            if (a < b)
                a = b;
            iInterfaceAnimateMP(a);
        }
    }
    if (*(int32_t *)(iface + 32) != 0)
        iInterfaceUpdateBars(iface);
    return busy;
}
