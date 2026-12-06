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

/* AUTHORED name: OBJ_GLSS.BNR +0x07AC (no SYPHON.MAP symbol). Damage thirds to multi-state model; bal caller +0x474. */
void OBJ_GLSS_07AC(uint8_t *gobj)
{
    extern void ObjectMultiStateSetModel(uint8_t *gobj, int32_t state, uint8_t *damage);
    uint8_t *damage = *(uint8_t **)(gobj + 0x18);
    int32_t max = *(int16_t *)(damage + 6);
    int32_t hits;
    int32_t twothirds = max * 2 / 3;
    int32_t third = max / 3;
    int32_t state;
    hits = *(int16_t *)(damage + 8);
    if (hits < third)
        state = 2;
    else
        state = hits < twothirds;
    if (state != (*(uint32_t *)(gobj + 4) & 0xF00) >> 8)
        ObjectMultiStateSetModel(gobj, state, damage);
}

/* AUTHORED name: OBJ_GLSS.BNR +0x06BC (no SYPHON.MAP symbol). Glass destroyed: explosion, song, window/collision removal, anim delete or damage display; bal caller +0x380. */
void OBJ_GLSS_06BC(uint8_t *gobj, uint8_t *attacker)
{
    extern void ObjectGetTransformedBoundingBox(uint8_t *gobj, int32_t *box);
    extern void sf_func_80072DE0(uint8_t *attacker, uint8_t *gobj, int32_t *box, int32_t *out, void *dir);
    extern void SysPlaySong(int32_t a, int32_t song, uint8_t *gobj, int32_t b);
    extern void CobjRemoveWindowGobj(uint8_t *gobj);
    extern void EGSDisplayDeleteAnim(uint8_t *camera, uint8_t *anim);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern uint8_t gExploDir[];
    if (gobj[0] & 0x40) {
        int32_t box[4];
        int32_t out[4];
        ObjectGetTransformedBoundingBox(gobj, box);
        sf_func_80072DE0(attacker, gobj, box, out, gExploDir);
        SysPlaySong(0, 35, gobj, 0);
        CobjRemoveWindowGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
    }
    if (!((*(uint8_t **)(gobj + 8))[10] & 8)) {
        gobj[0x27] |= 2;
        EGSDisplayDeleteAnim(gCameraArray, *(uint8_t **)(gobj + 8));
    } else {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
    gobj[0] |= 1;
}
