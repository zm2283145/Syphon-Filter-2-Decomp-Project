#include "sf/recovered.h"

void NPCWalkToPoint(uint8_t *gobj)
{
    extern int32_t pathInfo;
    extern short pointActionMoveMode;
    extern void NPCDeltaToPathPoint_l(int32_t path, uint8_t *gobj, int point, uint8_t *out) __asm__("NPCDeltaToPathPoint");
    extern void NPCNavigateActionPath(uint8_t *gobj);
    uint8_t *brain = *(uint8_t **)(gobj + 28);
    uint8_t *info = *(uint8_t **)(brain + 8);

    if (*(short *)(info + 40) == 0x7FFE) {
        int32_t flags;
        NPCDeltaToPathPoint_l(pathInfo, gobj, brain[18], info + 16);
        *(short *)(info + 40) = 0x7FFF;
        flags = *(int32_t *)brain;
        pointActionMoveMode = 6;
        *(int32_t *)brain = flags | 0x400;
    } else if (!(*(int32_t *)brain & 0x400)) {
        info[53] = 7;
        NPCNavigateActionPath(gobj);
    }
}
