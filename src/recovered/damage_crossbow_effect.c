#include "sf/recovered.h"

void iDamageHandleCrossbowEffect(uint8_t *gobj, int32_t type, int32_t *effect)
{
    if ((gobj == 0 || (gobj[0x26] != 4 && gobj[0x26] != 0xE)) && type == 0x11) {
        int32_t e = *effect;
        if (e != 0xC && e != 0x10 && e != 3 && e != 0x13)
            *effect = 0xF;
    }
}
