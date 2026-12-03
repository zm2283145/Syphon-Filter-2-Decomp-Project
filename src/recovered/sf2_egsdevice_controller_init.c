#include "sf/recovered.h"

int EGSDeviceControllerInit(void)
{
    extern void MemCardInit(int);
    extern unsigned char gControllerBufSlot[];
    extern void PadInitDirect(unsigned char *, unsigned char *);
    extern void PadStartCom(void);
    extern void iControllerResetVibrationInstructions(void);
    extern unsigned char gControllerSendFlag;
    MemCardInit(0);
    PadInitDirect(gControllerBufSlot, gControllerBufSlot + 34);
    PadStartCom();
    iControllerResetVibrationInstructions();
    gControllerSendFlag = 1;
    return 0;
}
