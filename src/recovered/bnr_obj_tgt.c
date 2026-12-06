#include "sf/recovered.h"

/* OBJ_TGT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_tgt_* section symbols. */

/* AUTHORED name: OBJ_TGT.BNR +0x05E8 (no SYPHON.MAP symbol). Removes bullet holes or shows the detail and removes damage; bal caller +0x538. */
void OBJ_TGT_05E8(uint8_t *gobj)
{
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    uint8_t *anim = *(uint8_t **)(gobj + 8);
    if (!(anim[10] & 8)) {
        gobj[0x27] |= 2;
        ObjectRemoveAndIgnoreBulletHoles(gobj);
    } else {
        EGSAnimShowDetailDef(anim);
        EGSDisplayRemoveDamage(gobj);
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0D88 (no SYPHON.MAP symbol). Hides the fire particle and stops the water loop sound; bal caller +0x218. */
void OBJ_TGT_0D88(uint8_t *gobj)
{
    extern void ParticleFireHide(int16_t index);
    extern void ObjectSoundBlockLoopStop(uint8_t *data, uint8_t *gobj);
    extern uint8_t mWaterSndData[];
    if (gobj[0] & 2) {
        gobj[0] &= ~2;
        ParticleFireHide(*(int16_t *)(gobj + 2));
        ObjectSoundBlockLoopStop(mWaterSndData, gobj);
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0CF4 (no SYPHON.MAP symbol). Shows the fire particle at the model position (y negated) and starts the water loop sound once; bal callers +0x128, +0x4C8. */
void OBJ_TGT_0CF4(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ObjectSoundBlockLoopStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern uint8_t mWaterSndData[];
    uint8_t flags = gobj[0];
    if (!(flags & 2)) {
        int32_t position[3];
        int32_t *source;
        gobj[0] = flags | 2;
        source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleFireShow(*(int16_t *)(gobj + 2), position, 0x400, 0);
        ObjectSoundBlockLoopStart(mWaterSndData, 0, 47, gobj);
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0654 (no SYPHON.MAP symbol). Target destroyed: explosion, song, collision removal, damage display; bal caller +0x4E4. */
void OBJ_TGT_0654(uint8_t *gobj, uint8_t *attacker)
{
    extern void ObjectGetTransformedBoundingBox(uint8_t *gobj, int32_t *box);
    extern void sf_func_80072DE0(uint8_t *attacker, uint8_t *gobj, int32_t *box, int32_t *out, void *dir);
    extern void SysPlaySong(int32_t a, int32_t song, uint8_t *gobj, int32_t b);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern uint8_t gExploDir[];
    if (gobj[0] & 0x40) {
        int32_t box[4];
        int32_t out[4];
        ObjectGetTransformedBoundingBox(gobj, box);
        sf_func_80072DE0(attacker, gobj, box, out, gExploDir);
        SysPlaySong(0, 35, gobj, 0);
        CobjRemoveBulletCollisionBoxGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
    }
    if (!((*(uint8_t **)(gobj + 8))[10] & 8))
        gobj[0x27] |= 2;
    else {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
}
