#include "sf/recovered.h"

void *BulletTextureGet(unsigned int type)
{
    extern int gBulletTypeLookup[];
    extern struct { int w[11]; } gBulletTextureList[];
    int index;
    if (type < 26)
        index = gBulletTypeLookup[type];
    else
        index = 2;
    if (index)
        return &gBulletTextureList[index];
    return 0;
}
