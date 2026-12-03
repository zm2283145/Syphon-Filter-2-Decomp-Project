#include "sf/recovered.h"

uint32_t ObjectNightVisionGetState(void)
{
    extern int16_t gNightVisionGobjID;
    int32_t id = gNightVisionGobjID;
    uint32_t state = 0;
    if (id != -1) {
        uint8_t *info = gameObjectsInfo + id * 76;
        state = info[0x24] & 2;
    }
    return state;
}
