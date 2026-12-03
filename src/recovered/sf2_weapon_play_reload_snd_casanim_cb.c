#include "sf/recovered.h"

void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void SysPlaySong(int, int, uint8_t *, int);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int type;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        type = *(int *)(*(uint8_t **)(gobj + 32) + 204);
    else
        type = *(unsigned short *)(gameObjectsInfo + *(short *)(gobj + 2) * 76 + 36) & 0x3f;
    if (type == 8) {
        if (empty)
            return;
        SysPlaySong(1, 6, gobj, 0);
    } else {
        SysPlaySong(1, 19, gobj, 0);
    }
}
