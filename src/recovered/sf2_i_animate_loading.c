#include "sf/recovered.h"

/* iAnimateLoading: SYPHON.MAP name. Steps the loading screen's animate factor (+68) up or down and, while it is still
 * changing, animates the loading screen with it; returns 0 once the factor stops changing. */
unsigned char iAnimateLoading(char *screen, unsigned char increase)
{
    extern unsigned char iModifyAnimateFactor(unsigned char, int *);
    extern unsigned char AnimateLoadingScreen(unsigned char, int);
    return iModifyAnimateFactor(increase, (int *)(screen + 0x44)) ? AnimateLoadingScreen(increase, *(int *)(screen + 0x44)) : 0;
}
