#include "sf/recovered.h"

int32_t iCollisionGobj2HotBoxes(uint8_t *gobj)
{
    typedef struct { int32_t v[4]; } SfVec4;
    typedef struct {
        uint16_t sector;
        int32_t mode;
        int8_t flag;
        SfAddress handler;
        int32_t pad10;
        SfVec4 pos;
        uint8_t *gobj;
        int32_t radius;
        int32_t player;
        uint8_t pad30[0x98 - 0x30];
        SfAddress handler2;
        int32_t pad9c;
        SfVec4 pos2;
        uint8_t *gobj2;
        int32_t radius2;
        uint8_t padb8[0x128 - 0xB8];
    } SfCobjRequest;
    extern SfAddress gPlayerInfo[];
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *, int32_t);
    extern void CobjHandleHotBoxXZ();
    extern void CobjHandleHotBox();
    extern void CobjLoop(SfCobjRequest *);
    SfVec4 v;
    SfCobjRequest req;
    SfCobjRequest *p = &req;
    int32_t player;
    if (gobj != (uint8_t *)gPlayerInfo[0]) {
        player = -1;
        if (gobj == (uint8_t *)gPlayerInfo[0x157])
            player = 1;
    } else
        player = 0;
    v = **(SfVec4 **)(gobj + 0xC);
    v.v[1] = FriendlyGobjGetReferenceY(gobj, 1) + 105;
    req.sector = *(uint16_t *)(**(uint8_t ***)&gPlayerInfo[player * 0x157 + 0x38] + 0x1A0);
    req.mode = 4;
    req.flag = 0;
    req.handler = (SfAddress)CobjHandleHotBoxXZ;
    req.pos = v;
    req.radius = 9600;
    req.gobj = gobj;
    req.player = player;
    req.handler2 = (SfAddress)CobjHandleHotBox;
    req.pos2 = v;
    req.gobj2 = gobj;
    req.radius2 = 2560;
    CobjLoop(p);
    return 0;
}
