#include "sf/recovered.h"

void ObjectClearBlinkingRadar(int id)
{
    extern void ObjectRadarRemove(int);
    unsigned char *object = (unsigned char *)gGobjArray[id];
    int flags = object[0x27];
    int type = object[0x26];
    object[0x27] = flags & ~0x20;
    if (type != 2 && type != 17)
        object[0x27] = flags & ~0x30;
    if (**(int **)(object + 8))
        ObjectRadarRemove(id);
}
