#include "sf/recovered.h"

void iMovementUpdateLoop0_1(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateAfterDisplay(char *);
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASAfterDisplay(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASAfterDisplay(gobj, movement);
        gobj = next;
    }
}
