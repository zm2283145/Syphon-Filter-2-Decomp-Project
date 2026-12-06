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
