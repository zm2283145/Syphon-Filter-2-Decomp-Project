#include "sf/recovered.h"

void iMovementUpdateLoop0_0(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateAfterDisplay(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160))
            EdgeGobjUpdateAfterDisplay(gobj);
        gobj = next;
    }
}
