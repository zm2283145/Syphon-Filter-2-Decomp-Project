#include "sf/recovered.h"

void iInitializeCheckCD(void)
{
    extern int32_t mStartLevel;
    extern SfAddress titleCheckCdWindow;
    extern void SwapStart(int, int);
    int show = 0;
    SfAddress window;

    if (mStartLevel >= 8 && mStartLevel != 21)
        show = mStartLevel < 23;
    window = TextAddWindow(-50, -38, 100, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    titleCheckCdWindow = window;
    SwapStart(show, 0);
}
