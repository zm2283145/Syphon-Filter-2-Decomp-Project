#include "sf/recovered.h"

/* NPCStrafeTowardPath: SYPHON.MAP name (ported from the SF3 main-a match) (276 bytes in both games). Point-action step that strafes an
 * NPC toward its path: on the first call (state +40 == 32766) takes the point-action link as current and target path
 * point (remembering the previous one at +60), marks the state started (32767), sets move mode 6, the path delta and
 * end points, and pauses the AI's own navigation (flag 0x400); afterwards keeps navigating (move mode 8) unless paused.
 * Always sets the 0x1F0000 movement bits (+36) and clears +56. */
void NPCStrafeTowardPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern int32_t getPointActionLink(uint8_t *path, uint8_t *npc);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *npc, int32_t from, int32_t to, int32_t flag);
    extern void NPCNavigateActionPath(uint8_t *npc);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *st = *(uint8_t **)(ai + 8);
    int32_t link;

    if (*(int16_t *)(st + 40) == 32766) {
        link = getPointActionLink(pathInfo, npc);
        st[60] = ai[18];
        ai[20] = ai[18] = link;
        ((int16_t *)st)[20] = 32767;
        pointActionMoveMode = 6;
        NPCDeltaToPathPoint(pathInfo, npc, link, (uint32_t *)(st + 16));
        npcMovementGobjSetPathEndPoints(npc, st[60], link, 0);
        ((int16_t *)st)[20] = 32767;
        {
            uint32_t flags = *(uint32_t *)ai;
            pointActionMoveMode = 6;
            *(uint32_t *)ai = flags | 0x400;
        }
    } else if (!(*(uint32_t *)ai & 0x400)) {
        pointActionMoveMode = 8;
        NPCNavigateActionPath(npc);
    }
    *(uint32_t *)(st + 36) |= 0x1F0000;
    st[56] = 0;
}