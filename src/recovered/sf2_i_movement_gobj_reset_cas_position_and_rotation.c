#include "sf/recovered.h"

void iMovementGobjResetCAS_PositionAndRotation(int gobj, char *cas)
{
    extern void iMovementGobjResetCAS_Rotation(int, char *);
    *(int *)(cas + 0x40) |= 1;
    iMovementGobjResetCAS_Rotation(gobj, cas);
}
