#include "sf/recovered.h"

void iMovementUpdateLoop1_1(void)
{
    extern char *mMovementList;
    extern void EGSFrameUpdateHierarchy(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *frame = *(char **)(*(char **)(gobj + 8) + 12);
        char *next = *(char **)(*(char **)(gobj + 12) + 0x18c);
        if (*(int *)(frame + 0x20))
            EGSFrameUpdateHierarchy(frame);
        gobj = next;
    }
}
