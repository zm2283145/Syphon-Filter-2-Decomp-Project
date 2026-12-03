#include "sf/recovered.h"

void iJoystickGobjPrepareGetBehind(char *gobj)
{
    struct vec4 { int w[4]; };
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void iJoystickResetRotationInfo(int, struct vec4 *);
    struct vec4 rotation;
    int info;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        info = *(int *)(*(char **)(gobj + 0x20) + 0xdc);
        rotation = *(struct vec4 *)(*(char **)(gobj + 12) + 0x80);
        iJoystickResetRotationInfo(info, &rotation);
    }
}
