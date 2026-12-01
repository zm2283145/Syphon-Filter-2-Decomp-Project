#include "sf/recovered.h"

void SetDrawMove(SfDrawMove24View *packet,
                 const SfRectangleWords8View *rectangle, int32_t x, int32_t y)
{
    uint32_t length = 5;

    if (rectangle->rectangle.width == 0 || rectangle->rectangle.height == 0)
        length = 0;
    packet->word[0] = 0x01000000;
    packet->word[1] = 0x80000000;
    packet->length = length;
    packet->word[2] = rectangle->word[0];
    packet->word[3] = ((uint32_t)y << 16) | ((uint32_t)x & 0xFFFF);
    packet->word[4] = rectangle->word[1];
}
