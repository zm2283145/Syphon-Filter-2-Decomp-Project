#include "sf/recovered.h"

void NPCRollAwayFromPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern short pointActionMoveMode;
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int, int, int);
    extern void CASRequestAction(int, int);
    struct bits { unsigned int pad : 16; unsigned int flags : 5; };
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);

    if (*(short *)(state + 40) == 32766) {
        NPCDeltaToPathPoint(pathInfo, npc, ai[18], (uint32_t *)(state + 16));
        npcMovementGobjSetPathEndPoints(npc, ai[20], ai[18], 0);
        *(short *)(state + 40) = 32767;
        *(int *)ai |= 0x400;
        pointActionMoveMode = 6;
        ((struct bits *)(state + 36))->flags = 0;
    } else if (!(*(int *)ai & 0x400)) {
        /* Bit-array test written in place (macro form): the bits pointer
           is loaded once and masked in its own register. */
        uint32_t *bits = *(uint32_t **)(npc + 16);
        int32_t index = 10;
        int32_t word;
        uint32_t mask;
        uint32_t tag;

        pointActionMoveMode = 6;
        tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        if (!(bits[word] & mask)) {
            if (ai[20] != ai[18]) {
                ai[20] = ai[18];
                CASRequestAction(*(short *)(npc + 2), 46);
            } else {
                *(short *)(state + 40) = 0;
            }
        }
    }
}
