#include "sf/recovered.h"

int32_t EGSMath_ValueModulus(int32_t value, int32_t period, int32_t *output)
{
    int32_t current;
    *output = value;
    if (period == 0)
        return 1;
    if (value < 0)
        *output = (int32_t)((uint32_t)value + (uint32_t)period);
    else if (value >= period)
        *output = (int32_t)((uint32_t)value - (uint32_t)period);
    current = *output;
    if (current < 0 || current >= period)
        *output = current % period;
    return 0;
}
