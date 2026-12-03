#include "sf/recovered.h"

void iWeaponShootCB(uint8_t *gobj)
{
    extern void CASRequestAction(int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    if (iBitArrayTest(8, *(uint32_t **)(gobj + 16))) {
        CASRequestAction(*(short *)(gobj + 2), 70);
        if ((*(int *)(*(uint8_t **)(gobj + 32) + 16) & 3) == 2 && *(int *)(*(uint8_t **)(gobj + 32) + 204) != 18)
            CASRequestAction(*(short *)(gobj + 2), 22);
    }
    *(int *)(*(uint8_t **)(gobj + 32) + 16) &= ~3;
}
