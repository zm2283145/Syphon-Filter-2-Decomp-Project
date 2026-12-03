#include "sf/recovered.h"

void iMovementUpdateLoop3_1(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(int *)(movement + 0x160))
            iMovementGobjUpdateCollisionAndTranslation(gobj, movement);
        gobj = next;
    }
}
