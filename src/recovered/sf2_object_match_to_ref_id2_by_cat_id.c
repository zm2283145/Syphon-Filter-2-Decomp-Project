#include "sf/recovered.h"

int ObjectMatchToRefID2ByCatID(int ref, int category, int *out)
{
    extern int gLevelGameObjCount;
    extern int LevelGameObjectIsInvisibleClass(short);
    int i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!(unsigned char)LevelGameObjectIsInvisibleClass(i)) {
            uint8_t *gobj = (uint8_t *)gGobjArray[i];
            if (gobj && category == gobj[38] && *(short *)(gameObjectsInfo + i * 76 + 72) == ref) {
                *out = i;
                return 1;
            }
        }
    }
    *out = ref;
    return 0;
}
