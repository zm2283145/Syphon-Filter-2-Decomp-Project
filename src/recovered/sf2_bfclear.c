#include "sf/recovered.h"

void BFClear(unsigned int *field, unsigned int *mask, int bits)
{
    unsigned int offset = (bits >> 5) * 4;
    unsigned int *p = (unsigned int *)(offset + (unsigned int)field);
    unsigned int *q = (unsigned int *)(offset + (unsigned int)mask);
    unsigned int *stop = field - 1;
    do {
        if (mask == 0)
            *p = 0;
        else
            *p &= ~*q;
        p--;
        q--;
    } while (p != stop);
}
