#include "sf/recovered.h"

uint32_t EGSMath_ValueTan(int32_t value, int32_t *output)
{
    int32_t sine = rsin(value);
    int32_t cosine = rcos(value);

    if (!cosine) {
        *output = 0;
        return 7;
    }
    *output = EGSMathFIXDiv(sine, cosine);
    return 0;
}
