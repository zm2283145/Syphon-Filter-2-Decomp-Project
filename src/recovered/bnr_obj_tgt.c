#include "sf/recovered.h"

/* OBJ_TGT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_tgt_* section symbols. */

/* AUTHORED name: OBJ_TGT.BNR +0x05E8 (no SYPHON.MAP symbol). Removes bullet holes or shows the detail and removes damage; bal caller +0x538. */
void OBJ_TGT_05E8(uint8_t *gobj, int32_t source)
{
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    uint8_t *anim = *(uint8_t **)(gobj + 8);
    (void)source;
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

/* AUTHORED name: OBJ_TGT.BNR +0x0C18 (no SYPHON.MAP symbol). Periodic explosion at the model position and path handling; bal caller +0xBC. */
void OBJ_TGT_0C18(uint8_t *gobj, uint8_t *done)
{
    extern uint32_t gExeTick;
    extern uint8_t gExploDir[];
    extern uint8_t gPathData_80114010[];
    extern void ParticleExplosion(int32_t owner, int32_t *position, void *dir, int32_t size, int32_t a);
    extern void PathHandleEx(uint8_t *gobj, void *path, int32_t a, int32_t b, int32_t c, int32_t d, uint8_t *done);
    if ((gExeTick & 3) == (*(uint16_t *)(gobj + 2) & 3)) {
        int32_t position[3];
        int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleExplosion(-1, position, gExploDir, 0x800, 0);
    }
    PathHandleEx(gobj, gPathData_80114010, 4, 0, -1, -1, done);
    if (*done) {
        gobj[0] &= ~8;
        gobj[0x27] |= 2;
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0724 (no SYPHON.MAP symbol). Periodic explosion at the model position; final explosion and removal once the vertical velocity is no longer positive; bal caller +0xA0. */
void OBJ_TGT_0724(uint8_t *gobj, uint8_t *done)
{
    extern uint32_t gExeTick;
    extern uint8_t gExploDir[];
    extern void ParticleExplosion(int32_t owner, int32_t *position, void *dir, int32_t size, int32_t a);
    extern void MovementRemoveGobj(uint8_t *gobj);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 velocity;
    int32_t position[3];
    int32_t final[3];
    if ((gExeTick & 3) == (*(uint16_t *)(gobj + 2) & 3)) {
        int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleExplosion(-1, position, gExploDir, 0x800, 0);
    }
    velocity = *(struct V4 *)(*(uint8_t **)(gobj + 0xC) + 0x20);
    if (velocity.y <= 0) {
        int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        final[0] = source[5];
        final[1] = source[6];
        final[2] = source[7];
        final[1] = -final[1];
        ParticleExplosion(-1, final, gExploDir, 0x1000, 0);
        MovementRemoveGobj(gobj);
        gobj[0x27] |= 2;
        gobj[0] &= ~8;
        *done = 1;
    }
}
