#include "sf/recovered.h"

int32_t InitFunction_0304C(void)
{
    extern int16_t menuId_8012B02C;
    switch (menuId_8012B02C) {
    case 0:
        return 0x1F0;
    case 7:
        return 0x1C8;
    case 9:
    case 40:
        return 0x1B8;
    default:
        return 0x188;
    }
}
