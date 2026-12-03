#include "sf/recovered.h"

int ObjectBeamSourceCanHaveLensFlare(int id)
{
    int type = gameObjectsInfo[id * 76 + 0x2a];
    int result = 0;
    if (type == 65 || type == 58 || type == 59 || type == 36)
        result = 1;
    return result;
}
