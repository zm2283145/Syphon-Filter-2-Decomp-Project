#include "sf/recovered.h"

void limitAngleToPlusOrMinus180(int32_t value, uint32_t *output)
{
    if (abs(value) > 4096)
        EGSMath_ValueModulus(value, 4096, &value);
    if (value > 2048)
        value = (int32_t)((uint32_t)value - 4096u);
    else if (value < -2048)
        value = (int32_t)((uint32_t)value + 4096u);
    *output = (uint32_t)value;
}
