#include "sf/recovered.h"

void iMovementUpdateLoop1_01(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateRotation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        iMovementGobjUpdateRotation(gobj, movement);
        gobj = next;
    }
}
