#include "sf/recovered.h"

void iJoystickSetDeactivateDirInputMode(int player)
{
    struct btn { int32_t f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][7][i] = mJoyBtnInfo[player][0][i];
}
