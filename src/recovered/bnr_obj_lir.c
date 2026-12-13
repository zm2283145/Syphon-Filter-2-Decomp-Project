#include "sf/recovered.h"

/* OBJ_LIR.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_lir_* section symbols. */

/* AUTHORED name: OBJ_LIR.BNR +0x0198 (no SYPHON.MAP symbol). LIR light toggle helper */
void OBJ_LIR_0198(uint8_t *gobj, int32_t msg)
{
    extern void sf_func_80047650(uint8_t *gobj, int32_t on);
    extern void sf_func_80041AF0(uint8_t *info, int32_t on, int32_t a, int32_t b);
    int32_t on = gobj[0] & 0x10;
    int32_t two = gobj[0] & 2;
    if ((on && !two) || (!on && two)) {
    if (msg == 0x3E)
        sf_func_80047650(gobj, on);
    else {
        gobj[0] ^= 2;
        sf_func_80041AF0(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 4, on, 0x1800, 0x5A0);
    }    }
}

/* AUTHORED name: OBJ_LIR.BNR +0x0000 (no SYPHON.MAP symbol). LIR message dispatcher */
void OBJ_LIR_0000(uint8_t *msg)
{
    extern uint8_t *D_8011F59C;
    extern void OBJ_LIR_0198(uint8_t *gobj, int32_t kind);
    extern void sf_func_80160610(uint8_t *gobj, int32_t kind);
    extern void sf_func_80160804(uint8_t *gobj);
    uint8_t *gobj = (uint8_t *)gGobjArray[*(int32_t *)(msg + 8)];
    int32_t type = *(uint16_t *)msg;
    int32_t kind = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 0x2A];
    if (type == 5) {
        if (!(gobj[0] & 0x40)) {
            gobj[0] |= 0x40;
            OBJ_LIR_0198(gobj, kind);
        }
    } else if (type == 4) {
        if (gobj[0] & 0x40) {
            gobj[0] &= ~0x40;
            OBJ_LIR_0198(gobj, kind);
        }
    } else if (type == 16) {
        if (!(gobj[0] & 0x10)) {
            gobj[0] |= 0x10;
            if ((gobj[0] & 0x40) ||
                !**(uint8_t **)(D_8011F59C + *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76) * 20 + 4))
                OBJ_LIR_0198(gobj, kind);
        }
    } else if (type == 17) {
        if (gobj[0] & 0x10) {
            gobj[0] &= ~0x10;
            if ((gobj[0] & 0x40) ||
                !**(uint8_t **)(D_8011F59C + *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76) * 20 + 4))
                OBJ_LIR_0198(gobj, kind);
        }
    } else if (type == 2) {
        if (kind == 0x3E)
            sf_func_80160610(gobj, kind);
        else
            sf_func_80160804(gobj);
    }
}
