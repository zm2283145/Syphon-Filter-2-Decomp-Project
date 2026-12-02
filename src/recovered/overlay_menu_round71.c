#include "sf/recovered.h"

void iMenuChangeSlider(uint8_t *widget, int32_t amount)
{
    extern void MenuCallee_80057A98(uint8_t *item, int32_t x, uint32_t value,
                                     int32_t mode, int32_t option);
    int32_t position = *(int16_t *)(widget + 0x10) + amount;
    uint32_t packed = (position & 0xFFFF) | (*(int16_t *)(widget + 0x12) << 16);
    *(int16_t *)(widget + 0x14) = position;
    *(int16_t *)(widget + 0x2C) = position;
    MenuCallee_80057A98(widget + 0x30, 0, packed, 3, 1);
    MenuCallee_80057A98(widget + 0x50, 0, packed, 5, 2);
}
