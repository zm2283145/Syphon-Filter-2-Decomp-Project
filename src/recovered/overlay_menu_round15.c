#include "sf/recovered.h"

int32_t MenuFunction_01F44(int32_t count)
{
    extern SfAddress menuState_8012A574;
    extern int32_t MenuCallee_80063818(SfAddress state, int32_t previous);
    int32_t previous = 0;
    SfAddress state = menuState_8012A574;
    while (count-- >= 0) {
        previous = MenuCallee_80063818(state, previous);
    }
    return previous;
}
