#include "sf/recovered.h"

int32_t LevelGetGameObjectStartPosition(int32_t index, int32_t *position)
{
    extern int32_t gLevelGameObjCount;
    extern uint8_t *gameObjectsInfo_l __asm__("gameObjectsInfo");
    int32_t *start;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    start = (int32_t *)((uint32_t)(index * 76) + (uint32_t)gameObjectsInfo_l + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
    return 1;
}
