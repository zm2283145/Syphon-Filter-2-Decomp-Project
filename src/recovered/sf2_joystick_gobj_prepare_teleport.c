#include "sf/recovered.h"

void JoystickGobjPrepareTeleport(char *gobj)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void iJoystickGobjReset(int);
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        JoystickCameraRequestCutToBehind(gobj);
        iJoystickGobjReset(*(int *)(*(char **)(gobj + 0x20) + 0xdc));
    }
}
