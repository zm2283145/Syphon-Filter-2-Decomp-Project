#include "sf/recovered.h"

/* OBJ_SCAM.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_scam_* section symbols. */

/* AUTHORED name: OBJ_SCAM.BNR +0x0CC8 (no SYPHON.MAP symbol). Posts message 17 when the use string is already listed; bal callers +0xB58, +0xB7C. */
void OBJ_SCAM_0CC8(uint8_t *user, uint8_t *used)
{
    extern uint8_t UseStringAlreadyInList(int32_t a, int32_t b);
    if (UseStringAlreadyInList(*(int16_t *)(user + 2), *(int16_t *)(used + 2)))
        SysPostMessage(17, 5, *(int16_t *)(user + 2), *(int16_t *)(used + 2),
                       *(int16_t *)(user + 2), 0, 0, 0);
}
