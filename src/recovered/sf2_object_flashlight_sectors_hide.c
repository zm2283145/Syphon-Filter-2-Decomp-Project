#include "sf/recovered.h"

void ObjectFlashlightSectorsHide(uint8_t *obj)
{
    extern int gNumSectors;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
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
    uint32_t *sectors = (uint32_t *)(obj + 64);
    int i;
    for (i = 0; i < gNumSectors; i++) {
        if (iBitArrayTest(i, sectors))
            EGSDisplayFlashlightSector(obj, i, 0);
    }
}

