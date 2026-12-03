#include "sf/recovered.h"

int32_t ssTHISIsEqual(uint32_t identity)
{
    return ssThis == (identity & 0xFFFFU);
}

int32_t ssDATAIsEqual(uint32_t identity)
{
    return ssData == (identity & 0xFFFFU);
}
