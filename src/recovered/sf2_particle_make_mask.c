#include "sf/recovered.h"

unsigned int particleMakeMask(int value)
{
    extern int Lzc(int);
    unsigned int mask = 0;
    if (value != 0) {
        if (value < 0)
            value = -value;
        mask = 0x7fffffffU >> Lzc(value);
    }
    return mask;
}
