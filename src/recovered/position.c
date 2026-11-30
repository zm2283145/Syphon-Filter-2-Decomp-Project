#include "sf/recovered.h"

uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output)
{
    output[0] = input[0] << 12;
    output[1] = input[1] << 12;
    output[2] = input[2] << 12;
    return 0;
}
