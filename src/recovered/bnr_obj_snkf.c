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
    extern void OBJ_SNKF_01F0(uint8_t delayed);
    if (!((D_8012F634[slot * 9] >> 6) & 1)) {
        if (!gLevelAlerted)
            OBJ_SNKF_01F0(1);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)id | 0x160000, 0, 0, 0);
    }
}

/* AUTHORED name: OBJ_SNKF.BNR +0x01F0 (no SYPHON.MAP symbol). Raises the level alert and fails the mission now or via the +0x1C4 timer callback ($s7-relative pointer); bal callers +0x120, +0x3A0, +0x440. */
void OBJ_SNKF_01F0(uint8_t delayed)
{
    extern int16_t gSneakFailObjID;
    extern uint8_t gLevelAlerted;
    extern int8_t InitGlobal_8011F5A0;
    extern void LevelSetMidiFlag(int32_t flag);
    extern void npcSetLevelAlert(void);
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    extern void OBJ_SNKF_01C4(void);
    int32_t sound = *(int16_t *)(gameObjectsInfo + gSneakFailObjID * 76 + 0x4A);
    gLevelAlerted = 1;
    ObjectStartAmbientSoundCheck(0x50, sound, 0, 0, 0);
    LevelSetMidiFlag(1);
    npcSetLevelAlert();
    if (InitGlobal_8011F5A0 != -1) {
        if (!delayed)
            LevelMissionFailed(InitGlobal_8011F5A0, -1, 0);
        else
            SysExeTickQueueTimer(OBJ_SNKF_01C4, 3, 0);
    }
}
