#include "sf/recovered.h"

int iModifyTargetAnimateFactor(char *target, int delta)
{
    extern void iDeleteTargetCursor(char *);
    int factor = *(int *)(target + 0x54);
    if (factor == -1 && delta < 0)
        return factor;
    if (factor == 4 && delta > 0)
        return factor;
    factor += delta;
    if (factor < 0) {
        factor = -1;
        iDeleteTargetCursor(target);
        *(int *)(target + 0x54) = factor;
    } else {
        if (factor >= 5)
            factor = 4;
        *(int *)(target + 0x54) = factor;
    }
    return factor;
}
