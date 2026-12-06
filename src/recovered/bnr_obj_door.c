#include "sf/recovered.h"

/* OBJ_DOOR.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_door_* section symbols. */

/* AUTHORED name: OBJ_DOOR.BNR +0x0A58 (no SYPHON.MAP symbol). Door songs by state flag 2; bal callers +0x2A8, +0x588. */
void OBJ_DOOR_0A58(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    if (!(gobj[0] & 2))
        ObjectPlaySong(a, b, 0, 0, 4, gobj, 0);
    else
        ObjectPlaySong(a, b, 0, -1, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, -1, -1, gobj, 0);
}

/* AUTHORED name: OBJ_DOOR.BNR +0x0B04 (no SYPHON.MAP symbol). Posts message 1 and swaps the door songs; bal caller +0x8CC. */
void OBJ_DOOR_0B04(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    ObjectStopSong(a, b, 1, -1, -1);
    ObjectPlaySong(a, b, 2, -1, -1, gobj, 0);
}
