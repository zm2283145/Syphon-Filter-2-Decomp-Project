#include "sf/recovered.h"

/* npcGetActiveIndex is the function-static scan index (MAP entry index 408 of npcGetActive) in SYPHON.MAP (authored name). */
int npcGetActive(int start, int limit)
{
    extern int npcList[];
    extern int npcGetActiveIndex;
    int id = -1;
    int i;
    if (start >= 0)
        npcGetActiveIndex = start;
    if (limit < 0)
        return npcGetActiveIndex;
    for (i = npcGetActiveIndex; i < limit; i++) {
        id = npcList[i];
        if (id >= 0) {
            npcGetActiveIndex = i + 1;
            return id;
        }
    }
    return id;
}