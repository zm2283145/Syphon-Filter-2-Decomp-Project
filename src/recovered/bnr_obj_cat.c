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
