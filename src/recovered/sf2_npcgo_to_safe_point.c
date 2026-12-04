#include "sf/recovered.h"

/* NPCGoToSafePoint: SYPHON.MAP name (ported from the SF3 main-a match) (300 bytes in both games). Point-action step that sends an NPC to
 * a safe point: on the first call (state +40 == 32766) picks the point-action link (none: 255), records it as current
 * and target path point, marks the state started (32767), sets move mode 6 and the path end points; afterwards, unless
 * the AI is paused (flag 0x400), keeps navigating (move mode 8) while a target exists and, once the timer (+40) has run
 * out, requests action 11 (unless already in mode 2) and clears the next point. */
void NPCGoToSafePoint(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern int32_t getPointActionLink(uint8_t *path, uint8_t *npc);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *npc, int32_t from, int32_t to, int32_t flag);
    extern void NPCNavigateActionPath(uint8_t *npc);
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *st = *(uint8_t **)(ai + 8);
    int32_t link;

    if (*(int16_t *)(st + 40) == 32766) {
        link = getPointActionLink(pathInfo, npc);
        if (link == 255)
            return;
        ai[20] = ai[18] = link;
        ((int16_t *)st)[20] = 32767;
        pointActionMoveMode = 6;
        NPCDeltaToPathPoint(pathInfo, npc, link, (uint32_t *)(st + 16));
        npcMovementGobjSetPathEndPoints(npc, st[60], link, 0);
    } else if (!(*(uint32_t *)ai & 0x400)) {
        if (ai[20] != 255) {
            pointActionMoveMode = 8;
            NPCNavigateActionPath(npc);
        }
        if (*(int16_t *)(st + 40) <= 0) {
            if ((*(uint8_t **)(npc + 16))[12] != 2)
                CASRequestAction(*(int16_t *)(npc + 2), 11);
            ai[22] = 255;
        }
    }
}