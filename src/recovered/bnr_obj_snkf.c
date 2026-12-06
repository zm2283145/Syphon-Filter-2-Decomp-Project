#include "sf/recovered.h"

/* OBJ_SNKF.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_snkf_* section symbols. */

/* AUTHORED name: OBJ_SNKF.BNR +0x01C4 (no SYPHON.MAP symbol). Mission-failed timer callback; s7-relative pointer passed to SysExeTickQueueTimer at +0x290. */
void OBJ_SNKF_01C4(void)
{
    extern int8_t InitGlobal_8011F5A0;
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed(InitGlobal_8011F5A0, -1, 0);
}
