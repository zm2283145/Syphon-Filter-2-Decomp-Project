#include "sf/recovered.h"

void iJoystickSetDefaultMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickDefaultMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    unsigned int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][0][i] = mJoystickDefaultMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(0, player);
}
