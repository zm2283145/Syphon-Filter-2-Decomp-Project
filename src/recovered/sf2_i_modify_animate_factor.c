#include "sf/recovered.h"

int iModifyAnimateFactor(unsigned char increase, int *factor)
{
    if (increase) {
        if (*factor >= 12)
            return 0;
        *factor += 1;
    } else {
        if (*factor < 0)
            return 0;
        *factor -= 1;
    }
    return 1;
}
