#include "sf/recovered.h"

/* OBJ_EFX2.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_efx2_* section symbols. */

/* AUTHORED name: OBJ_EFX2.BNR +0x0284 (no SYPHON.MAP symbol). EFX2 random-offset helper */
void OBJ_EFX2_0284(uint8_t *gobj)
{
    extern int rand(void);
    extern uint8_t *sf_func_80071F0C(int32_t *pos, int32_t a, int32_t color);
    int32_t v[3];
    int32_t *p;
    uint8_t *part;
    if ((gobj[0] & 0x40) && !(rand() & 7)) {
        p = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14);
        v[0] = p[0];
        v[1] = p[1];
        v[2] = p[2];
        v[1] = -v[1];
        {
            int32_t *pv = v;
            part = sf_func_80071F0C(pv, 0, (((rand() & 0x30) + 0xCF) << 16) | 0x9696);
        }
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x4A))
            *(uint32_t *)(part + 8) |= 0x8000;
    }
}
