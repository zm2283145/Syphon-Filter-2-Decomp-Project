#include "sf/recovered.h"

/* ssVarSetRandom: SYPHON.MAP name (retail 0x800B2318, 128 bytes): sets a script variable (bit 15
   selects the LEVEL script) to rand() % range through the inlined helper iSsVarSetRandom
   (sf/recovered.h). Ported from SF3 main-b. */

void ssVarSetRandom(uint32_t var, uint32_t range)
{
    iSsVarSetRandom(var, range);
}
