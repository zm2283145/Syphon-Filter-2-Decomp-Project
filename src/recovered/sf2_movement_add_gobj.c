#include "sf/recovered.h"

int MovementAddGobj(char *gobj)
{
    extern char *mMovementList;
    char *node;
    if (gobj == 0 || *(char **)(gobj + 12) == 0)
        return 0;
    if (mMovementList == 0) {
        mMovementList = gobj;
    } else {
        for (node = mMovementList; node; node = *(char **)(*(char **)(node + 12) + 0x18c)) {
            if (node == gobj)
                return 0;
        }
        {
            char *movement = *(char **)(gobj + 12);
            char *old = mMovementList;
            mMovementList = gobj;
            *(char **)(movement + 0x18c) = old;
        }
    }
    *(unsigned int *)(*(char **)(gobj + 12) + 0x104) |= 0x1000;
    return 1;
}
