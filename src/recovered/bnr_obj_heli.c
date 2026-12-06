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
uint8_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_HELI_16F0(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_HELI_16F0(gobj, mode, 0);
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_HELI.BNR +0x0870 (no SYPHON.MAP symbol). Path index step: next index (or -1 at the end) or the entry's signed byte; bal caller +0xB7C. */
int32_t OBJ_HELI_0870(uint8_t *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index == *(int32_t *)path - 1)
            return -1;
        return index + 1;
    case 2:
        return *(int8_t *)(path + index * 12 + 8);
    }
    return -1;
}

/* AUTHORED name: OBJ_HELI.BNR +0x19D8 (no SYPHON.MAP symbol). Starts the small or medium fire sound once (via +0x18E4); bal callers +0x220, +0x7AC, +0x1B30, +0x1FB0. */
void OBJ_HELI_19D8(uint8_t *gobj)
{
    extern uint8_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectMedFireSndStart(uint8_t *gobj);
    if (OBJ_HELI_18E4(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(gobj);
            else
                ObjectMedFireSndStart(gobj);
        }
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1A40 (no SYPHON.MAP symbol). Stops the small or medium fire sound once (via +0x1924); bal callers +0x2B4, +0x1F84. */
void OBJ_HELI_1A40(uint8_t *gobj)
{
    extern uint8_t OBJ_HELI_1924(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    if (OBJ_HELI_1924(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(gobj);
            else
                ObjectMedFireSndStop(gobj);
        }
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x0568 (no SYPHON.MAP symbol). Destroys the referenced object when it is alive and not the caller; bal callers +0x790, +0x7A4. */
void OBJ_HELI_0568(uint8_t *attacker, uint8_t *gobj, int32_t unused, int32_t ref)
{
    extern uint8_t *ObjectMatchToRefID(int32_t id, int16_t ref);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    uint8_t *target = ObjectMatchToRefID(*(int16_t *)(gobj + 2), ref);
    if (*(int16_t *)(target + 2) != *(int16_t *)(gobj + 2)
        && *(int16_t *)(*(uint8_t **)(target + 0x18) + 8) > 0)
        DamageGOBJDestroy(target, attacker, 16);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1C08 (no SYPHON.MAP symbol). Moving-object kill of a player (gNotKilledByMovingObject bookkeeping); bal caller +0x318. */
void OBJ_HELI_1C08(uint8_t *attacker, uint8_t *gobj)
{
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t D_8011F68C;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    if (gNotKilledByMovingObject) {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            gNotKilledByMovingObject = 0;
            if (D_8011F68C)
                D_8011F68C = 2;
        }
        DamageGOBJDestroy(gobj, attacker, 18);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x07D4 (no SYPHON.MAP symbol). Path point fetch by mode (pointer table or inline 12-byte entries); bal callers +0xBA0, +0xBB4, +0xD18. */
void OBJ_HELI_07D4(uint8_t *path, int32_t mode, int32_t index, int32_t *out)
{
    switch (mode) {
    case 1:
        out[0] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8);
        out[1] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 2);
        out[2] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 4);
        break;
    case 2:
        out[0] = *(int16_t *)(path + index * 12);
        out[1] = *(int16_t *)(path + index * 12 + 2);
        out[2] = *(int16_t *)(path + index * 12 + 4);
        break;
    }
}
