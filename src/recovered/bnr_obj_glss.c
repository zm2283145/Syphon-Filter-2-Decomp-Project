#include "sf/recovered.h"

/* OBJ_GLSS.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_glss_* section symbols. */

/* AUTHORED name: OBJ_GLSS.BNR +0x04B4 (no SYPHON.MAP symbol). Damage state by kind (41 sets detail 3); bal caller +0x404. */
void OBJ_GLSS_04B4(uint8_t *gobj, int32_t kind)
{
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    if (kind != 41) {
        uint8_t *anim = *(uint8_t **)(gobj + 8);
        if (!(anim[10] & 8))
            gobj[0x27] |= 2;
        else
            EGSAnimShowDetailDef(anim);
    } else {
        *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | 0x300;
        gobj[0x27] |= 2;
    }
}

/* AUTHORED name: OBJ_GLSS.BNR +0x0844 (no SYPHON.MAP symbol). Destroys the associated kind-64 object; bal caller +0x414. */
void OBJ_GLSS_0844(uint8_t *gobj)
{
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    if (index != -1 && gameObjectsInfo[index * 76 + 0x2A] == 64)
        DamageGOBJDestroy((uint8_t *)(uintptr_t)gGobjArray[index], 0, 18);
}
