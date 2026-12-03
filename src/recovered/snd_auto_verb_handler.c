/* snd_AutoVerbHandler (989snd, SYPHON.MAP): steps the reverb depth toward the event's target. gcc-2.8.1-psx. */
#include "sf/recovered.h"
int32_t snd_AutoVerbHandler(uint8_t *event)
{
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    int16_t depth;
    if (*(int16_t *)(event + 0x14) == 10)
        depth = gReverbDepthL + *(int16_t *)(event + 0x18);
    else
        depth = gReverbDepthR + *(int16_t *)(event + 0x18);
    if ((*(int16_t *)(event + 0x18) > 0 && (int16_t)depth > *(int16_t *)(event + 0x1e)) ||
        (*(int16_t *)(event + 0x18) < 0 && (int16_t)depth < *(int16_t *)(event + 0x1e)))
        depth = *(uint16_t *)(event + 0x1e);
    if (*(int16_t *)(event + 0x14) == 10)
        snd_SetReverbDepth((int16_t)depth, gReverbDepthR);
    else
        snd_SetReverbDepth(gReverbDepthL, (int16_t)depth);
    return (int16_t)depth == *(int16_t *)(event + 0x1e);
}
