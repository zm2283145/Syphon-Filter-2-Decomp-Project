#include "sf/recovered.h"

void PlayerEdgeGrabCASAnimCB(int16_t id, int anim, int frame)
{
    typedef struct { uint8_t data[128]; } EdgeGrabInfo;
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t gPlayerInfo[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoPul4[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoPul8[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoClimbA[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoShimL[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoShimR[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoIdle13[];
    extern void SysPlaySong_l(int a, int b, uint8_t *gobj, int d) __asm__("SysPlaySong");
    extern void CollisionGobjSetModeEdgeGrab_l(uint8_t *gobj, EdgeGrabInfo *info) __asm__("CollisionGobjSetModeEdgeGrab");
    uint8_t *gobj = gGobjArray_l[id];

    if (gobj != *(uint8_t **)gPlayerInfo && gobj != *(uint8_t **)(gPlayerInfo + 1372)) {
        return;
    }
    switch (anim) {
    case 26:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoPul4[frame]);
        break;
    case 27:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoPul8[frame]);
        break;
    case 28:
    case 94:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoClimbA[frame]);
        break;
    case 30:
        if ((*(uint8_t **)(gobj + 16))[12] == 8) {
            SysPlaySong_l(0, 10, gobj, 0);
            CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoShimL[frame]);
        }
        break;
    case 31:
        if ((*(uint8_t **)(gobj + 16))[12] == 8) {
            SysPlaySong_l(0, 10, gobj, 0);
            CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoShimR[frame]);
        }
        break;
    case 29:
    case 32:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoIdle13[frame]);
        break;
    }
}
