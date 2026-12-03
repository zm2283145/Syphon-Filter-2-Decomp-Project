#include "sf/recovered.h"

int iLevelObjectivesAreComplete(void)
{
    extern struct SfLevelObjectives {
        int count;
        unsigned char unknown_04[0x88];
        unsigned char pending[32];
    } mLevelObjectives;
    extern unsigned int *gObjectives;
    int unused[1];
    int count = mLevelObjectives.count;
    int i;
    for (i = 0; i < count; i++) {
        unsigned int *objectives = gObjectives;
        if (objectives && (objectives[1] & (1 << i)))
            continue;
        if (mLevelObjectives.pending[i])
            return 0;
    }
    return 1;
}

