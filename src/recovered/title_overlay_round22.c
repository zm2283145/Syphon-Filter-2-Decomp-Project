#include "sf/recovered.h"

void iModifyMpBool(int32_t *entries, int32_t enabled)
{
    extern void TextSetStringIntensity(int32_t string, int32_t red,
                                       int32_t green, int32_t blue);
    if (enabled) {
        TextSetStringIntensity(entries[0], 0x37, 0x41, 0x64);
        TextSetStringIntensity(entries[1], 0xB4, 0xB4, 0xF0);
    } else {
        TextSetStringIntensity(entries[0], 0xB4, 0xB4, 0xF0);
        TextSetStringIntensity(entries[1], 0x37, 0x41, 0x64);
    }
}
