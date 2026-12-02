#include "sf/recovered.h"

void iRemoveWindows(void)
{
    extern uint8_t *mData;
    int32_t index;

    for (index = 0; index < 7; index++) {
        int32_t value = ((int32_t *)(mData + 0x8004))[index];
        if (value != -1)
            TextRemoveWindowNow((uint32_t)value);
        if (index != 0)
            ((int32_t *)(mData + 0x8004))[index] = -1;
    }
}
