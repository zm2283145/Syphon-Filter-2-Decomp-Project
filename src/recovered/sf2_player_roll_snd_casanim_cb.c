#include "sf/recovered.h"

void PlayerRollSndCASAnimCB(void)
{
    extern void SysPlaySong(int, int, int, int);
    SysPlaySong(0, 7, 0, 0);
}
