#include "sf/recovered.h"

void InterfaceForceOff(uint32_t first, uint32_t second)
{
    extern uint32_t gInterface[];
    extern void InterfaceAnimate(uint32_t);
    int *timers = (int *)(first + 36);
    int i;
    if (!first) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceForceOff(gInterface[i], second);
        }
        return;
    }
    for (i = 0; i < 12; i++, timers++) {
        if (*timers > 0)
            *timers = 1;
    }
    InterfaceSetMode(first, 0);
    InterfaceAnimate(first);
    InterfaceAnimate(first);
    if (second) {
        InterfaceSetMode(first, 11);
        InterfaceAnimate(first);
        *(int *)(first + 80) = 11;
        InterfaceAnimate(first);
    }
}
