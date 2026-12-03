#include "sf/recovered.h"

void ssSndSetReverb(uint32_t depth, uint32_t value)
{
    SysSoundSetReverbDepth((uint16_t)depth, value);
}
