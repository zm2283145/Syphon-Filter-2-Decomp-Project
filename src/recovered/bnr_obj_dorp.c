#include "sf/recovered.h"

/* OBJ_DORP.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_dorp_* section symbols. */

/* AUTHORED name: OBJ_DORP.BNR +0x0BF4 (no SYPHON.MAP symbol). Anim flag 0x40 when flag 1 is set, then plays songs 0 and 1; bal caller +0x588. */
void OBJ_DORP_0BF4(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    if (gobj[0] & 1)
        (*(uint8_t **)(gobj + 8))[10] |= 0x40;
    ObjectPlaySong(a, b, 0, 0, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, 0, -1, gobj, 0);
}

/* AUTHORED name: OBJ_DORP.BNR +0x0CA4 (no SYPHON.MAP symbol). Posts message 1, clears anim flag 0x40 unless flag 1, swaps songs; bal caller +0xB2C. */
void OBJ_DORP_0CA4(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    if (!(gobj[0] & 1))
        (*(uint8_t **)(gobj + 8))[10] &= ~0x40;
    ObjectStopSong(a, b, 1, 0, -1);
    ObjectPlaySong(a, b, 2, 0, -1, gobj, 0);
}
