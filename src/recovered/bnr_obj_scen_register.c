#include "sf/recovered.h"

/* OBJ_SCEN +0x390 mirrors RegisterScenery in MAIN, but uses module-local
 * scenery state and distinct external addresses in the retail BNR. */
void OBJ_SCEN_0390(uint8_t *gobj)
{
    extern SfSceneryObjectInfo *D_80122098;
    extern int32_t OBJ_SCEN_D_11FC;
    extern uint8_t OBJ_SCEN_D_11D8;
    extern int16_t OBJ_SCEN_D_11DC;
    extern uint16_t OBJ_SCEN_D_11DE;
    extern int16_t OBJ_SCEN_D_11E2;
    extern uint16_t OBJ_SCEN_D_11DA;
    extern int32_t OBJ_SCEN_D_11D4;
    extern uint8_t *OBJ_SCEN_D_13D8[];
    extern SfAddress OBJ_SCEN_D_13A0[];
    extern uint8_t *OBJ_SCEN_D_11EC[];
    extern uint16_t D_801228C0;
    extern void scenCallee_8002D9A4(void);
    extern void scenCallee_80013640(SfAddress, uint32_t, uint32_t);
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 16);
    int32_t kind = D_80122098[id].kind_28;
    int32_t i;

    if (id < OBJ_SCEN_D_11FC) {
        OBJ_SCEN_D_11D8 = 1;
    }
    OBJ_SCEN_D_11FC = *(int16_t *)(gobj + 2);
    if (OBJ_SCEN_D_11D8) {
        OBJ_SCEN_D_11DC = 0;
        OBJ_SCEN_D_11DE = 0;
        OBJ_SCEN_D_11E2 = 0;
        OBJ_SCEN_D_11DA = 0;
        OBJ_SCEN_D_11D4 = 0;
        OBJ_SCEN_D_11D8 = 0;
    }
    for (i = 0; i < OBJ_SCEN_D_11DA; i++) {
        if (OBJ_SCEN_D_13D8[i] == model) {
            return;
        }
    }
    if (i == 0) {
        D_801228C0 = *(uint16_t *)(gobj + 2);
        scenCallee_80013640((SfAddress)(uintptr_t)scenCallee_8002D9A4, 4, ((SfSceneryGobjId *)gobj)->id_02);
    }
    if (kind != 0 && kind < 4) {
        OBJ_SCEN_D_11EC[kind] = model;
        *(uint32_t *)(model + 40) |= 0x80000;
    } else {
        OBJ_SCEN_D_13D8[OBJ_SCEN_D_11DA++] = model;
        OBJ_SCEN_D_13A0[OBJ_SCEN_D_11DE++] = *(SfAddress *)(gobj + 8);
    }
    gobj[39] |= 2;
    *(uint32_t *)(model + 40) |= 0x40000;
}
