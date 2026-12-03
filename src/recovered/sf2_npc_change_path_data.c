#include "sf/recovered.h"

void npcChangePathData(int32_t index, uint32_t data)
{
    extern struct SfGameObjectInfo76 {
        uint8_t unknown_00[0x2c];
        uint32_t path_data;
        uint8_t unknown_30[0x1c];
    } *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    extern uint32_t pathInfo;
    pathInfo = data;
    gameObjectsInfoFar[0][index].path_data = data;
}
