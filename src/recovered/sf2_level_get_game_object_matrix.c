#include "sf/recovered.h"

int32_t LevelGetGameObjectMatrix(int32_t index, void *output)
{
    struct matrix32 { uint32_t w[8]; };
    struct record76 { uint32_t definition; struct matrix32 matrix; uint8_t rest[40]; };
    extern int32_t gLevelGameObjCount;
    int32_t result;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    else {
        result = 1;
        *(struct matrix32 *)output = ((const struct record76 *)gameObjectsInfo)[index].matrix;
    }
    return result;
}
