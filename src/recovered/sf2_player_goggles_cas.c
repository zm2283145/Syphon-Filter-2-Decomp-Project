#include "sf/recovered.h"

void PlayerGogglesCAS(short gobj, int cas)
{
    extern void PlayerGogglesCASAnimCB(int, int, int);
    PlayerGogglesCASAnimCB(gobj, cas, 0);
}
