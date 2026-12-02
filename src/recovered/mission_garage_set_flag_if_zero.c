#include "sf/recovered.h"

void SF2Mission_GarageSetFlagIfZero(const uint8_t *input)
{
    const uint8_t *state = (const uint8_t *)(uintptr_t)*(const SfAddress *)(input + 28);
    if (state[18] == 0) {
        extern uint8_t SF2Mission_GarageFlag;
        SF2Mission_GarageFlag = 1;
    }
}
