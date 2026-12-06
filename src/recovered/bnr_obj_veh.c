#include "sf/recovered.h"

/* OBJ_VEH.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_veh_* section symbols. */

/* AUTHORED name: OBJ_VEH.BNR +0x0A34 (no SYPHON.MAP symbol). Sets flag 0x80 in byte +0x24; module-base (s7) relative callback pointer passed at +0x640. */
void OBJ_VEH_0A34(uint8_t *gobj)
{
    gobj[0x24] |= 0x80;
}

/* AUTHORED name: OBJ_VEH.BNR +0x0A48 (no SYPHON.MAP symbol). ObjectRemoveAndIgnoreBulletHoles wrapper; s7-relative callback pointer passed to ObjectHierarchialPartsProcessing at +0x5A0 and +0xE00. */
void OBJ_VEH_0A48(uint8_t *gobj)
{
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    ObjectRemoveAndIgnoreBulletHoles(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1EA4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1668; bal callers +0x1F84, +0x218C. */
int32_t OBJ_VEH_1EA4(uint8_t *gobj, int32_t force)
{
    int32_t state = (*(uint32_t *)(gobj + 4) & 0xF000) >> 12;
    if (!force && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && state >= 2)
        state = 1;
    return state;
}

/* AUTHORED name: OBJ_VEH.BNR +0x1EE8 (no SYPHON.MAP symbol). Same body as OBJ_HELI_16AC; bal callers +0x2068, +0x20E8. */
void OBJ_VEH_1EE8(int32_t index, int32_t *position, int32_t value, int32_t mode, uint8_t move)
{
    extern void ParticleFireMove(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    if (move)
        ParticleFireMove(index, position, value, mode);
    else
        ParticleFireShow(index, position, value, mode);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2120 (no SYPHON.MAP symbol). Same body as OBJ_HELI_18E4 (calls +0x1F2C); bal caller +0x2224. */
uint8_t OBJ_VEH_2120(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_VEH_1F2C(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_VEH_1F2C(gobj, mode, 0);
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_VEH.BNR +0x08C4 (no SYPHON.MAP symbol). Sets the detail nibble of word +4 and shows the anim detail; bal caller +0xC18. */
void OBJ_VEH_08C4(uint8_t *gobj, int32_t level)
{
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    uint8_t *anim;
    *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | ((level << 8) & 0xF00);
    anim = *(uint8_t **)(gobj + 8);
    if (anim[10] & 8)
        EGSAnimShowDetailDef(anim);
}

/* AUTHORED name: OBJ_VEH.BNR +0x09C8 (no SYPHON.MAP symbol). Parts predicate by kind; s7-relative callback pointer passed at +0x598 and +0xDF8. */
int32_t OBJ_VEH_09C8(uint8_t *gobj, int32_t kind)
{
    int32_t result = 0;
    if (kind == 37 || kind == 44
        || ((kind == 32 || kind == 33)
            && *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x4A) == 0))
        result = 1;
    return result;
}

/* AUTHORED name: OBJ_VEH.BNR +0x1028 (no SYPHON.MAP symbol). Timer callback posting message 16; s7-relative pointer passed to SysExeTickQueueTimer at +0x10B4. */
void OBJ_VEH_1028(uint8_t *gobj)
{
    int32_t index;
    gobj[0] &= ~0x20;
    index = *(int16_t *)(gobj + 2);
    SysPostMessage(16, 2, index, index, 0, 0, 0, 0);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2214 (no SYPHON.MAP symbol). Same body as OBJ_HELI_19D8 (via +0x2120); bal callers +0x236C, +0x28C8. */
void OBJ_VEH_2214(uint8_t *gobj)
{
    extern uint8_t OBJ_VEH_2120(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectMedFireSndStart(uint8_t *gobj);
    if (OBJ_VEH_2120(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(gobj);
            else
                ObjectMedFireSndStart(gobj);
        }
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x227C (no SYPHON.MAP symbol). Same body as OBJ_HELI_1A40 (via +0x2160); bal callers +0x23EC, +0x289C. */
void OBJ_VEH_227C(uint8_t *gobj)
{
    extern uint8_t OBJ_VEH_2160(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    if (OBJ_VEH_2160(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(gobj);
            else
                ObjectMedFireSndStop(gobj);
        }
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x2394 (no SYPHON.MAP symbol). Fire sound / particle stop by flags (calls +0x227C, +0x24C4); bal caller +0x3E0. */
void OBJ_VEH_2394(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void OBJ_VEH_227C(uint8_t *gobj);
    extern void OBJ_VEH_24C4(uint8_t *gobj);
    if (!(flags & 8)) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48) != -1)
            ObjectSmallFireSndStop(gobj);
        else
            OBJ_VEH_227C(gobj);
    } else
        OBJ_VEH_24C4(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2520 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1C08; bal caller +0x49C. */
void OBJ_VEH_2520(uint8_t *attacker, uint8_t *gobj)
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

/* AUTHORED name: OBJ_VEH.BNR +0x0B1C (no SYPHON.MAP symbol). Destroys the vehicle when a point is within 640 units; bal callers +0xCA8, +0xCCC. */
void OBJ_VEH_0B1C(uint8_t *gobj, uint8_t *attacker, int32_t *point)
{
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    SfOffset4 position;
    int32_t distance;
    position = **(SfOffset4 **)(gobj + 12);
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&position, point, &distance);
    if (distance < 641 && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
        DamageGOBJDestroy(gobj, attacker, 18);
}
