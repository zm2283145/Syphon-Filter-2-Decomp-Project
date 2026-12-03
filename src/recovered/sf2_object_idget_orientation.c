#include "sf/recovered.h"

void ObjectIDGetOrientation(short id, int *out)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *gameObjectsModelInfo;
    extern void objIDGetInitOrientation(short, int *);
    short *f;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(short *)(gPlayerInfo[1].gobj + 2))
        || **(uint8_t **)(gameObjectsModelInfo + *(int *)(gameObjectsInfo + id * 76) * 20 + 4)) {
        f = *(short **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        out[0] = f[2];
        out[1] = f[5];
        out[2] = f[8];
        out[1] = -out[1];
    } else {
        objIDGetInitOrientation(id, out);
    }
}
