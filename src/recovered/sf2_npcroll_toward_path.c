#include "sf/recovered.h"

void NPCRollTowardPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern short pointActionMoveMode;
    extern int getPointActionLink(uint8_t *, uint8_t *);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int, int, int);
    extern void CASRequestAction(int, int);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int link;
    struct bits { unsigned int pad : 16; unsigned int flags : 5; };
    if (*(short *)(state + 40) == 32766) {
        link = getPointActionLink(pathInfo, npc);
        NPCDeltaToPathPoint(pathInfo, npc, link, (uint32_t *)(state + 16));
        npcMovementGobjSetPathEndPoints(npc, ai[18], link, 0);
        *(short *)(state + 40) = 32767;
        ai[20] = link | 0x80;
        *(int *)ai |= 0x400;
        pointActionMoveMode = 6;
        ((struct bits *)(state + 36))->flags = 0;
    } else if (!(*(int *)ai & 0x400)) {
        if (ai[20] & 0x80) {
            CASRequestAction(*(short *)(npc + 2), 46);
            ai[20] &= 0x7f;
        } else {
            *(short *)(state + 40) = 0;
        }
    }
}


