#include "sf/recovered.h"

void iMovementUpdateLoop2(void)
{
    extern char *mMovementList;
    extern void EGSFrameUpdateHierarchy(char *);
    extern char *mMovementList;
    extern void iMovementGobjUpdateExtendedBodyInfo(char *);
    extern char *mMovementList;
    extern void EdgeGobjUpdateBeforeCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160))
            EdgeGobjUpdateBeforeCollision(gobj);
        gobj = next;
    }
}
