#include "sf/recovered.h"

void iMovementUpdateLoop0(void)
{
    extern char *mMovementList;
    extern void BonesModUndo(char *);
    extern unsigned char gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (!gMultiPlayerFlagFar[0])
            BonesModUndo(gobj);
        gobj = next;
    }
}

