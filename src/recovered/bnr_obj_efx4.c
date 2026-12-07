#include "sf/recovered.h"

/* OBJ_EFX4.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_efx4_* section symbols. */

/* AUTHORED name: OBJ_EFX4.BNR +0x0000 (no SYPHON.MAP symbol). EFX4 message dispatcher */
void OBJ_EFX4_0000(uint8_t *msg)
{
    extern uint8_t *gPlayerInfo;
    extern void sf_func_80048160(int32_t id, int32_t kind);
    extern void sf_func_80036FF4(int32_t a, int32_t on);
    extern void sf_func_8015F6D8(uint8_t *info, int32_t value);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t type;
    int32_t value;
    uint8_t *info = ObjInfo(*(int32_t *)(msg + 8));
    value = *(int32_t *)(msg + 8);
    type = *(uint16_t *)msg;
    if (type == 16) {
        int32_t mode = *(int16_t *)(gameObjectsInfo + value * 76 + 0x4A);
        int32_t h;
        sf_func_80048160(value, gameObjectsInfo[value * 76 + 0x2A]);
        h = *(int32_t *)(*(uint8_t **)(gGobjArray[*(int32_t *)(msg + 0xC)] + 0x20) + 0xE0);
        if (mode == 2)
            sf_func_80036FF4(h, 1);
        else
            sf_func_80036FF4(h, 0);
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        info[0x24] = **(int32_t **)(msg + 0xC);
        if (info[0x24] & 0x20)
            SysPostMessage(0x10, 3, value, value, *(int16_t *)(gPlayerInfo + 2), 0, 0, 0);
    } else if (type == 2)
        sf_func_8015F6D8(info, value);
}
