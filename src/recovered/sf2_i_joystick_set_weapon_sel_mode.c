#include "sf/recovered.h"

void iJoystickSetWeaponSelMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickWeaponSelectMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][6][i] = mJoystickWeaponSelectMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(6, player);
}
