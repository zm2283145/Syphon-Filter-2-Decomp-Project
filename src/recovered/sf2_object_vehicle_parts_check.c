#include "sf/recovered.h"

int ObjectVehiclePartsCheck(unsigned char *object, int event)
{
    int result = 0;
    int type = object[0x26];
    if (type == 14 || type == 4)
        result = 1;
    else if ((unsigned int)(event - 32) < 2 && *(short *)(gameObjectsInfo + *(short *)(object + 2) * 76 + 0x4a) == 0)
        result = 1;
    return result;
}
