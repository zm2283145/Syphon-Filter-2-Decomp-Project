#include "sf/recovered.h"

int npcFindPathPointLink(struct SfNpcPathPoint12 { short unknown_00[3]; unsigned short flags; signed char links[3]; signed char unknown_0b; } *points, int index, unsigned int mask, unsigned int want)
{
    int found = -1;
    int i;
    for (i = 0; i < 3; i++) {
        int link = *(signed char *)((unsigned int)i + (unsigned int)points[index].links);
        if (link >= 0 && ((1 << ((points[link].flags & 0xf00) >> 8)) & mask) == want) {
            found = link;
            break;
        }
    }
    return found;
}
