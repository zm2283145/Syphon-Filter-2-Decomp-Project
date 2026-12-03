#include "sf/recovered.h"

void iControllerResetVibrationInstructions(void)
{
    extern char mVibInstr[];
    int i;
    for (i = 0; i < 96; i += 16) {
        *(int *)(mVibInstr + i + 4) = 0;
        *(int *)(mVibInstr + i) = 0;
        *(int *)(mVibInstr + i + 8) = 0;
        *(int *)(mVibInstr + i + 12) = 0;
    }
}
