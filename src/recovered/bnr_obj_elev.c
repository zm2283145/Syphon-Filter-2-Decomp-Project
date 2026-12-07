#include "sf/recovered.h"

/* OBJ_ELEV.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_elev_* section symbols. */

/* AUTHORED name: OBJ_ELEV.BNR +0x0748 (no SYPHON.MAP symbol). Posts message 36 and clears flag 2; bal callers +0x690, +0x6C4. */
void OBJ_ELEV_0748(uint8_t *gobj, int32_t to)
{
    SysPostMessage(36, 5, *(int16_t *)(gobj + 2), to, 0, 0, 0, 0);
    gobj[0] &= ~2;
}

/* AUTHORED name: OBJ_ELEV.BNR +0x07A0 (no SYPHON.MAP symbol). Posts message 35 and sets flag 2; bal callers +0x6B4, +0x820. */
void OBJ_ELEV_07A0(uint8_t *gobj, int32_t to)
{
    SysPostMessage(35, 5, *(int16_t *)(gobj + 2), to, 0, 0, 0, 0);
    gobj[0] |= 2;
}

/* AUTHORED name: OBJ_ELEV.BNR +0x07F8 (no SYPHON.MAP symbol). Calls +0x7A0, sets anim flag 0x40, calls +0x86C; bal caller +0x344. */
void OBJ_ELEV_07F8(uint8_t *gobj, int32_t a, int32_t b, int32_t to)
{
    extern void OBJ_ELEV_07A0(uint8_t *gobj, int32_t to);
    extern void OBJ_ELEV_086C(uint8_t *gobj, int32_t a, int32_t b, int32_t to);
    OBJ_ELEV_07A0(gobj, to);
    (*(uint8_t **)(gobj + 8))[10] |= 0x40;
    OBJ_ELEV_086C(gobj, a, b, to);
}

/* AUTHORED name: OBJ_ELEV.BNR +0x090C (no SYPHON.MAP symbol). Same body as OBJ_ELEF_0594; bal caller +0x8C4. */
void OBJ_ELEV_090C(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    ObjectPlaySong(a, b, 0, 0, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, 0, 58, gobj, 0);
}

/* AUTHORED name: OBJ_ELEV.BNR +0x0990 (no SYPHON.MAP symbol). Same body as OBJ_ELEF_0618; bal caller +0x720. */
void OBJ_ELEV_0990(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    ObjectStopSong(a, b, 1, 0, 58);
    ObjectPlaySong(a, b, 2, 0, 59, gobj, 0);
}

/* AUTHORED name: OBJ_ELEV.BNR +0x05C8 (no SYPHON.MAP symbol). Elevator path step: message 9 while moving, arrival/departure via +0x748/+0x7A0, stop handling and message 1 at the end via +0x990; bal callers +0xC4, +0x8E4. */
void OBJ_ELEV_05C8(uint8_t *gobj, int32_t a, int32_t b, int32_t to)
{
    extern uint32_t gExeTick;
    extern uint8_t gPathData_80114010[];
    extern void PathHandleEx(uint8_t *gobj, void *path, int32_t a, int32_t b, int32_t c, int32_t d, uint8_t *done);
    extern void OBJ_ELEV_0748(uint8_t *gobj, int32_t to);
    extern void OBJ_ELEV_07A0(uint8_t *gobj, int32_t to);
    extern void OBJ_ELEV_0990(uint8_t *gobj, int32_t a, int32_t b);
    uint8_t done;
    int32_t waiting;
    if (gobj[0] & 8) {
        PathHandleEx(gobj, gPathData_80114010, 1, 0, -1, -1, &done);
        if (!done) {
            SysPostMessage(9, 4, to, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            waiting = *(uint32_t *)(gobj + 4) >= gExeTick;
            if (!waiting) {
                if (gobj[0] & 2)
                    OBJ_ELEV_0748(gobj, to);
            } else if (!(*(uint32_t *)gobj & 0x82)) {
                OBJ_ELEV_07A0(gobj, to);
            }
        } else {
            OBJ_ELEV_0748(gobj, to);
            (*(uint8_t **)(gobj + 8))[0xA] &= ~0x40;
            gobj[0] &= ~0x88;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0x150000, 0, 0, 0);
            OBJ_ELEV_0990(gobj, a, b);
        }
    }
}

/* AUTHORED name: OBJ_ELEV.BNR +0x086C (no SYPHON.MAP symbol). Elevator helper */
void OBJ_ELEV_086C(uint8_t *gobj, int32_t a, int32_t b, int32_t to)
{
    extern void OBJ_ELEV_090C(uint8_t *gobj, int32_t a, int32_t b);
    extern void OBJ_ELEV_05C8(uint8_t *gobj, int32_t a, int32_t b, int32_t to);
    int32_t v[3];
    int32_t *p = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14);
    v[0] = p[0];
    v[1] = p[1];
    v[2] = p[2];
    v[1] = -v[1];
    OBJ_ELEV_090C(gobj, a, b);
    gobj[0] |= 8;
    OBJ_ELEV_05C8(gobj, a, b, to);
}
