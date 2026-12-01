#include "sf/recovered.h"

int32_t GetHighestSetState(const uint8_t *flags, int32_t count)
{
    int32_t index = count - 1;
    while (index >= 0) {
        uint32_t address = (uint32_t)(uintptr_t)flags;
        int32_t bit = index;
        int32_t word_index;
        int32_t bit_index;
        if (address & 3u) {
            bit += (address & 3u) << 3;
            address &= ~3u;
        }
        word_index = bit >> 5;
        bit_index = bit & 31;
        if (((const uint32_t *)(uintptr_t)address)[word_index] &
            (1 << bit_index))
            return index;
        --index;
    }
    return -1;
}
