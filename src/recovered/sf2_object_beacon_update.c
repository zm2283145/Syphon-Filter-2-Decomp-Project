#include "sf/recovered.h"

void ObjectBeaconUpdate(uint8_t *obj, unsigned char on)
{
    extern int ObjectMatchToRefID2ByCatID(int, int, int *);
    extern void ObjectBlinkingLightUpdateForShow(uint8_t *);
    int id;
    uint8_t *gobj;
    if (!(unsigned char)ObjectMatchToRefID2ByCatID(*(short *)(obj + 2), 4, &id))
        return;
    gobj = (uint8_t *)gGobjArray[id];
    if (on) {
        if (gobj[0] & 0x80)
            goto send;
        goto skip;
    } else {
        if (gobj[0] & 0x80)
            goto skip;
    }
send:
    SysPostMessage(18, 5, *(short *)(gobj + 2), *(short *)(gobj + 2), 0, 0, 0, 0);
skip:
    if ((obj[0] & 0x40) || **(int **)(obj + 8))
        ObjectBlinkingLightUpdateForShow(gobj);
}
