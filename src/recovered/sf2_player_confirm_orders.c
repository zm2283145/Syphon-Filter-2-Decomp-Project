#include "sf/recovered.h"

void PlayerConfirmOrders(void)
{
    extern void SysStopXA(void);
    extern unsigned char gPlayerRadioFlag;
    extern struct { short *gobj; char pad[0xdc]; char *camera; char pad2[0x478]; } gPlayerInfo[];
    char *camera;
    SysStopXA();
    if (gPlayerRadioFlag) {
        camera = gPlayerInfo[0].camera;
        SysPostMessage(42, 4, gPlayerInfo[0].gobj[1], gPlayerInfo[0].gobj[1], 0, 0, 0, 0);
        if (*(int *)(camera + 0x134) == 17) {
            short *gobj = GameCameraGetPrimaryGobj(camera);
            SysPostMessage(43, 4, gobj[1], gobj[1], 0, 0, 0, 0);
        }
    }
}
