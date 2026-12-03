#include "sf/recovered.h"

void iJoystickRelTimerCB(short *timer)
{
    extern void CASRequestAction(int, int);
    SfAddress gobj = gGobjArray[timer[11]];
    if (timer[10] > 0)
        CASRequestAction(*(short *)(gobj + 2), *(int *)(timer + 2));
}
