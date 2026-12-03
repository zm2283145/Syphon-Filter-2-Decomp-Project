#include "sf/recovered.h"

void checkEndOfStreamCallback(void)
{
    uint8_t result[8];
    uint8_t position[4];
    if (CdControl(16, 0, result) == 1) {
        position[0] = result[0];
        position[1] = result[1];
        position[2] = result[2];
        if (CdPosToInt(position) > *(int *)(gStreamFilePointer + 8) - 12)
            EGSFileStreamPause(1);
    }
}
