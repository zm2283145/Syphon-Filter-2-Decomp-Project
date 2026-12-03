#include "sf/recovered.h"

int LevelGameObjectIsInvisibleClass(int16_t id)
{
    extern uint8_t *gameObjectsInfo;

    switch (gameObjectsInfo[id * 76 + 42]) {
    case 6: case 7: case 23: case 30: case 34: case 61: case 68: case 69:
    case 74: case 75: case 80: case 81: case 91: case 127:
        return 1;
    default:
        return 0;
    }
}
