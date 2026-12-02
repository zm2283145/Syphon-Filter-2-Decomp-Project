#include "sf/recovered.h"

int32_t MenuFunction_00B80(void)
{
    extern SfAddress menuState_8012A574;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012A574;
    SfAddress bits = state[4];
    int32_t bit = 0x24;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    return (word & mask) ? 2 : 1;
}
