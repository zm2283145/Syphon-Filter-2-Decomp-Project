#include "sf/recovered.h"

/* OBJ_NVIS.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_nvis_* section symbols. */

/* AUTHORED name: OBJ_NVIS.BNR +0x0000 (no SYPHON.MAP symbol). NVIS message dispatcher */
void OBJ_NVIS_0000(uint8_t *msg)
{
    extern int32_t gLevelGameObjCount;
    extern void sf_func_80160DA8(uint8_t *info, int32_t value);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t i;
    if (type == 16 || type == 17) {
        if (type == 16)
            info[0x24] |= 2;
        else
            info[0x24] &= ~2;
        for (i = 0; i < gLevelGameObjCount; i++) {
            uint8_t kind = gameObjectsInfo[i * 76 + 0x2A];
            if (kind == 0x3E || kind == 0x79 || kind == 0x45)
                SysPostMessage(msg[0], 5, value, i, 0, 0, 0, 0);
        }
    } else if (type == 2)
        sf_func_80160DA8(info, value);
}
