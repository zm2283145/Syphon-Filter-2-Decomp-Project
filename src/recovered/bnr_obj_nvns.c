#include "sf/recovered.h"

/* OBJ_NVNS.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_nvns_* section symbols. */

/* AUTHORED name: OBJ_NVNS.BNR +0x01E8 (no SYPHON.MAP symbol). NPC special string and its kind nibble; bal callers +0x30, +0x9C. */
void OBJ_NVNS_01E8(int32_t id, int32_t *kind, SfAddress *string)
{
    extern SfAddress NPCGetSpecialString(int32_t id, int32_t a);
    SfAddress text = NPCGetSpecialString(id, 0);
    int32_t value;
    *string = text;
    if (text) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
        uint8_t *npc = *(uint8_t **)(gobj + 0x1C);
        if (npc)
            value = (int32_t)(*(uint32_t *)(npc + 12) << 20) >> 28;
        else
            value = ((int32_t)(*(uint32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28) << 28) >> 28) + 5;
    } else
        value = -1;
    *kind = value;
}

/* AUTHORED name: OBJ_NVNS.BNR +0x0000 (no SYPHON.MAP symbol). NVNS message dispatcher: creates (5) and releases (4) the per-slot handles stored in D_801340D4. */
void OBJ_NVNS_0000(uint8_t *msg)
{
    extern int32_t D_801340D4[5];
    extern uint8_t D_8011F8D0;
    extern int32_t D_8012A64C;
    extern void OBJ_NVNS_01E8(int32_t id, int32_t *slot, int32_t *arg);
    extern int32_t sf_func_80061464(int32_t a, uint8_t *gobj, int32_t b, int32_t c);
    extern int32_t sf_func_800A7258(int32_t h);
    extern void sf_func_800A716C(int32_t h);
    extern void sf_func_80160DC4(uint8_t *info, int32_t value);
    int32_t type = *(uint16_t *)msg;
    if (type == 5) {
        int32_t slot, arg;
        int32_t id = *(int32_t *)(msg + 4);
        OBJ_NVNS_01E8(id, &slot, &arg);
        if (slot != -1)
            D_801340D4[slot] = sf_func_80061464(D_8012A64C, (uint8_t *)gGobjArray[id], arg, -1);
    } else if (type == 4) {
        int32_t slot, arg;
        OBJ_NVNS_01E8(*(int32_t *)(msg + 4), &slot, &arg);
        if (slot != -1 && D_801340D4[slot] != -1) {
            if (sf_func_800A7258(D_801340D4[slot]))
                sf_func_800A716C(D_801340D4[slot]);
            D_801340D4[slot] = -1;
        }
    } else if (type == 0x10) {
        D_8011F8D0 = 1;
    } else if (type == 0x11) {
        int32_t i;
        D_8011F8D0 = 0;
        for (i = 0; i < 5; i++) {
            if (D_801340D4[i] != -1) {
                if (sf_func_800A7258(D_801340D4[i]))
                    sf_func_800A716C(D_801340D4[i]);
                D_801340D4[i] = -1;
            }
        }
    } else if (type == 2) {
        int32_t value = *(int32_t *)(msg + 8);
        sf_func_80160DC4(gameObjectsInfo + (int16_t)value * 76, value);
    }
}
