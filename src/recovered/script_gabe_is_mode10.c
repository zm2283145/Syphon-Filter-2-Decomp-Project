#include "sf/recovered.h"

/* SF2 port of the SF3 main-b script condition (no SYPHON.MAP counterpart) (player state byte == 10); name is a guess. */

uint32_t ssGabeIsActionMode10(void)
{
    extern SfAddress gPlayerInfo;
    return *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 0x10u) + 0xcu) == 10;
}
