#include "sf/recovered.h"

int npcRequestKneel(uint8_t *obj)
{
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
    extern uint8_t npcGrenadeLandedCheck;
    extern void CASRequestAction(int, int);
    uint8_t *bits = *(uint8_t **)(obj + 16);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    int result = 0;

    if (!iBitArrayTest(8, (uint32_t *)bits) && npc[22] == 0
        && (*(int *)(*(uint8_t **)(npc + 8) + 36) & 0x1f0000) == 0
        && bits[12] != 2 && npc[19] >= 11 && !npcGrenadeLandedCheck
        && !(*(int *)npc & 0x4000) && **(short **)(obj + 20) >= 0) {
        CASRequestAction(*(short *)(obj + 2), 11);
        result = 1;
        npc[22] = 100;
        *(int *)npc |= 0x4000;
    }
    return result;
}
