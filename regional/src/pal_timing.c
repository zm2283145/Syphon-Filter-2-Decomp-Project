#include "sf/recovered.h"

/* PAL uses the low half of root counter 1 to pace display updates.
 * EGSDisplaySort passes its run flag. The retail helper ignores it.
 */
void palWaitCounter(uint8_t run)
{
    extern uint32_t GetRCnt(uint32_t);
    extern uint32_t palLastCounter;
    extern int16_t palFrameInterval[];

    while ((GetRCnt(0xf2000001) & 0xffff) - palLastCounter <= palFrameInterval[0] * 250) {
    }
    palLastCounter = GetRCnt(0xf2000001);
}

/* MENU +0x34DC, English v1.1 only. Set the disc if still unknown. */
void palSelectDisc(void)
{
    extern int8_t gCurrentDisc;
    extern int16_t gSysInfo;
    if (gCurrentDisc == -1) {
        int16_t level = gSysInfo;
        int8_t disc = 0;
        if (level >= 8 && level != 21)
            disc = level < 23;
        gCurrentDisc = disc;
    }
}
