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

/* AUTHORED name: OBJ_DOOR.BNR +0x0950 (no SYPHON.MAP symbol). Door side test: sign of the object's offset along the door frame's z axis sets or clears flag 0x40; bal callers +0x374, +0x3DC. */
void OBJ_DOOR_0950(uint8_t *door, int32_t id)
{
    struct V4 { int32_t x, y, z, pad; };
    struct DoorFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; };
    struct DoorFrame *frame;
    int32_t axis[3];
    int32_t origin[3];
    struct V4 pos;
    frame = *(struct DoorFrame **)(*(uint8_t **)(door + 8) + 0xC);
    axis[0] = frame->m[0][2];
    axis[1] = frame->m[1][2];
    axis[2] = frame->m[2][2];
    axis[1] = -axis[1];
    origin[0] = frame->t[0];
    origin[1] = frame->t[1];
    origin[2] = frame->t[2];
    origin[1] = -origin[1];
    pos = **(struct V4 **)((uint8_t *)(uintptr_t)gGobjArray[id] + 0xC);
    if ((pos.x - origin[0]) * axis[0] + (pos.z - origin[2]) * axis[2] > 0)
        door[0] &= ~0x40;
    else
        door[0] |= 0x40;
}
