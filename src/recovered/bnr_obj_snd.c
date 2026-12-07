#include "sf/recovered.h"

/* OBJ_SND.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_snd_* section symbols. */

/* AUTHORED name: OBJ_SND.BNR +0x0000 (no SYPHON.MAP symbol). SND message dispatcher */
void OBJ_SND_0000(uint8_t *msg)
{
    extern void sf_func_80043F24(int16_t id, int32_t *pos);
    extern void sf_func_80047548(void);
    extern void sf_func_800475AC(void);
    extern void sf_func_8008D21C(int32_t a, int32_t b, int32_t c, int32_t *pos);
    extern void sf_func_8008EAB8(int32_t a, int32_t b, int32_t c, int32_t *pos);
    extern void sf_func_8008D4B8(int32_t a, int32_t b);
    extern void sf_func_8008EAE8(int32_t a, int32_t b);
    extern void sf_func_80161850(uint8_t *info, int32_t value, int32_t kind);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t pos[3];
    int32_t *pp;
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t kind = gameObjectsInfo[value * 76 + 0x2A];
    if (type == 16) {
        if (!(info[0x24] & 2)) {
            info[0x24] |= 2;
            sf_func_80043F24(value, pos);
            pp = 0;
            if (kind == 6)
                pp = pos;
            if (kind != 0x14) {
                if (!info[0x25])
                    sf_func_8008D21C(info[0x26], *(int16_t *)(info + 0x28), 0, pp);
                else
                    sf_func_8008EAB8(info[0x26], *(int16_t *)(info + 0x28), 0, pp);
            } else
                sf_func_80047548();
        }
    } else if (type == 17) {
        if (info[0x24] & 2) {
            info[0x24] &= ~2;
            if (kind != 0x14) {
                if (!info[0x25])
                    sf_func_8008D4B8(info[0x26], *(int16_t *)(info + 0x28));
                else
                    sf_func_8008EAE8(info[0x26], *(int16_t *)(info + 0x28));
            } else
                sf_func_800475AC();
        }
    } else if (type == 0x27) {
        if (kind != 0x83)
            **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        if (kind != 0x83) {
            info[0x24] = **(int32_t **)(msg + 0xC) ^ 2;
            SysPostMessage(!(info[0x24] & 2) ? 0x10 : 0x11, 5, value, value, 0, 0, 0, 0);
        }
    } else if (type == 2)
        sf_func_80161850(info, value, kind);
}
