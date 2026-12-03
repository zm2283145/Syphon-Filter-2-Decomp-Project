#include "sf/recovered.h"

void iMovementUpdateLoop3_0(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(int *)(movement + 0x160) == 0 && *(unsigned char *)(movement + 0x102) != 5)
            iMovementGobjUpdateCollisionAndTranslation(gobj, movement);
        gobj = next;
    }
}
