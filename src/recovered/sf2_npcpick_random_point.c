#include "sf/recovered.h"

int NPCPickRandomPoint(uint8_t *points, int current, int previous)
{
    struct point { short a, b, c; unsigned short flags; signed char links[3]; char pad; };
    extern int rand(void);
    int result = current;
    int start = rand() & 3;
    int i;
    for (i = 0; i < 3; i++) {
        int k = start + i;
        int next;
        int type;
        if (k >= 3)
            k -= 3;
        next = k[((struct point *)points)[current].links];
        type = (((struct point *)points)[next].flags & 0xf00) >> 8;
        if (next >= 0 && next != current && next != previous && type != 1 && type != 7) {
            result = next;
            break;
        }
    }
    return result;
}
