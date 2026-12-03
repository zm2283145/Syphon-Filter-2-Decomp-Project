#include "sf/recovered.h"

void SysExeTickQueueInit(void)
{
    extern int exeTickTimerList;
    extern struct { int a, b, c; } exeTickTimerArray[];
    int i;
    exeTickTimerList = 0;
    for (i = 0; i < 16; i++) {
        exeTickTimerArray[i].a = 0;
        exeTickTimerArray[i].b = 0;
        exeTickTimerArray[i].c = 0;
    }
}
