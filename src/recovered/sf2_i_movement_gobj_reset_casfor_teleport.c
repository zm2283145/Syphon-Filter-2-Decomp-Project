#include "sf/recovered.h"

void iMovementGobjResetCASForTeleport(char *gobj)
{
    extern void iMovementGobjResetCAS_PositionAndRotation(char *, char *);
    char *cas = *(char **)(gobj + 12);
    if (cas) {
        cas = *(char **)(cas + 0x158);
        if (cas)
            iMovementGobjResetCAS_PositionAndRotation(gobj, cas);
    }
}
