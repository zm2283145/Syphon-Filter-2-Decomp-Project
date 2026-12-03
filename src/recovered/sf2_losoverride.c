#include "sf/recovered.h"

void LOSOverride(int *position, int value)
{
    extern int mLosOverride[];
    if (position) {
        mLosOverride[0] = position[0];
        mLosOverride[1] = position[1];
        mLosOverride[2] = position[2];
    }
    mLosOverride[3] = value;
}
