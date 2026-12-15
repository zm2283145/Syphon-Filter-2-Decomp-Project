#include "sf/recovered.h"

/* OBJ_PROP.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_prop_* section symbols. */

/* AUTHORED name: OBJ_PROP.BNR +0x0000 (no SYPHON.MAP symbol). PROP message dispatcher */
void OBJ_PROP_0000(uint8_t *msg)
{
    extern uint8_t D_80120900[];
    extern uint8_t *gPlayerInfo;
    extern void sf_func_80012CD4(uint8_t *list, uint8_t *node);
    extern void sf_func_80012D70(uint8_t *list, uint8_t *node);
    extern void sf_func_800974FC(uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern void sf_func_8009761C(uint8_t *gobj);
    extern void sf_func_8015BB50(int32_t id, int32_t a);
    uint8_t *gobj = (uint8_t *)gGobjArray[*(int32_t *)(msg + 8)];
    int32_t type = *(uint16_t *)msg;
    int32_t id = *(int16_t *)(gobj + 2);
    if (type == 0xF) {
        uint8_t *list = D_80120900;
        uint8_t *pl = gPlayerInfo;
        int32_t state = gobj[0];
        int32_t y;
        int32_t py = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(pl + 8) + 0xC) + 0x14);
        y = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14);
        if (state == 0 && !(rand() & 0xF)) {
            int32_t t;
            gobj[0] = 1;
            t = py - 10000;
            t = (state < t) ? t : 0;
            *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14) = t;
            sf_func_80012CD4(list, *(uint8_t **)(gobj + 8));
            sf_func_800974FC(gobj, 1, 0, 0);
        } else if (state == 1) {
            if (y >= 0x7FBD || py + 10000 < y) {
                gobj[0] = 0;
                sf_func_80012D70(list, *(uint8_t **)(gobj + 8));
                sf_func_8009761C(gobj);
            } else
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14) += gobj[1];
        }
        SysPostMessage(0xF, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    } else if (type == 2) {
        uint8_t v;
        sf_func_8015BB50(id, 0);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x10) + 0x28) |= 0x20000000;
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
        gobj[0] = 0;
        gobj[0x27] |= 2;
        v = (-30000 / *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x1C)) * 8;
        gobj[1] = v + v / 4;
        (*(uint8_t **)(gobj + 8))[0xA] |= 0x20;
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x10) + 0x28) |= 0x8000;
        SysPostMessage(0xF, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    }
}
