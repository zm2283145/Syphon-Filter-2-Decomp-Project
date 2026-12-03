#include "sf/recovered.h"

int iMovementFindGobjOnList(char *gobj)
{
    extern char *mMovementList;
    char *node;
    for (node = mMovementList; node; node = *(char **)(*(char **)(node + 12) + 0x18c)) {
        if (node == gobj)
            return 1;
    }
    return 0;
}
