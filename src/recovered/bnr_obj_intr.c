#include "sf/recovered.h"

/* OBJ_INTR.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_intr_* section symbols. */

/* AUTHORED name: OBJ_INTR.BNR +0x0D74 (no SYPHON.MAP symbol). Posts message 17 when the use string is listed and flag 0x20 is clear; bal callers +0xAC8, +0xAEC. */
void OBJ_INTR_0D74(uint8_t *user, uint8_t *used)
{
    extern uint8_t UseStringAlreadyInList(int32_t a, int32_t b);
    if (UseStringAlreadyInList(*(int16_t *)(user + 2), *(int16_t *)(used + 2)) && !(used[0] & 0x20))
        SysPostMessage(17, 5, *(int16_t *)(user + 2), *(int16_t *)(used + 2),
                       *(int16_t *)(user + 2), 0, 0, 0);
}
