#include "sf/recovered.h"

int iFogEnd(int value)
{
    int lo = value & 0xffff;
    int shift = (value >> 16) - 1;
    if (value == 0)
        return 8192;
    return lo + ((4096 - lo) >> shift);
}
