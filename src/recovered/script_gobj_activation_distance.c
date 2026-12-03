#include "sf/recovered.h"

void ssGobjSetActivationDist(uint32_t index, uint32_t distance)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x25] = (uint8_t)distance;
}
