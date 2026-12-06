#include "sf/recovered.h"

/* OBJ_HELI.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_heli_* section symbols. */

/* AUTHORED name: OBJ_HELI.BNR +0x0E54 (no SYPHON.MAP symbol). Copies the 16-byte block at data+0x130 to out; bal callers +0x9F8, +0xF1C. */
void OBJ_HELI_0E54(uint8_t *gobj, SfOffset4 *out)
{
    *out = *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 0x130);
}

/* AUTHORED name: OBJ_HELI.BNR +0x0E84 (no SYPHON.MAP symbol). data+0x128 >= data+0x140; bal caller +0x122C. */
int32_t OBJ_HELI_0E84(uint8_t *gobj)
{
    uint8_t *data = *(uint8_t **)(gobj + 12);
    return *(int32_t *)(data + 0x128) >= *(int32_t *)(data + 0x140);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1668 (no SYPHON.MAP symbol). State nibble of word +4 clamped to 1 unless forced; bal callers +0x1748, +0x1950. */
int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force)
{
    int32_t state = (*(uint32_t *)(gobj + 4) & 0xF000) >> 12;
    if (!force && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && state >= 2)
        state = 1;
    return state;
}

/* AUTHORED name: OBJ_HELI.BNR +0x16AC (no SYPHON.MAP symbol). ParticleFireMove or ParticleFireShow by the fifth argument; bal callers +0x182C, +0x18AC. */
void OBJ_HELI_16AC(int32_t index, int32_t *position, int32_t value, int32_t mode, uint8_t move)
{
    extern void ParticleFireMove(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    if (move)
        ParticleFireMove(index, position, value, mode);
    else
        ParticleFireShow(index, position, value, mode);
}

/* AUTHORED name: OBJ_HELI.BNR +0x18E4 (no SYPHON.MAP symbol). Sets flag 0x10 once and calls +0x16F0; bal caller +0x19E8. */
int32_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_HELI_16F0(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_HELI_16F0(gobj, mode, 0);
        return 1;
    }
    return 0;
}
