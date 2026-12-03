#include "sf/recovered.h"

void iMovementUpdateLoop5(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASBeforeDisplay(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASBeforeDisplay(gobj, movement);
        gobj = next;
    }
}
