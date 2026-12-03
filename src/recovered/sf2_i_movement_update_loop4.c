#include "sf/recovered.h"

void iMovementUpdateLoop4(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionLowestFrame(char *);
    extern void FriendlyGobjUpdateAfterCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160)) {
            SF_SCRATCHPAD_CALL(iMovementGobjUpdateCollisionLowestFrame(gobj));
            FriendlyGobjUpdateAfterCollision(gobj);
        }
        gobj = next;
    }
}
