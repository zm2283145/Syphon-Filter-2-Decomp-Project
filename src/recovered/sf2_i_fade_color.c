#include "sf/recovered.h"

unsigned int iFadeColor(unsigned int target, unsigned int current)
{
    unsigned char *c = (unsigned char *)&current;
    unsigned char *t = (unsigned char *)&target;
    int i;
    for (i = 0; i < 3; i++) {
        if (c[i] < t[i]) {
            int goal = t[i] - 10;
            int value = c[i];
            if (value < goal)
                value = goal;
            c[i] = value;
        } else if (t[i] < c[i]) {
            int goal = t[i] + 10;
            int value = c[i];
            if (goal < value)
                value = goal;
            c[i] = value;
        }
    }
    return current;
}
