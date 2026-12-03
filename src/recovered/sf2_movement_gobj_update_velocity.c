#include "sf/recovered.h"

void MovementGobjUpdateVelocity(char *gobj, unsigned char a, unsigned char b)
{
    extern void iMovementGobjUpdateVelocity(char *, int, int);
    iMovementGobjUpdateVelocity(gobj, a, b);
    if (!a || !*(int *)(*(char **)(gobj + 12) + 0x160) || (*(unsigned char *)(*(char **)(gobj + 8) + 10) & 2))
        iMovementGobjUpdateMovement(gobj, a, b);
}
