#include "sf/recovered.h"

void ObjectElectricStartShockedSnd(int object)
{
    extern int SysPlaySong(int, int, int, int);
    extern void iElectronicStopShockSnd();
    extern void SysExeTickQueueTimer(void *, int, int);
    short song = SysPlaySong(1, 44, object, 0);
    SysExeTickQueueTimer(iElectronicStopShockSnd, 10, song);
}
