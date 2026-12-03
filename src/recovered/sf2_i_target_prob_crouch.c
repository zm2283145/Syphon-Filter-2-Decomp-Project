#include "sf/recovered.h"

void iTargetProbCrouch(uint8_t *gobj)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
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
    uint8_t *state = *(uint8_t **)(gobj + 20);
    uint8_t *target = (uint8_t *)gGobjArray[*(short *)state];
    *(short *)(state + 52) = 0;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        if (!iBitArrayTest(20, *(uint32_t **)(gobj + 16)) || !iBitArrayTest(1, *(uint32_t **)(gobj + 16)))
            return;
    } else {
        if (target != gPlayerInfo[0].gobj && target != gPlayerInfo[1].gobj)
            return;
        if ((*(uint8_t **)(target + 16))[12] != 2)
            return;
    }
    *(short *)(state + 52) = *(short *)(*(uint8_t **)(state + 28) + 44);
}
