#include "sf/recovered.h"

int32_t InterfaceSetRadarWorldRadius(int32_t radius)
{
    int32_t divisor = (int32_t)((uint32_t)radius << 5);
    int32_t horizontal = 98304 / divisor;
    int32_t vertical = -81920 / divisor;
    sf2_radar_scales[0] = (int16_t)horizontal;
    sf2_radar_scales[1] = (int16_t)vertical;
    return vertical;
}
