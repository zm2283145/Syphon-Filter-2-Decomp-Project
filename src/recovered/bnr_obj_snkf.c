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

/* AUTHORED name: OBJ_SNKF.BNR +0x03EC (no SYPHON.MAP symbol). Raises the alert (via +0x1F0) and posts message 1 unless the slot flag is set; bal caller +0xAC. */
void OBJ_SNKF_03EC(int32_t id, int16_t slot)
{
    extern uint32_t D_8012F634[];
    extern uint8_t gLevelAlerted;
    extern void OBJ_SNKF_01F0(int32_t alert);
    if (!((D_8012F634[slot * 9] >> 6) & 1)) {
        if (!gLevelAlerted)
            OBJ_SNKF_01F0(1);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)id | 0x160000, 0, 0, 0);
    }
}
