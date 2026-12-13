#include "sf/recovered.h"

/* OBJ_LDET.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_ldet_* section symbols. */

/* AUTHORED name: OBJ_LDET.BNR +0x01F4 (no SYPHON.MAP symbol). Detector level test against the player's summed meters: message 1 and sneak-fail message 18 on the second trip, else arm/disarm; bal caller +0x80. */
void OBJ_LDET_01F4(uint8_t *obj)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t D_8011F66C;
    extern uint8_t D_8011F6A8;
    extern int16_t D_8011F678;
    extern int16_t gSneakFailObjID;
    int16_t *level;
    level = *(int16_t **)(*(uint8_t **)(gPlayerInfo + 8) + 0x1C);
    if (D_8011F66C < level[2] + level[3] + level[4]) {
        if (D_8011F6A8) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x1A0000, 0, 0, 0);
            if (gSneakFailObjID != -1)
                SysPostMessage(18, 5, D_8011F678, gSneakFailObjID, 0, 0, 0, 0);
            obj[0x24] &= ~4;
            obj[0x26] |= 2;
            return;
        }
        D_8011F6A8 = 1;
        obj[0x25] = 2;
    } else {
        D_8011F6A8 = 0;
        obj[0x25] = 5;
    }
}

/* AUTHORED name: OBJ_LDET.BNR +0x0000 (no SYPHON.MAP symbol). LDET message dispatcher: on kill (9) decrements the object-info counter, re-arms through OBJ_LDET_01F4 and posts the kill message. */
void OBJ_LDET_0000(uint8_t *msg)
{
    extern uint8_t D_8011F6A8;
    extern int16_t D_8011F678;
    extern int32_t D_8011F66C;
    extern void OBJ_LDET_01F4(uint8_t *info);
    extern void sf_func_801621C0(uint8_t *info, int32_t value, int32_t kind);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t type = *(uint16_t *)msg;
    if (type == 9) {
        if (info[0x24] & 4) {
            if (--info[0x25])
                OBJ_LDET_01F4(info);
            SysPostMessage(9, 3, value, value, 0, 0, 0, 0);
        }
    } else if (type == 0x10) {
        if (!(info[0x24] & 4)) {
            info[0x24] |= 4;
            D_8011F6A8 = 0;
            info[0x25] = 5;
            SysPostMessage(9, 3, value, value, 0, 0, 0, 0);
        }
    } else if (type == 0x11) {
        if (info[0x24] & 4)
            info[0x24] &= ~4;
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        int32_t v = **(int32_t **)(msg + 0xC);
        info[0x24] = v;
        if (v & 4) {
            info[0x24] = v & ~4;
            SysPostMessage(0x10, 5, value, value, 0, 0, 0, 0);
        }
    } else if (type == 2) {
        int32_t dist = *(int16_t *)(gameObjectsInfo + value * 76 + 0x4A);
        sf_func_801621C0(info, value, gameObjectsInfo[value * 76 + 0x2A]);
        D_8011F678 = value;
        if ((uint32_t)(dist - 1) < 0x2FFF)
            D_8011F66C = dist;
        else
            D_8011F66C = 4000;
    }
}
