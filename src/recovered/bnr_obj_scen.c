#include "sf/recovered.h"

/* OBJ_SCEN.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_scen_* section symbols. */

/* AUTHORED name: OBJ_SCEN.BNR +0x0560 (no SYPHON.MAP symbol). Sets module flag +0x11D8 and stores a camera-chain value minus 0xB6 at +0x1398 (module statics via the $s7 module base, --module-base-symbols); bal caller +0x644. */
void OBJ_SCEN_0560(void)
{
    extern uint8_t *D_80131728;
    extern uint8_t OBJ_SCEN_D_11D8;
    extern int32_t OBJ_SCEN_D_1398;
    int32_t v = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(D_80131728 + 8) + 0xC) + 0x14);
    OBJ_SCEN_D_11D8 = 1;
    OBJ_SCEN_D_1398 = v - 0xB6;
}

/* AUTHORED name: OBJ_SCEN.BNR +0x05A0 (no SYPHON.MAP symbol). Stores 1 and count-1 into module statics +0x11E2/+0x11E0 ($s7 base). No in-module reference (no bal, s7 pointer or data word); closed CFG between the jr ra of +0x560 and its own jr ra. */
void OBJ_SCEN_05A0(int32_t count)
{
    extern int16_t OBJ_SCEN_D_11E0;
    extern int16_t OBJ_SCEN_D_11E2;
    OBJ_SCEN_D_11E2 = 1;
    OBJ_SCEN_D_11E0 = count - 1;
}
