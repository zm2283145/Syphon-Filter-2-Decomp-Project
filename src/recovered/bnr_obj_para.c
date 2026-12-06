#include "sf/recovered.h"

/* OBJ_PARA.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_para_* section symbols. */

/* AUTHORED name: OBJ_PARA.BNR +0x01BC (no SYPHON.MAP symbol). Clears two MAIN globals; bal caller +0x2358. */
void OBJ_PARA_01BC(void)
{
    extern int32_t D_8011F67C;
    extern int32_t D_8011F644;
    D_8011F67C = 0;
    D_8011F644 = 0;
}

/* AUTHORED name: OBJ_PARA.BNR +0x02A8 (no SYPHON.MAP symbol). Sets the chute state (low 7 bits) and its frame from mChuteStateFrames; bal callers +0x1F0, +0x28C, +0x37C. */
void OBJ_PARA_02A8(uint8_t *chute, int32_t state)
{
    extern int32_t mChuteStateFrames[];
    chute[1] = (chute[1] & 0x80) | (state & 0x7F);
    chute[0] = mChuteStateFrames[state];
}

/* AUTHORED name: OBJ_PARA.BNR +0x29F4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0E54; bal callers +0x19DC, +0x1AB0, +0x2598. */
void OBJ_PARA_29F4(uint8_t *gobj, SfOffset4 *out)
{
    *out = *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 0x130);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2A24 (no SYPHON.MAP symbol). Returns data+0x124; bal caller +0x1A80. */
int32_t OBJ_PARA_2A24(uint8_t *gobj)
{
    return *(int32_t *)(*(uint8_t **)(gobj + 12) + 0x124);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2A38 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0E84; bal caller +0x1A0C. */
int32_t OBJ_PARA_2A38(uint8_t *gobj)
{
    uint8_t *data = *(uint8_t **)(gobj + 12);
    return *(int32_t *)(data + 0x128) >= *(int32_t *)(data + 0x140);
}
