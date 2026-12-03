#include "sf/recovered.h"

void iMovementUpdateLoop1_2(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateExtendedBodyInfo(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        iMovementGobjUpdateExtendedBodyInfo(gobj);
        *(unsigned int *)(movement + 0x104) &= ~0x400;
        gobj = next;
    }
}
