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
