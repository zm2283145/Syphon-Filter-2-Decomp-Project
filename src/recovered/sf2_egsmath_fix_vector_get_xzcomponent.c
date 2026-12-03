#include "sf/recovered.h"

int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input, int32_t *output)
{
    int32_t squared[2];
    int32_t first = EGSMathFIXMul((int32_t)input->word[0], (int32_t)input->word[0]);
    int32_t z = (int32_t)input->word[2];
    squared[0] = first;
    squared[1] = EGSMathFIXMul(z, z);
    *output = SquareRoot12((int32_t)((uint32_t)squared[0] + (uint32_t)squared[1]));
    return 0;
}
