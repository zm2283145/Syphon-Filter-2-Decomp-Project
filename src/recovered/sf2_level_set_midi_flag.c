#include "sf/recovered.h"

void LevelSetMidiFlag(int flag)
{
    extern short gSysInfo[];
    extern void snd_SetMIDIRegister(int, int);
    int reg = -1;
    short type = gSysInfo[0];
    if (type == 1 || type == 4)
        reg = 7;
    else if (type == 0)
        reg = 15;
    if (reg != -1)
        snd_SetMIDIRegister(reg, (short)flag);
}
