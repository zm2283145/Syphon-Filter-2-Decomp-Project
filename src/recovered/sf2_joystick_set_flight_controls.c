#include "sf/recovered.h"

void JoystickSetFlightControls(char *gobj, int flag)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern struct { int a, b; unsigned int flags; char pad[56]; } gMpGameInfo[];
    int player = gobj == gPlayerInfo[0].gobj ? 0 : gobj == gPlayerInfo[1].gobj ? 1 : -1;
    unsigned int *joystick = *(unsigned int **)(*(char **)(gobj + 0x20) + 0xdc);
    joystick[6] = (joystick[6] & ~1) | (flag & 1);
    gMpGameInfo[player].flags = (gMpGameInfo[player].flags & ~0x200) | ((flag & 1) << 9);
}
