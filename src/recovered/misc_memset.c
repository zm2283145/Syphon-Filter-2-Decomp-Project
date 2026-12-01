#include "sf/recovered.h"

void EGSMiscMemset(uint32_t *dest, uint32_t value, uint32_t size)
{
    register uint32_t *ptr __asm__("$4") = dest;
    register uint32_t byte __asm__("$5") = value & 0xff;
    {
        register uint32_t shifted8 __asm__("$2") = byte << 8;
        register uint32_t lo __asm__("$3") = byte | shifted8;
        register uint32_t shifted16 __asm__("$2") = byte << 16;
        register uint32_t shifted24 __asm__("$5") = byte << 24;
        register uint32_t hi __asm__("$2") = shifted16 | shifted24;
        register uint32_t fill __asm__("$3") = lo | hi;
        while (size >= 4) {
            *ptr++ = fill;
            size -= 4;
        }
    }
}
