#include "sf/recovered.h"

/* OBJ_PART.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_part_* section symbols. */

/* AUTHORED name: OBJ_PART.BNR +0x0000 (no SYPHON.MAP symbol). PART message dispatcher */
void OBJ_PART_0000(uint8_t *msg)
{
    extern uint8_t D_8011F828;
    extern int16_t D_8011F6B0;
    extern void sf_func_80077388(int32_t a, int32_t on);
    extern void sf_func_801621C0(uint8_t *info, int32_t value, int32_t kind);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t kind = gameObjectsInfo[value * 76 + 0x2A];
    if (type == 16) {
        if (!(info[0x24] & 4)) {
            int32_t obj;
            info[0x24] |= 4;
            obj = *(int32_t *)(msg + 0x10);
            D_8011F828 = 0;
            sf_func_80077388(obj, 1);
        }
    } else if (type == 17) {
        if (info[0x24] & 4) {
            info[0x24] &= ~4;
            if (D_8011F6B0 != -1)
                SysPostMessage(0x19, 5, D_8011F6B0, D_8011F6B0, 0, 0, 0, 0);
            sf_func_80077388(*(int32_t *)(msg + 0x10), 0);
        }
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        info[0x24] = **(int32_t **)(msg + 0xC);
        if (info[0x24] & 4)
            info[0x24] &= ~4;
    } else if (type == 2)
        sf_func_801621C0(info, value, kind);
}
