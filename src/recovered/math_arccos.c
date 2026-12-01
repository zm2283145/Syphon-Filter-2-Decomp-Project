#include "sf/recovered.h"

extern int32_t SquareRoot12(int32_t value);
extern int32_t ratan2(int32_t first, int32_t second);

int32_t EGSMathArccos(int32_t value)
{
    int32_t square = (int32_t)SF_LINEAR_PRODUCT(value, value);
    return ratan2(SquareRoot12(0x1000 - square / 0x1000), value);
}
