#include "sf/recovered.h"

/* CobjAddBulletCollisionBoxGobj/CobjAddWindowGobj: SYPHON.MAP names (incl. gCobjDummySector_Gobj); ported from SF3 main-b; the window flag is computed into a uint8_t local before the stores. Compiled with gcc-2.7.2-psx. */

int32_t CobjAddBulletCollisionBoxGobj(SfAddress gobj, uint8_t box, SfAddress data, uint8_t window)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern int32_t iCobjAdd(void *info, uint8_t *list);
    struct {
        SfAddress gobj;
        uint8_t kind;
        uint8_t box;
        uint8_t flags;
        uint8_t pad;
        uint8_t used;
        uint8_t pad2[3];
        SfAddress data;
        SfAddress next;
    } info;
    info.gobj = gobj;
    info.box = box;
    { uint8_t f = (window != 0) << 1; info.kind = 2; info.flags = f; }
    info.pad = 0;
    info.data = data;
    info.used = 0;
    info.next = 0;
    iCobjAdd(&info, gCobjDummySector_Gobj + 0x2C);
    return 1;
}

int32_t CobjAddWindowGobj(SfAddress gobj, uint8_t box, SfAddress data, uint8_t window)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern int32_t iCobjAdd(void *info, uint8_t *list);
    struct {
        SfAddress gobj;
        uint8_t kind;
        uint8_t box;
        uint8_t flags;
        uint8_t pad;
        uint8_t used;
        uint8_t pad2[3];
        SfAddress data;
        SfAddress next;
    } info;
    info.gobj = gobj;
    info.box = box;
    { uint8_t f = (window != 0) << 1; info.kind = 2; info.flags = f; }
    info.pad = 0;
    info.data = data;
    info.used = 0;
    info.next = 0;
    iCobjAdd(&info, gCobjDummySector_Gobj + 0x30);
    return 1;
}
