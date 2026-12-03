#include "sf/recovered.h"

void PlayerRightFootCASAnimCB(short gobj, int a, int b)
{
    extern void PlayerFootCB(int, int, int, int);
    PlayerFootCB(gobj, a, b, 1);
}
