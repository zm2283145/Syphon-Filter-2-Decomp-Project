#include "sf/recovered.h"

void IRModeCB(int on)
{
    extern struct { char *gobj; char pad[0xd4]; uint32_t interface; char pad2[0x480]; } gPlayerInfo[];
    extern void PlayerCleanupBeforeNastiness(char *);
    extern void ObjectNightVisionSetState(int);
    extern void InterfaceIRView(uint32_t, int);
    uint32_t interface = gPlayerInfo[0].interface;
    InterfaceForceOff(interface, 1);
    InterfaceSetMode(interface, 1);
    PlayerCleanupBeforeNastiness(gPlayerInfo[0].gobj);
    if (on) {
        ObjectNightVisionSetState(1);
        InterfaceIRView(interface, 3);
    } else {
        ObjectNightVisionSetState(0);
        InterfaceIRView(interface, 0);
    }
}
