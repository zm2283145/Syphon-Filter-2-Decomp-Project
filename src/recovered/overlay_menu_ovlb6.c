#include "sf/recovered.h"

/* MENU overlay routines (agent ovl-b), round 6. Name from SYPHON.MAP; the
 * nested inline tagged bit-field test is an authored reconstruction. */

uint8_t iWeaponChangeAllowed(void)
{
    extern SfAddress gPlayerInfo;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    uint32_t *cas = (uint32_t *)((SfAddress *)gPlayerInfo)[4];
    uint8_t mode = ((uint8_t *)cas)[12];
    if ((mode == 1 || mode == 2) && mode != 8
        && !testBit(cas, 12)
        && !testBit(cas, 13)
        && !testBit(cas, 11)
        && !(cas[2] & 0x80))
        return 1;
    return 0;
}