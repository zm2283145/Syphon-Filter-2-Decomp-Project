#include "sf/recovered.h"

void PlayerOpenDoorCASAnimCB(short gobj, int event)
{
    extern void UseGetObjIDFromMsgID(int, int *, int);
    int object;
    if (event == 48) {
        UseGetObjIDFromMsgID(gobj, &object, 22);
        if (object != -1)
            SysPostMessage(22, 4, gobj, object, 0, 0, 0, 0);
    }
}
