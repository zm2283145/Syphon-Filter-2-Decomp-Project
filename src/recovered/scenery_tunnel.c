#include "sf/recovered.h"

/* gTunnelMode and gTunnelCount are SF2 prototype SYPHON.MAP counterpart names
 * (16-bit cells). They are declared as byte objects so the matching linker
 * accepts their half-word (non-word) alignment; stores go through 16-bit views. */

void TunnelScenery(int32_t count)
{
    extern uint8_t gTunnelMode;

    extern uint8_t gTunnelCount;
    *(int16_t *)&gTunnelMode = 1;
    *(int16_t *)&gTunnelCount = count - 1;
}
