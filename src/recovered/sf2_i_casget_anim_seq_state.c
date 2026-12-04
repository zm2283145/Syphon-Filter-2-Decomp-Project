#include "sf/recovered.h"

/* iCASGetAnimSeqState: SYPHON.MAP name (ported from the SF3 main-a match) (332 bytes in both games). Picks the state of a CAS animation
 * sequence for a gobj: scans the sequence's entries (20 bytes each, gCASAnimSeqList[seq +2], count seq +9) whose
 * state bit (+2) is set in the gobj's state bits (+16), whose priority (+12) is not above the best so far, whose
 * owner (+0, >0) matches cas[1], and which are not the empty template; returns the best entry's state (0 if none). */
int32_t iCASGetAnimSeqState(uint8_t *gobj, uint8_t *seq, uint8_t *cas)
{
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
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
    extern uint8_t *gCASAnimSeqList[];
    uint32_t best = 255;
    int32_t state = -1;
    int32_t i;
    uint8_t *e;
    int32_t n = seq[9];

    for (i = 0; i < n; i++) {
        e = gCASAnimSeqList[*(int16_t *)(seq + 2)] + i * 20;
        if (!iBitArrayTestBits(*(uint32_t **)(gobj + 16), *(int16_t *)(e + 2)))
            continue;
        if (e[12] > best)
            continue;
        if (*(int16_t *)e >= 0 && *(int16_t *)e != 0 && *(int16_t *)e != cas[1])
            continue;
        if (*(uint16_t *)(e + 6) == 0xFFFF && e[8] == 255 && e[13] == 0 && *(uint16_t *)(e + 14) == 0
            && *(int16_t *)(e + 16) == -1 && e[18] == 0)
            continue;
        best = e[12];
        state = *(int16_t *)(e + 2);
    }
    return state != -1 ? state : 0;
}