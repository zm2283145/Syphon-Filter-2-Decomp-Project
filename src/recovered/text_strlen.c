#include "sf/recovered.h"

uint32_t Textstrlen(const uint8_t *text)
{
    uint32_t c = *text;
    uint32_t count = 0;
    if (c == 0)
        return 0;
    do {
        if ((uint8_t)c != ' ' && (c - 9u) >= 2u && (uint8_t)c != '\r')
            ++count;
        ++text;
        c = *text;
    } while (c != 0);
    return count;
}
