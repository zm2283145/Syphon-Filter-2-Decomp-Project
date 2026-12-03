#include "sf/recovered.h"

void iMovementUpdateLoop1_001(void)
{
    extern char *mMovementList;
    extern void BonesModLengths(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        BonesModLengths(gobj);
        gobj = next;
    }
}
