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
