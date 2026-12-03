#include "sf/recovered.h"

unsigned char iAnimateTitle(char *animate, unsigned char increase)
{
    extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
    extern unsigned char AnimateTitleMode(unsigned char increase, int factor);
    int result;
    if (iModifyAnimateFactor(increase, (int *)(animate + 0x48)))
        result = AnimateTitleMode(increase, *(int *)(animate + 0x48));
    else
        result = 0;
    return result;
}
