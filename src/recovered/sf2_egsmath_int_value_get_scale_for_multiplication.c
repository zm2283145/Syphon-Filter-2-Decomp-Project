#include "sf/recovered.h"

int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *output)
{
    value = (int32_t)(value < 0 ? -(long long)value : (long long)value);
    if (value <= 0x4000)
        output[0] = 0;
    else if (value <= 0x40000)
        output[0] = 4;
    else if (value <= 0x400000)
        output[0] = 8;
    else if (value <= 0x4000000)
        output[0] = 12;
    else
        output[0] = 17;
    return 0;
}
