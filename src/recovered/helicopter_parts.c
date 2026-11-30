#include "sf/recovered.h"

uint32_t ObjectHelicopterPartsCheck(uint32_t unused, int32_t part)
{
    (void)unused;
    return part == 46 || part == 25;
}
