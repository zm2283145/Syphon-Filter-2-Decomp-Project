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

/* AUTHORED name: OBJ_SNKF.BNR +0x02B0 (no SYPHON.MAP symbol). Sneak fail when a player hits a qualifying object: interface message (module string +0x4B0 'SNEAK FAILED BECAUSE OF EXPLODING OBJECT.' via the $s7 base), alert via +0x1F0, message 1; bal caller +0xE0. */
void OBJ_SNKF_02B0(int16_t id, int16_t source)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gLevelAlerted;
    extern int32_t D_8012A64C;
    extern char OBJ_SNKF_D_04B0[];
    extern void InterfaceMessage(int32_t window, char *text, int32_t flag);
    extern void OBJ_SNKF_01F0(uint8_t delayed);
    uint8_t *gobj;
    int32_t kind;
    gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    kind = gameObjectsInfo[id * 76 + 0x2A];
    if (source == *(int16_t *)(gPlayerInfo + 2)
        || (gMultiPlayerFlag && source == *(int16_t *)(sf_gPlayer2Info + 2))) {
        if ((uint32_t)(kind - 0x7B) < 2 || gobj[0x26] == 7 || gobj[0x26] == 0x11 || kind == 0x27) {
            if (!gLevelAlerted) {
                InterfaceMessage(D_8012A64C, OBJ_SNKF_D_04B0, 0);
                OBJ_SNKF_01F0(0);
            }
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)source | 0x160000, 0, 0, 0);
        }
    }
}

/* AUTHORED name: OBJ_SNKF.BNR +0x0000 (no SYPHON.MAP symbol). SNKF message dispatcher: sets and clears the object-info active bit on messages 0x10/0x11 and runs the per-state helpers. */
void OBJ_SNKF_0000(uint8_t *msg)
{
    extern uint8_t D_8011F5BC;
    extern int16_t D_8011F62C;
    extern void sf_func_801617A0(uint8_t *info, int32_t value);
    extern void OBJ_SNKF_01F0(int32_t a);
    extern void OBJ_SNKF_02B0(int32_t a, int32_t b);
    extern void OBJ_SNKF_03EC(int32_t a, int32_t b);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    if (type == 0x10) {
        if (!(info[0x24] & 2))
            info[0x24] |= 2;
    } else if (type == 0x11) {
        if (info[0x24] & 2)
            info[0x24] &= ~2;
    } else if (type == 6) {
        if (info[0x24] & 2)
            OBJ_SNKF_03EC(*(int16_t *)(msg + 4), *(int16_t *)(msg + 0xC));
    } else if (type == 0xC) {
        if (info[0x24] & 2)
            OBJ_SNKF_02B0(*(int16_t *)(msg + 0xC), *(int16_t *)(msg + 4));
    } else if (type == 0x12) {
        if (!D_8011F5BC && (info[0x24] & 2))
            OBJ_SNKF_01F0(0);
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        info[0x24] = **(int32_t **)(msg + 0xC) ^ 2;
        SysPostMessage(!(info[0x24] & 2) ? 0x10 : 0x11, 5, D_8011F62C, D_8011F62C, 0, 0, 0, 0);
    } else if (type == 2)
        sf_func_801617A0(info, value);
}
