#include "sf/recovered.h"

void EGSDeviceRender(void)
{
    extern int gFrameCounter;
    extern int gFrameTickCount;
    extern int gGlobalFrameCounter;
    extern struct { int enabled; unsigned int ticks; } gSystemClock;
    extern unsigned int gSystemCounter;
    extern int gLastFrameCount;
    extern unsigned int gFrameTicks[];
    extern void EGSDisplayDraw(void);
    unsigned int elapsed;
    gFrameCounter++;
    gFrameTickCount++;
    gGlobalFrameCounter++;
    if (gFrameTickCount == 100)
        gFrameTickCount = 0;
    gFrameTicks[gFrameTickCount] = gSystemClock.ticks;
    elapsed = gSystemClock.ticks - gSystemCounter;
    if (GetVideoMode() ? elapsed >= 50 : elapsed >= 60) {
        gSystemCounter = gSystemClock.ticks;
        gLastFrameCount = gFrameCounter;
        gFrameCounter = 0;
    }
    EGSDisplayDraw();
}
