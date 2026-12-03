#include "sf/recovered.h"

uint8_t *ObjectMatchToRefIDByCatID(short ref, short category)
{
    extern int gLevelGameObjCount;
    extern int LevelGameObjectIsInvisibleClass(short);
    int i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!(unsigned char)LevelGameObjectIsInvisibleClass(i)) {
            uint8_t *gobj = (uint8_t *)gGobjArray[i];
            if (gobj && category == gobj[38] && *(int *)(gameObjectsInfo + i * 76 + 48) == ref)
                return gobj;
        }
    }
    return (uint8_t *)gGobjArray[ref];
}
