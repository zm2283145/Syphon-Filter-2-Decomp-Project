#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), reverb. Names from SYPHON.MAP. */

void snd_SetReverbDepth(int16_t left, int16_t right)
{
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    extern uint32_t gAwaitingReverbChange;
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    gReverbDepthL = left;
    gReverbDepthR = right;
    if (gAwaitingReverbChange == 0)
        SpuSetReverbModeDepth(left, right);
}
