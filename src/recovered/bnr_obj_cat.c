#include "sf/recovered.h"

/* OBJ_CAT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_cat_* section symbols. */

/* AUTHORED name: OBJ_CAT.BNR +0x0A10 (no SYPHON.MAP symbol). Hides the fire particle and stops its sound; bal caller +0x150. */
void OBJ_CAT_0A10(uint8_t *gobj)
{
    extern void ParticleFireHide(int16_t index);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    ParticleFireHide(*(int16_t *)(gobj + 2));
    ObjectSmallFireSndStop(gobj);
}

/* AUTHORED name: OBJ_CAT.BNR +0x09A0 (no SYPHON.MAP symbol). Shows the fire particle at the model position (y negated) and starts its sound; bal caller +0xE0. */
void OBJ_CAT_09A0(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    int32_t position[3];
    int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    ParticleFireShow(*(int16_t *)(gobj + 2), position, 0x800, 2);
    ObjectSmallFireSndStart(gobj);
}

/* AUTHORED name: OBJ_CAT.BNR +0x07B4 (no SYPHON.MAP symbol). Catwalk fall start: path end point, movement, bullet holes, sound; bal caller +0x24C. */
void OBJ_CAT_07B4(uint8_t *gobj)
{
    extern int32_t PathGetNumPoints(uint8_t *gobj);
    extern void PathGetPoint(uint8_t *gobj, int32_t index, int32_t *point);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    extern void ObjectSoundBlockStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern uint8_t mFallingCatwalkSndData[];
    int32_t point[3];
    gobj[0] |= 8;
    PathGetPoint(gobj, PathGetNumPoints(gobj) - 1, point);
    MovementAddGobj(gobj);
    *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x106) = point[1];
    ObjectRemoveAndIgnoreBulletHoles(gobj);
    ObjectSoundBlockStart(mFallingCatwalkSndData, 0, 46, gobj);
    gobj[0x24] |= 0x40;
}

/* AUTHORED name: OBJ_CAT.BNR +0x0378 (no SYPHON.MAP symbol). Catwalk fall: movement, message 9, sound, camera shake; bal caller +0x188. */
void OBJ_CAT_0378(uint8_t *gobj, uint8_t *message)
{
    extern void MovementAddGobj(uint8_t *gobj);
    extern void ObjectSoundBlockStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern void GameCameraShakeStart(SfAddress camera, void *shake, int32_t a, int32_t b,
                                     void *vector, SfAddress model, int32_t c);
    extern uint8_t mFallingCatwalkSndData[];
    extern uint8_t mCatwalkShakeVec[];
    extern uint8_t D_8012C8C4[];
    uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 4)];
    gobj[0] = 0;
    gobj[1] = (gobj[1] & ~7) | 1;
    MovementAddGobj(gobj);
    SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    ObjectSoundBlockStart(mFallingCatwalkSndData, 0, 44, gobj);
    GameCameraShakeStart(*(SfAddress *)(*(uint8_t **)(other + 0x20) + 0xE0), D_8012C8C4, 20, 1,
                         mCatwalkShakeVec, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 12), 0);
}

/* AUTHORED name: OBJ_CAT.BNR +0x0840 (no SYPHON.MAP symbol). Falling catwalk update: fire particles follow the model, sound volume scaled by the object speed, removal and message 1 once it stops; bal caller +0x84. */
void OBJ_CAT_0840(uint8_t *gobj)
{
    extern void ParticleFireMove(int16_t index, int32_t *position);
    extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj, int16_t *volume, int16_t *pan);
    extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song, int16_t volume, int16_t pan);
    extern void MovementRemoveGobj(uint8_t *gobj);
    int32_t position[3];
    int16_t volume;
    int16_t pan;
    int32_t *source;
    int32_t *where;
    uint8_t *info;
    int32_t scale;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    where = position;
    if (gobj[0] & 0x40)
        ParticleFireMove(*(int16_t *)(gobj + 2), where);
    info = *(uint8_t **)(gobj + 0xC);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        SysSoundGetSongVolPan(0, 0x10, gobj, &volume, &pan);
        volume = volume * (scale >> 9) >> 7;
        SysSoundPlaySongVolPan(0, 0x10, volume, pan);
    }
    if ((uint8_t)movementGobjIsStopMovingAndRotating(gobj)) {
        MovementRemoveGobj(gobj);
        gobj[0] &= ~8;
        gobj[0x24] |= 0x80;
        gobj[0x24] &= ~0x40;
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = -1;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0x150000, 0, 0, 0);
    }
}
