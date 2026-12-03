#include "sf/recovered.h"

void NPCGoFromSafePoint(uint8_t *obj)
{
    extern uint8_t gPlayerInfo[];
    extern uint8_t *pathInfo;
    extern short pointActionMoveMode;
    extern void NPCDeltaToPathPoint_l(uint8_t *path, uint8_t *obj, int point, int32_t *delta) __asm__("NPCDeltaToPathPoint");
    extern void npcMovementGobjSetPathEndPoints_l(uint8_t *, int, int, int) __asm__("npcMovementGobjSetPathEndPoints");
    extern void NPCNavigateActionPath_l(uint8_t *) __asm__("NPCNavigateActionPath");
    uint8_t *npc = *(uint8_t **)(obj + 28);
    uint8_t *move = *(uint8_t **)(npc + 8);

    if (*(short *)(move + 40) == 32766) {
        if (**(int16_t **)(*(uint8_t **)gPlayerInfo + 20) != *(int16_t *)(obj + 2)
            && (*(int32_t *)(gPlayerInfo + 516) == 0 || !((*(uint8_t **)(obj + 8))[8] & 0x40))) {
            if (npc[20] != 255) {
                npc[20] = move[60];
                move[60] = npc[18];
                npc[18] = npc[20];
                pointActionMoveMode = 6;
                NPCDeltaToPathPoint_l(pathInfo, obj, npc[18], (int32_t *)(move + 16));
                npcMovementGobjSetPathEndPoints_l(obj, move[60], npc[18], 0);
            }
            *(short *)(move + 40) = 32767;
            npc[22] = 0;
        } else if (*(int32_t *)(npc + 4) & 0x2000) {
            npc[18] = npc[20];
        }
    } else if (!(*(int32_t *)npc & 0x400)) {
        if (npc[20] != 255) {
            pointActionMoveMode = 8;
            NPCNavigateActionPath_l(obj);
        }
        if (*(short *)(move + 40) <= 0) {
            *(int32_t *)(move + 16) = -*(int32_t *)(move + 16);
            *(int32_t *)(move + 24) = -*(int32_t *)(move + 24);
            move[60] = npc[18];
        }
    }
}
