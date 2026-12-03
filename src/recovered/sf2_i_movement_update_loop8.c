#include "sf/recovered.h"

void iMovementUpdateLoop8(void)
{
    extern char *mMovementList;
    extern void BonesModScalesAndAngles(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        BonesModScalesAndAngles(gobj);
        gobj = next;
    }
}
