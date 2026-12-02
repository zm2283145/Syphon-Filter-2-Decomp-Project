#include "sf/recovered.h"

void iMenuSelectSlider(uint8_t *widget, int32_t selected)
{
    uint32_t color = 0xC8826E;
    uint8_t *primitive;
    if (selected) {
        color = 0xF0B4B4;
    }
    primitive = widget;
    *(uint32_t *)(widget + 0xC) = color | 0x40000000u;
    selected = (selected == 0);
    if (selected) {
        widget[0xF] |= 2;
    } else {
        widget[0xF] &= 0xFD;
    }
    primitive += 0x18;
    *(uint32_t *)(primitive + 0xC) = color | 0x40000000u;
    primitive[0xF] |= 2;
    *(uint32_t *)(widget + 0x5C) = color | 0x28000000u;
    widget[0x3F] |= 2;
    if (selected) {
        widget[0x5F] |= 2;
    } else {
        widget[0x5F] &= 0xFD;
    }
}
