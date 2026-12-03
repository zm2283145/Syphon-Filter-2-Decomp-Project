#include "sf/recovered.h"

void EGSDeviceControllerUpdateVibration(void)
{
    struct vib { int type; int port; int value; int count; };
    extern struct vib mVibInstr[];
    extern uint8_t gControllerSendBuf[2][2];
    int vib[2][2];
    int i;
    int j;

    EGSMiscMemset((uint32_t *)vib, 0, 16);
    for (i = 0; i < 6; i++) {
        if (mVibInstr[i].count > 0) {
            int port = mVibInstr[i].port;
            int type = mVibInstr[i].type;
            int value = mVibInstr[i].value;
            if (type == 0) {
                port[vib][0] |= value;
            } else {
                int lim = 255;
                port[vib][type] += value;
                if (port[vib][type] < 255) {
                    lim = port[vib][type];
                }
                port[vib][type] = lim;
            }
            mVibInstr[i].count--;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            gControllerSendBuf[i][j] = vib[i][j];
        }
    }
}
