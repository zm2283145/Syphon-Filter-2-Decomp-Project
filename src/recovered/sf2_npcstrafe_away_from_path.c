#include "sf/recovered.h"

void NPCStrafeAwayFromPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int, int, int);
    extern void NPCNavigateActionPath(uint8_t *);
    extern void npcForceReload(uint8_t *);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int32_t flags;

    if (*(int16_t *)(state + 40) == 32766) {
        ai[20] = state[60];
        state[60] = ai[18];
        ai[18] = ai[20];
        NPCDeltaToPathPoint(pathInfo, npc, ai[18], (uint32_t *)(state + 16));
        npcMovementGobjSetPathEndPoints(npc, state[60], ai[18], 0);
        *(int16_t *)(state + 40) = 32767;
        *(int32_t *)ai |= 0x400;
        flags = *(int32_t *)(state + 36);
        pointActionMoveMode = 8;
        state[56] = 0;
        flags |= 0x1f0000;
        *(int32_t *)(state + 36) = flags;
    } else if (!(*(int32_t *)ai & 0x400)) {
        flags = *(int32_t *)(state + 36);
        state[56] = 0;
        pointActionMoveMode = 8;
        flags |= 0x1f0000;
        *(int32_t *)(state + 36) = flags;
        NPCNavigateActionPath(npc);
        if (*(int16_t *)(state + 40) <= 0) {
            *(int32_t *)(state + 36) &= ~0x1f0000;
            *(int32_t *)(state + 16) = -*(int32_t *)(state + 16);
            *(int32_t *)(state + 24) = -*(int32_t *)(state + 24);
            state[60] = ai[18];
            *(int32_t *)ai |= 0x400;
            npcForceReload(npc);
        }
    }
}