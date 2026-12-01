#include "sf/recovered.h"

int32_t EGSDeviceGraphicsSetColorMode(uint32_t mode)
{
    return EGSDeviceGraphicsReInit((int16_t)sf2_graphics_dimensions.width,
                                  (int16_t)sf2_graphics_dimensions.height, mode);
}

uint32_t EGSDeviceGraphicsGetColorMode(uint32_t *output)
{
    *output = sf2_graphics_color_mode;
    return 0;
}

int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height)
{
    return EGSDeviceGraphicsReInit(width, height, sf2_graphics_color_mode);
}

uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width, uint16_t *height)
{
    *width = sf2_graphics_dimensions.width;
    *height = sf2_graphics_dimensions.height;
    return 0;
}
