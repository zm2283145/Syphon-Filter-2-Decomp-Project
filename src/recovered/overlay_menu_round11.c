#include "sf/recovered.h"

int32_t MenuFunction_04014(void)
{
    extern uint8_t menuByteTable_8014B0E0[];
    extern uint32_t mainWordTable_801140E4[];
    int32_t index;
    for (index = 0; index < 9; ++index) {
        if (menuByteTable_8014B0E0[index] != mainWordTable_801140E4[index])
            return 1;
    }
    return 0;
}
