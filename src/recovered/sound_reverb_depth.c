#include "sf/recovered.h"

extern void sf_auto_reverb_call_view(int32_t first, int32_t second, uint32_t third);

void SysSoundSetReverbDepth(uint32_t depth, uint32_t value)
{
    sf_auto_reverb_call_view((int16_t)depth, (int16_t)(value * 60u), 3);
}
