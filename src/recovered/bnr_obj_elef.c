#include "sf/recovered.h"

/* OBJ_ELEF.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_elef_* section symbols. */

/* AUTHORED name: OBJ_ELEF.BNR +0x0594 (no SYPHON.MAP symbol). Plays songs -1 and 58; bal caller +0x110. */
void OBJ_ELEF_0594(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    ObjectPlaySong(a, b, 0, 0, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, 0, 58, gobj, 0);
}

/* AUTHORED name: OBJ_ELEF.BNR +0x0618 (no SYPHON.MAP symbol). Stops song 58 and plays song 59; bal caller +0x500. */
void OBJ_ELEF_0618(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    ObjectStopSong(a, b, 1, 0, 58);
    ObjectPlaySong(a, b, 2, 0, 59, gobj, 0);
}

/* AUTHORED name: OBJ_ELEF.BNR +0x04B0 (no SYPHON.MAP symbol). Elevator door arrival: songs via +0x618, ElevatorDoorSetInfo, messages 36 and 1; s7-relative callback pointer at +0x11C. */
void OBJ_ELEF_04B0(int32_t id)
{
    extern void OBJ_ELEF_0618(uint8_t *gobj, int32_t a, int32_t b);
    extern void ElevatorDoorSetInfo(SfAddress door, SfAddress info, int32_t id);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    OBJ_ELEF_0618(0, gameObjectsInfo[id * 76 + 0x2A], *(int16_t *)(gameObjectsInfo + id * 76 + 0x4A));
    ElevatorDoorSetInfo(*(SfAddress *)(gobj + 4), *(SfAddress *)(gameObjectsInfo + id * 76 + 0x30), id);
    SysPostMessage(36, 3, id, *(SfAddress *)(gobj + 4), 0, 0, 0, 0);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)id | 0x150000, 0, 0, 0);
}

/* AUTHORED name: OBJ_ELEF.BNR +0x034C (no SYPHON.MAP symbol). Opens or closes the matching elevator door (flag 0x20) and its paired door, posting message 16 on open; bal callers +0xA0, +0x264. */
void OBJ_ELEF_034C(int32_t source, int32_t id, uint8_t open)
{
    extern uint8_t *ObjectMatchToRefIDByCatID(int32_t ref, int32_t category);
    extern uint8_t ObjectMatchTwoToRefID(int32_t ref, int32_t kind, int32_t *id, int16_t *other, int32_t flag);
    extern uint8_t *gameObjectsModelInfo;
    uint8_t *gobj;
    int16_t other;
    int32_t ref;
    gobj = ObjectMatchToRefIDByCatID((int16_t)id, 13);
    if (gobj != 0) {
        if (open)
            gobj[0] &= ~0x20;
        else
            gobj[0] |= 0x20;
    }
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4) == 0
        && (ref = *(int32_t *)(gameObjectsInfo + id * 76 + 0x30)) != -1
        && ObjectMatchTwoToRefID(ref, gameObjectsInfo[id * 76 + 0x2A], &id, &other, 0)) {
        gobj = ObjectMatchToRefIDByCatID(other, 13);
        if (gobj != 0) {
            if (open) {
                gobj[0] &= ~0x20;
                SysPostMessage(16, 5, source, *(int16_t *)(gobj + 2), source, 0, 0, 0);
            } else {
                gobj[0] |= 0x20;
            }
        }
    }
}
